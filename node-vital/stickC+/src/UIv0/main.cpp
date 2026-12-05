// 240x135
#include <M5Unified.h>
#include "max30102_sensor_functions.h" // 驱动已迁至 lib/max30102_vital（保持小写，LDF 大小写敏感）
#include "Free_Fonts.h" //  M5.Display.setFreeFont(FSS24);

#include "heartrate_hex.h"
#include "oxygen_hex.h"

#include "fdrs_node_config.h"
#include <fdrs_node.h>

// StickC Plus 红色 LED（GPIO10，低电平点亮；若极性相反把下面两个参数对调即可）
#define LED_RED_PIN 10

// 创建M5Canvas对象用于显示数值（替代TFT_eSprite）
M5Canvas sprite = M5Canvas(&M5.Display);
M5Canvas labelSprite = M5Canvas(&M5.Display); // 用于显示标签的额外Sprite
M5Canvas batSprite = M5Canvas(&M5.Display);   // 右上角电池电量

// ---- 电池电量显示（右上角） ----
// AXP192 电量 = 电池电压线性映射 3.30~4.15V -> 0~100%，10 秒刷新一次
// 绘制放在数值 Sprite 之后推送，避免被数值区域的黑底覆盖
static unsigned long lastBatteryRead = 0;
static int lastBatteryLevel = -1;
static bool lastCharging = false;
static void updateBatteryDisplay(bool force = false)
{
  unsigned long now = millis();
  if (force || now - lastBatteryRead >= 10000)
  {
    lastBatteryRead = now;

    int level = M5.Power.getBatteryLevel();
    bool charging = (M5.Power.isCharging() == m5::Power_Class::is_charging_t::is_charging);

    // 读数异常（负值/超界）时直接问 AXP192 要电池电压，按同一曲线换算
    if (level < 0 || level > 100)
    {
      float batV = M5.Power.Axp192.getBatteryVoltage();
      level = (int)((batV - 3.30f) * 100.0f / (4.15f - 3.30f) + 0.5f);
      Serial.printf("[BATT] pmic=%d getBatteryLevel abnormal, batV=%.2fV -> %d%%\n",
                    (int)M5.Power.getType(), batV, level);
    }
    else
    {
      Serial.printf("[BATT] pmic=%d level=%d%% charging=%d\n",
                    (int)M5.Power.getType(), level, charging);
    }
    if (level < 0)
      level = 0;
    if (level > 100)
      level = 100;

    lastBatteryLevel = level;
    lastCharging = charging;
    batSprite.fillSprite(BLACK);
    batSprite.setTextColor(WHITE);
    char buf[12];
    snprintf(buf, sizeof(buf), "%s%d%%", charging ? "+" : "", level);
    // 右对齐到 Sprite 右缘。不要把 textdatum 传给 drawString：
    // 它的第 4 个参数是字体号，top_right 的值是 2，会改用 16px 的 Font2，
    // 并且仍按左上角从 x=58 往右画，60 宽的 Sprite 把整段字裁掉，屏幕上就看不到电量。
    batSprite.drawRightString(buf, 58, 1);
  }
  batSprite.pushSprite(180, 0); // 右上角 (180,0)~(240,18)
}

void setup()
{
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.println("[BOOT] node-vital stickC+ booting...");

  auto cfg = M5.config();

  M5.begin(cfg);
  Serial.println("[BOOT] M5.begin done");

  // 红色 LED 用于发送指示，默认熄灭
  pinMode(LED_RED_PIN, OUTPUT);
  digitalWrite(LED_RED_PIN, HIGH);

  // 启用外部电源输出 (hat) —— MAX30102 挂在 HAT 口，必须先开电再初始化传感器
  M5.Power.setExtPower(true);

  M5.Display.setRotation(1); // 横屏 - 使用M5.Display
  // GIMP 导出的 RGB565 数组为低字节在前，pushImage 前必须开启字节交换，否则颜色错乱
  M5.Display.setSwapBytes(true);

  // ---- 先把界面画出来：即使传感器初始化失败，屏幕上也能看到提示 ----
  // 创建Canvas用于数值显示区域 (尺寸足够显示心率和血氧数值)
  sprite.createSprite(100, 30); // 增大Sprite尺寸以适应更大字体
  sprite.setFreeFont(FSS18);    // 使用更大字体显示数值

  // 创建Canvas用于标签显示
  labelSprite.createSprite(50, 25); // 为标签显示创建缓冲区
  labelSprite.setFreeFont(FSS9);

  M5.Display.setFreeFont(FSS9); // 设置标签字体
  M5.Display.setTextSize(1);    // 使用较小的标签字体大小
  M5.Display.fillScreen(BLACK);

  // 显示初始界面，显示图标和标签
  M5.Display.pushImage(10, 0, heartrate.width, heartrate.height, (uint16_t *)heartrate.pixel_data);

  // 使用Sprite显示HR标签
  labelSprite.fillSprite(BLACK);
  labelSprite.setTextColor(WHITE);
  labelSprite.setCursor(0, 0);
  labelSprite.printf("HR: ");
  labelSprite.pushSprite(80, 10); // 推送标签到屏幕，Y坐标调整以对齐

  // 显示初始数值 "--"
  sprite.fillSprite(BLACK);
  sprite.setTextColor(WHITE);
  sprite.setCursor(0, 0);
  sprite.printf("--");
  sprite.pushSprite(115, 8); // 数值显示在标签后，使用更大字体

  M5.Display.pushImage(10, 64, oxygen.width, oxygen.height, (uint16_t *)oxygen.pixel_data);

  // 使用Sprite显示O2标签
  labelSprite.fillSprite(BLACK);
  labelSprite.setTextColor(WHITE);
  labelSprite.setCursor(0, 0);
  labelSprite.printf("O2: ");
  labelSprite.pushSprite(80, 70); // 推送标签到屏幕，Y坐标调整以对齐

  // 显示初始数值 "--%"
  sprite.fillSprite(BLACK);
  sprite.setTextColor(WHITE);
  sprite.setCursor(0, 0);
  sprite.printf("--%%");
  sprite.pushSprite(115, 68); // 数值显示在标签后，使用更大字体

  // 显示"put Finger"提示，使用较小字体并放在屏幕底部
  M5.Display.setFreeFont(FF10);       // 使用更小的字体显示提示信息
  M5.Display.setCursor(80 + 20, 110); // 放在屏幕底部中央位置
  M5.Display.setTextColor(WHITE, BLACK);
  M5.Display.printf("put Finger");
  M5.Display.setFreeFont(FSS18); // 恢复字体大小
  Serial.println("[BOOT] UI ready");

  // 右上角电池电量
  batSprite.createSprite(60, 18);
  batSprite.setFreeFont(FSS9);
  updateBatteryDisplay(true);

  // ---- 再初始化MAX30102传感器 ----
  if (!initMAX30102Sensor())
  {
    Serial.println(F("MAX30102 initialization failed. Check HAT wiring / power."));
    M5.Display.setFreeFont(FF10);
    M5.Display.setCursor(60, 110);
    M5.Display.setTextColor(WHITE, BLACK);
    M5.Display.printf("MAX30102 ERR!");
    while (1)
      delay(100); // 屏幕保持错误提示，不再盲等
  }
  Serial.println("[BOOT] MAX30102 ok");

  beginFDRS();
}

void loop()
{
  // M5.update();
  // delay(10);

  M5.update();           // 刷新按键与电源状态
  sensorLoop();          // 采集并计算心率 / 血氧

  // 红色 LED (GPIO10) 发送指示：点亮到时后自动熄灭（低电平点亮，非阻塞）
  static unsigned long ledOffAt = 0;
  if (ledOffAt && millis() >= ledOffAt)
  {
    digitalWrite(LED_RED_PIN, HIGH);
    ledOffAt = 0;
  }

  int displayHeartRate = 0;
  int currentSPO2 = 0;
  bool hrReady = false;
  bool spo2Ready = false;

  // Update display
  if (num_fail < 10)
  {
    currentSPO2 = getCurrentSPO2();

    // 更新心率数值部分（只更新数值，标签保持不变）
    sprite.fillSprite(BLACK); // 清除背景
    sprite.setTextColor(WHITE);
    sprite.setCursor(0, 0);
    if (heartRateValid())
    {
      displayHeartRate = getAverageHeartRate();
      sprite.printf("%d", displayHeartRate);
      hrReady = true;
    }
    else
    {
      sprite.printf("--");
    }
    sprite.pushSprite(115, 8); // 推送心率数值到屏幕标签后的位置

    // 更新血氧数值部分（只更新数值，标签保持不变）
    sprite.fillSprite(BLACK); // 清除背景
    sprite.setTextColor(WHITE);
    sprite.setCursor(0, 0);
    if (validSPO2 && currentSPO2 > 0)
    {
      sprite.printf("%d%%", currentSPO2);
      spo2Ready = true;
    }
    else
    {
      sprite.printf("--");
    }
    sprite.pushSprite(115, 68); // 推送血氧数值到屏幕标签后的位置

    // 清除"No Finger!!"文本（如果之前显示过）
    M5.Display.fillRect(100, 110, 240, 20, BLACK);
  }
  else
  {
    // 显示默认心率数值
    sprite.fillSprite(BLACK); // 清除背景
    sprite.setTextColor(WHITE);
    sprite.setCursor(0, 0);
    sprite.printf("--");
    sprite.pushSprite(115, 8); // 推送心率数值到屏幕

    // 显示默认血氧数值
    sprite.fillSprite(BLACK); // 清除背景
    sprite.setTextColor(WHITE);
    sprite.setCursor(0, 0);
    sprite.printf("--");
    sprite.pushSprite(115, 68); // 推送血氧数值到屏幕

    // 显示"No Finger!"提示，使用较小字体并放在屏幕底部
    M5.Display.setFreeFont(FF10);       // 使用更小的字体显示提示信息
    M5.Display.setCursor(80 + 20, 110); // 放在屏幕底部中央位置
    M5.Display.setTextColor(WHITE, BLACK);
    M5.Display.printf("No Finger!");
    M5.Display.setFreeFont(FSS18); // 恢复字体大小
  }

  // 右上角电量：每圈只推小 Sprite，读数 10 秒一次（在数值 Sprite 之后推，防止被黑底盖住）
  updateBatteryDisplay();

  // 每秒一个节拍；只有真有有效数据才打包发送，没数据时不发送也不打印
  static unsigned long lastFDRSSend = 0;
  if (millis() - lastFDRSSend > 1000)
  {
    lastFDRSSend = millis();
    if (hrReady || spo2Ready)
    {
      if (hrReady)
        loadFDRS((float)displayHeartRate, HEART_RATE_T);
      if (spo2Ready)
        loadFDRS((float)currentSPO2, SPO2_T);
      if (sendFDRSAsync())
      {
        DBG("Vital data sent.");
        // 每次发送 FDRS 数据，红灯闪一下（40ms 后在 loop 顶部自动熄灭）
        digitalWrite(LED_RED_PIN, LOW);
        ledOffAt = millis() + 40;
      }
      else
      {
        DBG("Send failed.");
      }
    }
  }

  loopFDRS(); // 维持 FDRS 后台（ESP-NOW 回包、时间同步等）

  // Send samples and results to serial terminal (参考代码中的功能)
  // Serial.print(F("red="));
  // Serial.print(redBuffer[99], DEC);
  // Serial.print(F(", ir="));
  // Serial.print(irBuffer[99], DEC);

  // Serial.print(F(", HR="));
  // Serial.print(getAverageHeartRate(), DEC); // Using average heart rate

  // Serial.print(F(", HRvalid="));
  // Serial.print(validHeartRate, DEC);

  // Serial.print(F(", SPO2="));
  // Serial.print(getCurrentSPO2(), DEC);

  // Serial.print(F(", SPO2Valid="));
  // Serial.println(validSPO2, DEC);
}