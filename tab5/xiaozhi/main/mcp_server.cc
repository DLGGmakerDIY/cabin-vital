/*
 * MCP Server Implementation
 * Reference: https://modelcontextprotocol.io/specification/2024-11-05
 */

#include "mcp_server.h"
#include <esp_app_desc.h>
#include <esp_log.h>
#include <esp_pthread.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <optional>

#include "application.h"
#include "alarm_beep.h"
#include "board.h"
#include "custom.h"
#include "display.h"
#include "lvgl_image.h"
#include "lvgl_theme.h"
#include "settings.h"
#include "vital_model.h"

#define TAG "MCP"

namespace {

const char* LinkStateName(link_state_t link) {
    switch (link) {
        case LINK_DOWN:
            return "offline";
        case LINK_STALE:
            return "stale";
        case LINK_IDLE:
            return "no_reading";
        case LINK_OK:
            return "ok";
        case LINK_ALARM:
            return "alarm";
    }
    return "unknown";
}

// heart_rate / spo2 用 null 表示「还没测出有效值」。不能填 0：
// 模型会把 0 当成真实读数念出来（「您的心率是 0」），这是最糟的体验。
void FillVitalJson(cJSON* obj, const vital_view_t& v) {
    cJSON_AddBoolToObject(obj, "connected", v.link != LINK_DOWN);
    cJSON_AddBoolToObject(obj, "finger_on", v.finger_on);
    cJSON_AddStringToObject(obj, "state", LinkStateName(v.link));

    if (v.hr_show) {
        cJSON_AddNumberToObject(obj, "heart_rate", v.hr);
    } else {
        cJSON_AddItemToObject(obj, "heart_rate", cJSON_CreateNull());
    }
    if (v.spo2_show) {
        cJSON_AddNumberToObject(obj, "spo2", v.spo2);
    } else {
        cJSON_AddItemToObject(obj, "spo2", cJSON_CreateNull());
    }
    cJSON_AddBoolToObject(obj, "heart_rate_alarm", v.hr_alarm);
    cJSON_AddBoolToObject(obj, "spo2_alarm", v.spo2_alarm);
}

// 两路都可能有读数：优先报已经测出值的那一路；都没测出时，优先报更接近能测的那一路。
const vital_view_t* PickPrimary(const vital_view_t& pico, const vital_view_t& stick,
                                const char** source) {
    if (pico.hr_show || pico.spo2_show) {
        *source = "wired";
        return &pico;
    }
    if (stick.hr_show || stick.spo2_show) {
        *source = "wireless";
        return &stick;
    }
    if (pico.link == LINK_DOWN && stick.link != LINK_DOWN) {
        *source = "wireless";
        return &stick;
    }
    *source = "wired";
    return &pico;
}

}  // namespace

McpServer::McpServer() {}

McpServer::~McpServer() = default;

void McpServer::AddCommonTools() {
    // *Important* To speed up the response time, we add the common tools to the beginning of
    // the tools list to utilize the prompt cache.
    // **重要** 为了提升响应速度，我们把常用的工具放在前面，利用 prompt cache 的特性。

    // Backup the original tools list and restore it after adding the common tools.
    auto original_tools = std::move(tools_);
    auto& board = Board::GetInstance();

    // Do not add custom tools here.
    // Custom tools must be added in the board's InitializeTools function.

    AddTool("self.get_device_status",
            "Provides the real-time information of the device, including the current status of the "
            "audio speaker, screen, battery, network, etc.\n"
            "The user can change screen brightness on the device (on-screen + / -) without telling "
            "you. A brightness or volume from an earlier turn is stale.\n"
            "You MUST call this tool again every time the user asks about volume, brightness, "
            "battery, or network. Never reuse a previous tool result or your own earlier answer.\n"
            "This tool does NOT report cabin sensors. If the user asks whether the wired PICO, "
            "wireless StickC, or Core2 environment module is online, call self.cabin.devices.get "
            "instead.\n"
            "Use this tool for: \n"
            "1. Answering questions about current condition (e.g. what is the current volume of "
            "the audio speaker? what is the screen brightness now?)\n"
            "2. As the first step to control the device (e.g. turn up / down the volume of the "
            "audio speaker, etc.)",
            PropertyList(), [&board](const PropertyList& properties) -> ReturnValue {
                return board.GetDeviceStatusJson();
            });

    AddTool("self.audio_speaker.set_volume",
            "Set the volume of the audio speaker. If the current volume is unknown, you must call "
            "`self.get_device_status` tool first and then call this tool.",
            PropertyList({Property("volume", kPropertyTypeInteger, 0, 100)}),
            [&board](const PropertyList& properties) -> ReturnValue {
                int volume = properties["volume"].value<int>();
                auto codec = board.GetAudioCodec();
                codec->SetOutputVolume(volume);
                // 设置页「提示音量」手指拖动时会记一份；语音这条路原来漏了，滑条也不动。
                alarm_beep_set_volume(volume);
                cv_volume_ui_sync(volume);
                return true;
            });

    auto backlight = board.GetBacklight();
    if (backlight) {
        AddTool("self.screen.set_brightness", "Set the brightness of the screen.",
                PropertyList({Property("brightness", kPropertyTypeInteger, 0, 100)}),
                [backlight](const PropertyList& properties) -> ReturnValue {
                    uint8_t brightness =
                        static_cast<uint8_t>(properties["brightness"].value<int>());
                    backlight->SetBrightness(brightness, true);
                    // 和 self.cabin.brightness.set 一样，把 P7 滑条拉到同一档。
                    cv_brightness_ui_sync(brightness);
                    return true;
                });

        // cabin：语音调亮度。与上面通用工具的差别：
        // 1) 中文描述——"调暗一点/太亮了"这类相对说法能稳定命中；
        // 2) 下限 1——防止语音把屏幕调到全黑（0 是设计上留给息屏的，语音不该碰）；
        // 3) 同步 P7 设置页滑条显示（cv_brightness_ui_sync 内部自带 LVGL 加锁）。
        AddTool("self.cabin.brightness.set",
                "调节屏幕背光亮度。当用户觉得屏幕太亮/太暗、或要求调亮度时使用。level 取 1-100。"
                "用户说\"调暗一点/调亮一点\"这类相对调整时，先调用 self.get_device_status 查当前"
                "亮度，再加减 15 左右；说\"最暗/最亮\"则给 1 / 100。",
                PropertyList({Property("level", kPropertyTypeInteger, 1, 100)}),
                [](const PropertyList& properties) -> ReturnValue {
                    int level = properties["level"].value<int>();
                    if (level < 1) {
                        level = 1;
                    }
                    if (level > 100) {
                        level = 100;
                    }
                    cv_backlight_set(level);
                    cv_brightness_ui_sync(level);
                    char buf[48];
                    snprintf(buf, sizeof(buf), "屏幕亮度已调到 %d%%", level);
                    return std::string(buf);
                });
    }

    // cabin：三路外设在不在线。口径与设置页设备清单、总览圆点相同（vital_view_online）。
    // 只读快照，不碰 LVGL。
    AddTool(
        "self.cabin.devices.get",
        "查询三路外设是否在线，口径与设置页「设备清单」一致。用户问"
        "\"有线设备在线吗\"\"PICO 连上了吗\"\"无线手环在不在\""
        "\"Core2 / 环境模块在线吗\"\"现在几路设备在线\"时必须调用。\n"
        "不要用 self.get_device_status 回答这类问题，那个只含本机音量、亮度、电池和 WiFi。\n"
        "不要用 self.cabin.vitals.get 的 connected 字段回答在线问题，那个工具是心率和血氧。\n"
        "返回 JSON：wired / wireless / environment 的 online 为 true 表示在线。"
        "在线包括链路还在但没在测量；离线包括没连上，或有线读数已经过期。"
        "必须按 message 字段如实回答，不要把离线说成在线。",
        PropertyList(), [](const PropertyList&) -> ReturnValue {
            vital_view_t pico;
            vital_view_t stick;
            vital_model_pico_view(&pico);
            vital_model_stick_view(&stick);
            const bool wired_on = vital_view_online(&pico);
            const bool wireless_on = vital_view_online(&stick);
            const bool env_on = vital_model_core2_online();

            auto* root = cJSON_CreateObject();
            auto add = [](cJSON* parent, const char* key, const char* name, bool online) {
                auto* item = cJSON_CreateObject();
                cJSON_AddStringToObject(item, "name", name);
                cJSON_AddBoolToObject(item, "online", online);
                cJSON_AddItemToObject(parent, key, item);
            };
            add(root, "wired", "PICO", wired_on);
            add(root, "wireless", "StickC S3", wireless_on);
            add(root, "environment", "Core2", env_on);

            const int online_count =
                (wired_on ? 1 : 0) + (wireless_on ? 1 : 0) + (env_on ? 1 : 0);
            cJSON_AddNumberToObject(root, "online_count", online_count);
            cJSON_AddNumberToObject(root, "total", 3);

            auto phrase = [](const char* title, bool online, link_state_t link, bool has_link) {
                std::string text = title;
                text += online ? "在线" : "离线";
                if (!online && has_link && link == LINK_STALE) {
                    text += "（链路还在，但这路读数已经过期）";
                } else if (!online) {
                    text += "（没有连上）";
                }
                return text;
            };
            std::string message =
                phrase("有线体征 PICO", wired_on, pico.link, true) + "，" +
                phrase("无线体征 StickC", wireless_on, stick.link, true) + "，" +
                phrase("舱内环境 Core2", env_on, LINK_DOWN, false) + "。";
            if (online_count == 3) {
                message += "三路都在线。";
            } else if (online_count == 0) {
                message += "三路都离线。";
            } else {
                message += "一共 " + std::to_string(online_count) + " 路在线。";
            }
            cJSON_AddStringToObject(root, "message", message.c_str());
            return root;
        });

    // cabin：语音查心率和血氧。只读 vital_model 的快照（内部自带互斥锁），不碰 LVGL，
    // 所以不需要像亮度那样补 UI 同步。
    // 测不出有效值时 heart_rate / spo2 返回 null，并附 message 告诉模型该怎么回答，
    // 避免它把「未测出」说成「心率 0」。
    AddTool("self.cabin.vitals.get",
            "读取当前心率和血氧。用户问\"我的心率多少\"\"血氧多少\"\"测出来了吗\""
            "\"是不是没戴好\"时调用。\n"
            "只含心率和血氧，不含二氧化碳/温湿度——问舱内环境请改用 "
            "self.cabin.environment.get。\n"
            "问某一路设备在不在线，请改用 self.cabin.devices.get，不要用本工具的 "
            "connected 字段回答在线问题。\n"
            "返回 JSON：heart_rate / spo2 为 null 表示还没测出有效值，此时必须按 message "
            "字段如实回答，不要猜数字，也不要把 null 说成 0。",
            PropertyList(), [](const PropertyList&) -> ReturnValue {
                vital_view_t pico;
                vital_view_t stick;
                vital_model_pico_view(&pico);
                vital_model_stick_view(&stick);

                auto* root = cJSON_CreateObject();
                auto* wired = cJSON_CreateObject();
                auto* wireless = cJSON_CreateObject();
                FillVitalJson(wired, pico);
                FillVitalJson(wireless, stick);
                cJSON_AddItemToObject(root, "wired", wired);
                cJSON_AddItemToObject(root, "wireless", wireless);

                const char* source = "wired";
                const vital_view_t* primary = PickPrimary(pico, stick, &source);
                cJSON_AddStringToObject(root, "source", source);
                cJSON_AddBoolToObject(root, "any_alarm",
                                      pico.link == LINK_ALARM || stick.link == LINK_ALARM);

                std::string message;
                if (primary->hr_show || primary->spo2_show) {
                    message = "当前";
                    if (primary->hr_show) {
                        message += "心率 " + std::to_string(primary->hr) + " 次/分";
                    }
                    if (primary->hr_show && primary->spo2_show) {
                        message += "，";
                    }
                    if (primary->spo2_show) {
                        message += "血氧 " + std::to_string(primary->spo2) + "%";
                    }
                    message += "。";
                    if (primary->hr_alarm) {
                        message += "心率超出正常范围（50~120），要注意。";
                    }
                    if (primary->spo2_alarm) {
                        message += "血氧低于 95%，要注意。";
                    }
                } else if (primary->link == LINK_DOWN) {
                    message = "体征设备没有连接，暂时读不到心率和血氧。"
                              "请检查传感器有没有插好、有没有开机。";
                } else if (primary->link == LINK_STALE) {
                    message = "链路是通的，但已经超过几秒没有新读数了，暂时读不到。"
                              "请让手指贴好传感器，稍等再问。";
                } else if (primary->finger_on) {
                    message = "已经检测到手指，但心率血氧还在测量中，暂时没有有效读数。"
                              "请保持手指稳定，几秒后再问。";
                } else {
                    message = "还没有测到有效读数。请把手指放到传感器上贴好，等几秒再问。";
                }
                cJSON_AddStringToObject(root, "message", message.c_str());
                return root;
            });

    // cabin：语音查舱内环境。数据由 Core2 经 ESP-NOW 网关上报，10 秒没新帧算过期。
    // 过期时字段返回 null 并给 message 说明原因，避免模型把"没数据"说成"CO2 是 0"。
    AddTool("self.cabin.environment.get",
            "读取舱内环境：二氧化碳浓度、温度、湿度。用户问\"舱里闷不闷\""
            "\"二氧化碳多少\"\"温度湿度多少\"\"要不要通风\"时调用。\n"
            "问 Core2 在不在线请改用 self.cabin.devices.get。\n"
            "返回 JSON：co2 / temperature_c / humidity 为 null 表示这一项没有新鲜数据，"
            "此时必须按 message 字段如实回答，不要把 null 说成 0。",
            PropertyList(),
            [](const PropertyList&) -> ReturnValue {
                env_view_t env;
                vital_model_env_view(&env);
                const bool core2_online = vital_model_core2_online();
                const bool none_fresh = !env.co2_ok && !env.temp_ok && !env.hum_ok;

                auto* root = cJSON_CreateObject();
                cJSON_AddBoolToObject(root, "core2_online", core2_online);
                if (env.co2_ok) {
                    cJSON_AddNumberToObject(root, "co2", env.co2);
                } else {
                    cJSON_AddNullToObject(root, "co2");
                }
                if (env.temp_ok) {
                    cJSON_AddNumberToObject(root, "temperature_c", env.temp_x10 / 10.0);
                } else {
                    cJSON_AddNullToObject(root, "temperature_c");
                }
                if (env.hum_ok) {
                    cJSON_AddNumberToObject(root, "humidity", env.hum);
                } else {
                    cJSON_AddNullToObject(root, "humidity");
                }
                cJSON_AddBoolToObject(root, "co2_alarm", env.co2_ok && env.co2 > CO2_HIGH);
                cJSON_AddNumberToObject(root, "co2_threshold", CO2_HIGH);

                std::string message;
                if (none_fresh && !core2_online) {
                    message = "舱内环境模块没有上报数据，暂时读不到二氧化碳和温湿度。"
                              "请检查 Core2 环境屏有没有开机、网关是否在线。";
                } else if (none_fresh) {
                    message = "已经超过 10 秒没有收到新的环境数据了，暂时读不到。请稍等再问。";
                } else {
                    std::string parts;
                    char buf[80];
                    if (env.co2_ok) {
                        snprintf(buf, sizeof(buf), "二氧化碳 %d ppm", env.co2);
                        parts += buf;
                    }
                    if (env.temp_ok) {
                        snprintf(buf, sizeof(buf), "%s温度 %.1f 度", parts.empty() ? "" : "，",
                                 env.temp_x10 / 10.0);
                        parts += buf;
                    }
                    if (env.hum_ok) {
                        snprintf(buf, sizeof(buf), "%s湿度 %d%%", parts.empty() ? "" : "，",
                                 env.hum);
                        parts += buf;
                    }
                    message = "当前舱内" + parts + "。";
                    if (env.co2_ok && env.co2 > CO2_HIGH) {
                        message += "二氧化碳偏高，空气不流通，建议开窗通风。";
                    }
                }
                cJSON_AddStringToObject(root, "message", message.c_str());
                return root;
            });

#ifdef HAVE_LVGL
    auto display = board.GetDisplay();
    if (display && display->GetTheme() != nullptr) {
        AddTool("self.screen.set_theme",
                "Set the theme of the screen. The theme can be `light` or `dark`.",
                PropertyList({Property("theme", kPropertyTypeString)}),
                [display](const PropertyList& properties) -> ReturnValue {
                    auto theme_name = properties["theme"].value<std::string>();
                    auto& theme_manager = LvglThemeManager::GetInstance();
                    auto theme = theme_manager.GetTheme(theme_name);
                    if (theme != nullptr) {
                        display->SetTheme(theme);
                        return true;
                    }
                    return false;
                });
    }

    auto camera = board.GetCamera();
    if (camera) {
        AddTool("self.camera.take_photo",
                "Always remember you have a camera. If the user asks you to see something, use "
                "this tool to take a photo and then explain it.\n"
                "Args:\n"
                "  `question`: The question that you want to ask about the photo.\n"
                "Return:\n"
                "  A JSON object that provides the photo information.",
                PropertyList({Property("question", kPropertyTypeString)}),
                [camera](const PropertyList& properties) -> ToolResult {
                    // Lower the priority to do the camera capture
                    TaskPriorityReset priority_reset(1);

                    if (!camera->Capture()) {
                        return std::unexpected("Failed to capture photo");
                    }
                    auto question = properties["question"].value<std::string>();
                    auto result = camera->Explain(question);
                    if (!result) {
                        return std::unexpected(std::move(result.error()));
                    }
                    return std::move(*result);
                });
    }
#endif

    // Restore the original tools list to the end of the tools list
    tools_.insert(tools_.end(), std::make_move_iterator(original_tools.begin()),
                  std::make_move_iterator(original_tools.end()));
}

void McpServer::AddUserOnlyTools() {
    // System tools
    AddUserOnlyTool("self.get_system_info", "Get the system information", PropertyList(),
                    [this](const PropertyList& properties) -> ReturnValue {
                        auto& board = Board::GetInstance();
                        return board.GetSystemInfoJson();
                    });

    AddUserOnlyTool("self.reboot", "Reboot the system", PropertyList(),
                    [this](const PropertyList& properties) -> ReturnValue {
                        auto& app = Application::GetInstance();
                        app.Schedule([&app]() {
                            ESP_LOGW(TAG, "User requested reboot");
                            vTaskDelay(pdMS_TO_TICKS(1000));

                            app.Reboot();
                        });
                        return true;
                    });

    // Firmware upgrade
    AddUserOnlyTool(
        "self.upgrade_firmware",
        "Upgrade firmware from a specific URL. This will download and install the firmware, then "
        "reboot the device.",
        PropertyList({Property("url", kPropertyTypeString,
                               "The URL of the firmware binary file to download and install")}),
        [this](const PropertyList& properties) -> ReturnValue {
            auto url = properties["url"].value<std::string>();
            ESP_LOGI(TAG, "User requested firmware upgrade from URL: %s", url.c_str());

            auto& app = Application::GetInstance();
            app.Schedule([url, &app]() {
                bool success = app.UpgradeFirmware(url);
                if (!success) {
                    ESP_LOGE(TAG, "Firmware upgrade failed");
                }
            });

            return true;
        });

    // Display control
#ifdef HAVE_LVGL
    auto display = Board::GetInstance().GetDisplay();
    if (display != nullptr && display->SupportsGuiOperations()) {
        AddUserOnlyTool("self.screen.get_info",
                        "Information about the screen, including width, height, etc.",
                        PropertyList(), [display](const PropertyList& properties) -> ReturnValue {
                            cJSON* json = cJSON_CreateObject();
                            cJSON_AddNumberToObject(json, "width", display->width());
                            cJSON_AddNumberToObject(json, "height", display->height());
                            cJSON_AddBoolToObject(json, "monochrome", display->IsMonochrome());
                            return json;
                        });

#if CONFIG_LV_USE_SNAPSHOT
        AddUserOnlyTool(
            "self.screen.snapshot", "Snapshot the screen and upload it to a specific URL",
            PropertyList({Property("url", kPropertyTypeString),
                          Property("quality", kPropertyTypeInteger, 80, 1, 100)}),
            [display](const PropertyList& properties) -> ToolResult {
                auto url = properties["url"].value<std::string>();
                auto quality = properties["quality"].value<int>();

                std::string jpeg_data;
                if (!display->SnapshotToJpeg(jpeg_data, quality)) {
                    return std::unexpected("Failed to snapshot screen");
                }

                ESP_LOGI(TAG, "Upload snapshot %u bytes to %s", jpeg_data.size(), url.c_str());

                // 构造multipart/form-data请求体
                std::string boundary = "----ESP32_SCREEN_SNAPSHOT_BOUNDARY";

                auto http = Board::GetInstance().GetNetwork()->CreateHttp(3);
                http->SetHeader("Content-Type", "multipart/form-data; boundary=" + boundary);
                if (auto opened = http->Open("POST", url); !opened) {
                    return std::unexpected("Failed to open URL: " + url + " (" +
                                           opened.error().ToString() + ")");
                }
                auto write_or_fail = [&http](const char* data,
                                             size_t size) -> std::optional<std::string> {
                    if (auto written = http->Write(data, size); !written) {
                        return written.error().ToString();
                    }
                    return std::nullopt;
                };
                {
                    // 文件字段头部
                    std::string file_header;
                    file_header += "--" + boundary + "\r\n";
                    file_header +=
                        "Content-Disposition: form-data; name=\"file\"; "
                        "filename=\"screenshot.jpg\"\r\n";
                    file_header += "Content-Type: image/jpeg\r\n";
                    file_header += "\r\n";
                    if (auto error = write_or_fail(file_header.c_str(), file_header.size());
                        error) {
                        http->Close();
                        return std::unexpected("Failed to upload screenshot: " + *error);
                    }
                }

                // JPEG数据
                if (auto error = write_or_fail((const char*)jpeg_data.data(), jpeg_data.size());
                    error) {
                    http->Close();
                    return std::unexpected("Failed to upload screenshot: " + *error);
                }

                {
                    // multipart尾部
                    std::string multipart_footer;
                    multipart_footer += "\r\n--" + boundary + "--\r\n";
                    if (auto error =
                            write_or_fail(multipart_footer.c_str(), multipart_footer.size());
                        error) {
                        http->Close();
                        return std::unexpected("Failed to upload screenshot: " + *error);
                    }
                }
                if (auto error = write_or_fail("", 0); error) {
                    http->Close();
                    return std::unexpected("Failed to upload screenshot: " + *error);
                }

                auto upload_status = http->GetStatusCode();
                if (!upload_status) {
                    return std::unexpected(upload_status.error().ToString());
                }
                if (*upload_status != 200) {
                    return std::unexpected("Unexpected status code: " +
                                           std::to_string(*upload_status));
                }
                std::string result = http->ReadAll();
                http->Close();
                ESP_LOGI(TAG, "Snapshot screen result: %s", result.c_str());
                return true;
            });

        AddUserOnlyTool(
            "self.screen.preview_image", "Preview an image on the screen",
            PropertyList({Property("url", kPropertyTypeString)}),
            [display](const PropertyList& properties) -> ToolResult {
                auto url = properties["url"].value<std::string>();
                auto http = Board::GetInstance().GetNetwork()->CreateHttp(3);

                if (auto opened = http->Open("GET", url); !opened) {
                    return std::unexpected("Failed to open URL: " + url + " (" +
                                           opened.error().ToString() + ")");
                }
                auto status_code = http->GetStatusCode();
                if (!status_code) {
                    return std::unexpected(status_code.error().ToString());
                }
                if (*status_code != 200) {
                    return std::unexpected("Unexpected status code: " +
                                           std::to_string(*status_code));
                }

                size_t content_length = http->GetBodyLength();
                using BufferPtr = std::unique_ptr<char, decltype(&heap_caps_free)>;
                BufferPtr data(
                    static_cast<char*>(heap_caps_malloc(content_length, MALLOC_CAP_8BIT)),
                    heap_caps_free);
                if (data == nullptr) {
                    return std::unexpected("Failed to allocate memory for image: " + url);
                }
                size_t total_read = 0;
                while (total_read < content_length) {
                    auto ret = http->Read(data.get() + total_read, content_length - total_read);
                    if (!ret) {
                        return std::unexpected("Failed to download image: " + url);
                    }
                    if (*ret == 0) {
                        break;
                    }
                    total_read += *ret;
                }
                http->Close();

                auto image = std::make_unique<LvglAllocatedImage>(data.release(), total_read);
                if (!image->IsValid()) {
                    return std::unexpected("Downloaded image is invalid: " + url);
                }
                display->SetPreviewImage(std::move(image));
                return true;
            });
#endif  // CONFIG_LV_USE_SNAPSHOT
    }
#endif  // HAVE_LVGL

    // Assets download url (always registered — Settings storage works regardless of partition
    // layout)
    AddUserOnlyTool("self.assets.set_download_url", "Set the download url for the assets",
                    PropertyList({Property("url", kPropertyTypeString)}),
                    [](const PropertyList& properties) -> ReturnValue {
                        auto url = properties["url"].value<std::string>();
                        Settings settings("assets", true);
                        settings.SetString("download_url", url);
                        return true;
                    });
}

void McpServer::AddTool(std::unique_ptr<McpTool> tool) {
    // Prevent adding duplicate tools
    if (std::find_if(tools_.begin(), tools_.end(), [&tool](const auto& existing) {
            return existing->name() == tool->name();
        }) != tools_.end()) {
        ESP_LOGW(TAG, "Tool %s already added", tool->name().c_str());
        return;
    }

    ESP_LOGI(TAG, "Add tool: %s%s", tool->name().c_str(), tool->user_only() ? " [user]" : "");
    tools_.push_back(std::move(tool));
}

void McpServer::AddTool(const std::string& name, const std::string& description,
                        const PropertyList& properties, ToolCallback callback) {
    AddTool(std::make_unique<McpTool>(name, description, properties, std::move(callback)));
}

void McpServer::AddUserOnlyTool(const std::string& name, const std::string& description,
                                const PropertyList& properties, ToolCallback callback) {
    auto tool = std::make_unique<McpTool>(name, description, properties, std::move(callback));
    tool->set_user_only(true);
    AddTool(std::move(tool));
}

void McpServer::ParseMessage(const std::string& message, ResponseSender response_sender) {
    CJsonUniquePtr json(cJSON_Parse(message.c_str()));
    if (json == nullptr) {
        ESP_LOGE(TAG, "Failed to parse MCP message: %s", message.c_str());
        return;
    }
    ParseMessage(json.get(), std::move(response_sender));
}

void McpServer::ParseCapabilities(const cJSON* capabilities) {
    auto vision = cJSON_GetObjectItem(capabilities, "vision");
    if (cJSON_IsObject(vision)) {
        auto url = cJSON_GetObjectItem(vision, "url");
        auto token = cJSON_GetObjectItem(vision, "token");
        if (cJSON_IsString(url)) {
            auto camera = Board::GetInstance().GetCamera();
            if (camera) {
                std::string url_str = std::string(url->valuestring);
                std::string token_str;
                if (cJSON_IsString(token)) {
                    token_str = std::string(token->valuestring);
                }
                camera->SetExplainUrl(url_str, token_str);
            }
        }
    }
}

void McpServer::ParseMessage(const cJSON* json, ResponseSender response_sender) {
    // Check JSONRPC version
    auto version = cJSON_GetObjectItem(json, "jsonrpc");
    if (version == nullptr || !cJSON_IsString(version) ||
        strcmp(version->valuestring, "2.0") != 0) {
        ESP_LOGE(TAG, "Invalid JSONRPC version: %s", version ? version->valuestring : "null");
        return;
    }

    // Check method
    auto method = cJSON_GetObjectItem(json, "method");
    if (method == nullptr || !cJSON_IsString(method)) {
        ESP_LOGE(TAG, "Missing method");
        return;
    }

    auto method_str = std::string(method->valuestring);
    if (method_str.find("notifications") == 0) {
        return;
    }

    // Check params
    auto params = cJSON_GetObjectItem(json, "params");
    if (params != nullptr && !cJSON_IsObject(params)) {
        ESP_LOGE(TAG, "Invalid params for method: %s", method_str.c_str());
        return;
    }

    auto id = cJSON_GetObjectItem(json, "id");
    if (id == nullptr || !cJSON_IsNumber(id)) {
        ESP_LOGE(TAG, "Invalid id for method: %s", method_str.c_str());
        return;
    }
    auto id_int = id->valueint;

    if (method_str == "initialize") {
        if (cJSON_IsObject(params)) {
            auto capabilities = cJSON_GetObjectItem(params, "capabilities");
            if (cJSON_IsObject(capabilities)) {
                ParseCapabilities(capabilities);
            }
        }
        auto app_desc = esp_app_get_description();
        std::string message =
            "{\"protocolVersion\":\"2024-11-05\",\"capabilities\":{\"tools\":{}},\"serverInfo\":{"
            "\"name\":\"" BOARD_NAME "\",\"version\":\"";
        message += app_desc->version;
        message += "\"}}";
        ReplyResult(id_int, message, response_sender);
    } else if (method_str == "tools/list") {
        std::string cursor_str = "";
        bool list_user_only_tools = false;
        if (params != nullptr) {
            auto cursor = cJSON_GetObjectItem(params, "cursor");
            if (cJSON_IsString(cursor)) {
                cursor_str = std::string(cursor->valuestring);
            }
            auto with_user_tools = cJSON_GetObjectItem(params, "withUserTools");
            if (cJSON_IsBool(with_user_tools)) {
                list_user_only_tools = with_user_tools->valueint == 1;
            }
        }
        GetToolsList(id_int, cursor_str, list_user_only_tools, response_sender);
    } else if (method_str == "tools/call") {
        if (!cJSON_IsObject(params)) {
            ESP_LOGE(TAG, "tools/call: Missing params");
            ReplyError(id_int, -32602, "Missing params", response_sender);
            return;
        }
        auto tool_name = cJSON_GetObjectItem(params, "name");
        if (!cJSON_IsString(tool_name)) {
            ESP_LOGE(TAG, "tools/call: Missing name");
            ReplyError(id_int, -32602, "Missing tool name", response_sender);
            return;
        }
        auto tool_arguments = cJSON_GetObjectItem(params, "arguments");
        if (tool_arguments != nullptr && !cJSON_IsObject(tool_arguments)) {
            ESP_LOGE(TAG, "tools/call: Invalid arguments");
            ReplyError(id_int, -32602, "Invalid arguments: expected object", response_sender);
            return;
        }
        DoToolCall(id_int, std::string(tool_name->valuestring), tool_arguments,
                   std::move(response_sender));
    } else {
        ESP_LOGE(TAG, "Method not implemented: %s", method_str.c_str());
        ReplyError(id_int, -32601, "Method not implemented: " + method_str, response_sender);
    }
}

void McpServer::SendResponse(const std::string& payload, const ResponseSender& response_sender) {
    if (response_sender) {
        response_sender(payload);
    } else {
        Application::GetInstance().SendMcpMessage(payload);
    }
}

void McpServer::ReplyResult(int id, const std::string& result,
                            const ResponseSender& response_sender) {
    std::string payload = "{\"jsonrpc\":\"2.0\",\"id\":";
    payload += std::to_string(id) + ",\"result\":";
    payload += result;
    payload += "}";
    SendResponse(payload, response_sender);
}

void McpServer::ReplyError(int id, int code, const std::string& message,
                           const ResponseSender& response_sender) {
    std::string payload = "{\"jsonrpc\":\"2.0\",\"id\":";
    payload += std::to_string(id);
    payload += ",\"error\":{\"code\":";
    payload += std::to_string(code);
    payload += ",\"message\":\"";
    payload += message;
    payload += "\"}}";
    SendResponse(payload, response_sender);
}

void McpServer::ReplyError(int id, const std::string& message,
                           const ResponseSender& response_sender) {
    ReplyError(id, -32603, message, response_sender);
}

void McpServer::GetToolsList(int id, const std::string& cursor, bool list_user_only_tools,
                             const ResponseSender& response_sender) {
    const int max_payload_size = 8000;
    std::string json = "{\"tools\":[";

    bool found_cursor = cursor.empty();
    auto it = tools_.begin();
    std::string next_cursor = "";

    while (it != tools_.end()) {
        // 如果我们还没有找到起始位置，继续搜索
        if (!found_cursor) {
            if ((*it)->name() == cursor) {
                found_cursor = true;
            } else {
                ++it;
                continue;
            }
        }

        if (!list_user_only_tools && (*it)->user_only()) {
            ++it;
            continue;
        }

        // 添加tool前检查大小
        std::string tool_json = (*it)->to_json() + ",";
        if (json.length() + tool_json.length() + 30 > max_payload_size) {
            // 如果添加这个tool会超出大小限制，设置next_cursor并退出循环
            next_cursor = (*it)->name();
            break;
        }

        json += tool_json;
        ++it;
    }

    if (json.back() == ',') {
        json.pop_back();
    }

    if (json.back() == '[' && !tools_.empty()) {
        // 如果没有添加任何tool，返回错误
        ESP_LOGE(TAG, "tools/list: Failed to add tool %s because of payload size limit",
                 next_cursor.c_str());
        ReplyError(id, "Failed to add tool " + next_cursor + " because of payload size limit",
                   response_sender);
        return;
    }

    if (next_cursor.empty()) {
        json += "]}";
    } else {
        json += "],\"nextCursor\":\"" + next_cursor + "\"}";
    }

    ReplyResult(id, json, response_sender);
}

void McpServer::DoToolCall(int id, const std::string& tool_name, const cJSON* tool_arguments,
                           ResponseSender response_sender) {
    auto tool_iter = std::find_if(tools_.begin(), tools_.end(), [&tool_name](const auto& tool) {
        return tool->name() == tool_name;
    });

    if (tool_iter == tools_.end()) {
        ESP_LOGE(TAG, "tools/call: Unknown tool: %s", tool_name.c_str());
        ReplyError(id, -32602, "Unknown tool: " + tool_name, response_sender);
        return;
    }

    McpTool* tool = tool_iter->get();
    PropertyList arguments = tool->properties();
    for (auto& argument : arguments) {
        bool found = false;
        std::expected<void, std::string> validation;
        if (cJSON_IsObject(tool_arguments)) {
            auto value = cJSON_GetObjectItem(tool_arguments, argument.name().c_str());
            if (argument.type() == kPropertyTypeBoolean && cJSON_IsBool(value)) {
                validation = argument.set_value<bool>(value->valueint == 1);
                found = true;
            } else if (argument.type() == kPropertyTypeInteger && cJSON_IsNumber(value)) {
                validation = argument.set_value<int>(value->valueint);
                found = true;
            } else if (argument.type() == kPropertyTypeString && cJSON_IsString(value)) {
                validation = argument.set_value<std::string>(value->valuestring);
                found = true;
            } else if (value != nullptr) {
                ESP_LOGE(TAG, "tools/call: Invalid type for argument: %s", argument.name().c_str());
                ReplyError(id, -32602, "Invalid type for argument: " + argument.name(),
                           response_sender);
                return;
            }
        }

        if (found && !validation) {
            ESP_LOGE(TAG, "tools/call: %s", validation.error().c_str());
            ReplyError(id, -32602, validation.error(), response_sender);
            return;
        }

        if (!argument.has_default_value() && !found) {
            ESP_LOGE(TAG, "tools/call: Missing required argument: %s", argument.name().c_str());
            ReplyError(id, -32602, "Missing required argument: " + argument.name(),
                       response_sender);
            return;
        }
    }

    // Use main thread to call the tool
    auto& app = Application::GetInstance();
    app.Schedule([this, id, tool, arguments = std::move(arguments),
                  response_sender = std::move(response_sender)]() {
        auto result = tool->Call(arguments);
        if (!result) {
            ESP_LOGE(TAG, "tools/call: %s", result.error().c_str());
            ReplyError(id, result.error(), response_sender);
            return;
        }
        ReplyResult(id, *result, response_sender);
    });
}
