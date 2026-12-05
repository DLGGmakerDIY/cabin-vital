// FDRS 上行帧解析。格式依据 FDRS 2.0.1 库 fdrs_gateway_serial.h:216 的 sendSerial()，
// 以及网关 main.cpp:80-90 的心跳。约定文档：protocol/uart_gateway.md
#include "fdrs_frame.h"

#include <stddef.h>

#include "cJSON.h"
#include "fdrs_types.h"

// 跳过行首空白（网关不保证没有前导空格，串口线也可能带噪声字节）
static const char *skip_blanks(const char *p)
{
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    return p;
}

// 读一条 DataReading：{"id":N,"type":N,"data":F}
// 返回 true 表示这条是读数（已回调）
static bool parse_reading(const cJSON *item, fdrs_reading_cb_t cb, void *user)
{
    const cJSON *jtype = cJSON_GetObjectItemCaseSensitive(item, "type");
    const cJSON *jdata = cJSON_GetObjectItemCaseSensitive(item, "data");
    if (!cJSON_IsNumber(jtype) || !cJSON_IsNumber(jdata)) {
        return false;
    }

    const cJSON *jid = cJSON_GetObjectItemCaseSensitive(item, "id");
    const fdrs_reading_t r = {
        .id    = cJSON_IsNumber(jid) ? jid->valueint : -1,
        .type  = jtype->valueint,
        .value = jdata->valuedouble,
    };

    if (cb != NULL) {
        cb(&r, user);
    }
    return true;
}

// 读一条 SystemPacket：{"cmd":N,"param":N}
// 返回识别出的帧类别；不认识返回 FDRS_FRAME_UNKNOWN
static fdrs_frame_kind_t parse_system(const cJSON *item)
{
    const cJSON *jcmd = cJSON_GetObjectItemCaseSensitive(item, "cmd");
    if (!cJSON_IsNumber(jcmd)) {
        return FDRS_FRAME_UNKNOWN;
    }

    const cJSON *jparam = cJSON_GetObjectItemCaseSensitive(item, "param");
    const int cmd   = jcmd->valueint;
    const int param = cJSON_IsNumber(jparam) ? jparam->valueint : 0;

    if (cmd == FDRS_CMD_PING && param == FDRS_PING_REPLY) {
        return FDRS_FRAME_HEARTBEAT;
    }
    if (cmd == FDRS_CMD_TIME) {
        return FDRS_FRAME_TIME;
    }
    return FDRS_FRAME_UNKNOWN;
}

fdrs_frame_kind_t fdrs_frame_parse(const char *line, fdrs_reading_cb_t cb, void *user)
{
    if (line == NULL) {
        return FDRS_FRAME_NONE;
    }

    const char *p = skip_blanks(line);
    if (*p == '\0') {
        return FDRS_FRAME_NONE;
    }

    // 关键：FDRS 的每一帧都是"一行 JSON 数组"。行首不是 '[' 就是网关的调试日志，
    // 直接跳过 —— 不能当解析失败刷屏（protocol/uart_gateway.md §6-2）。
    if (*p != '[') {
        return FDRS_FRAME_NONE;
    }

    cJSON *root = cJSON_Parse(p);
    if (root == NULL) {
        return FDRS_FRAME_BAD_JSON;
    }

    if (!cJSON_IsArray(root)) {
        // 合法 JSON 但不是数组：不是我们认识的形制
        cJSON_Delete(root);
        return FDRS_FRAME_UNKNOWN;
    }

    fdrs_frame_kind_t kind = FDRS_FRAME_UNKNOWN;
    cJSON *item = NULL;
    cJSON_ArrayForEach(item, root)
    {
        if (!cJSON_IsObject(item)) {
            continue;
        }
        if (parse_reading(item, cb, user)) {
            // 一帧里可能既有读数也有系统包，读数优先（数据不能丢）
            kind = FDRS_FRAME_READING;
            continue;
        }
        if (kind != FDRS_FRAME_READING) {
            kind = parse_system(item);
        }
    }

    cJSON_Delete(root);
    return kind;
}
