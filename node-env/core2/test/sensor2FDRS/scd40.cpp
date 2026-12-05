#include "scd40.h"

#include <SensirionI2cScd4x.h>   // 类名 SensirionI2cScd4x（注意是小写 c）

static SensirionI2cScd4x sSensor;
static int16_t sLastErr = 0;

// 统一收口：记下错误码，返回"是否成功"。
static bool ok(int16_t err)
{
  sLastErr = err;
  return err == 0;
}

void scd40_init(TwoWire &bus)
{
  sSensor.begin(bus, SCD40_I2C_ADDR);
}

int16_t scd40_selftest(uint16_t *statusOut)
{
  uint16_t status = 0;
  int16_t  err = sSensor.performSelfTest(status);   // 内部等约 10 s
  if (statusOut) {
    *statusOut = status;
  }
  ok(err);
  return err;
}

int16_t scd40_read_serial(uint64_t *serialOut)
{
  uint64_t sn = 0;
  int16_t  err = sSensor.getSerialNumber(sn);
  if (serialOut) {
    *serialOut = sn;
  }
  ok(err);
  return err;
}

int16_t scd40_start_periodic()
{
  int16_t err = sSensor.startPeriodicMeasurement();
  ok(err);
  return err;
}

int16_t scd40_stop_periodic()
{
  int16_t err = sSensor.stopPeriodicMeasurement();
  ok(err);
  return err;
}

bool scd40_poll(Scd40Reading *out)
{
  if (!out) {
    return false;
  }

  // 先问"有没有新数据"。直接 readMeasurement 在没数据时芯片会 NACK，
  // 每秒轮询一次会刷一堆错误，所以按官方推荐先查 ready。
  bool ready = false;
  if (!ok(sSensor.getDataReadyStatus(ready))) {
    return false;
  }
  if (!ready) {
    return false;
  }

  uint16_t co2  = 0;
  float    temp = 0.0f;
  float    hum  = 0.0f;
  if (!ok(sSensor.readMeasurement(co2, temp, hum))) {
    return false;
  }
  if (co2 == 0) {   // 芯片手册：0 表示这次采样无效，丢弃
    return false;
  }

  out->co2_ppm     = co2;
  out->temp_c      = temp;
  out->humidity_rh = hum;
  return true;
}

int16_t scd40_last_error()
{
  return sLastErr;
}

const char *scd40_error_text(int16_t err)
{
  static char tmp[64];
  if (err == 0) {
    return "OK";
  }
  errorToString((uint16_t)err, tmp, sizeof(tmp));
  return tmp;
}
