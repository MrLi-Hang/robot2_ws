// IMU 单位边界回归：BMI088 驱动给出 °/s，Mahony 与 ROS 输出必须使用 rad/s。

#include "imu.h"
extern "C" {
#include "MahonyAHRS.h"
}

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>

static bool g_mock_read_ok = true;

extern "C" uint8_t BMI088_init(void) {
  return 0U;
}

extern "C" bool BMI088_read(float gyro[3], float accel[3], float *temperature) {
  if (!g_mock_read_ok) {
    return false;
  }
  gyro[0] = 0.0f;
  gyro[1] = 0.0f;
  gyro[2] = 1.0f;
  accel[0] = 0.0f;
  accel[1] = 0.0f;
  accel[2] = 0.0f;
  *temperature = 25.0f;
  return true;
}

static bool near(float actual, float expected, float tolerance) {
  if (std::fabs(actual - expected) <= tolerance) {
    return true;
  }
  std::fprintf(stderr, "actual=%f expected=%f tolerance=%f\n", actual,
      expected, tolerance);
  return false;
}

int main() {
  constexpr float kOneDegreeRad = 3.14159265358979f / 180.0f;
  constexpr int kSamplesPerSecond = 100;

  if (!imu_try_init()) {
    std::fprintf(stderr, "imu_try_init failed\n");
    return 1;
  }
  for (int sample = 0; sample < kSamplesPerSecond; ++sample) {
    if (!imu_update()) {
      std::fprintf(stderr, "imu_update failed at sample %d\n", sample);
      return 1;
    }
  }

  imu_data_t data{};
  imu_get_data(&data);
  if (!near(data.gyro[2], kOneDegreeRad, 1.0e-6f)) {
    return 1;
  }
  if (!near(data.angle[0], kOneDegreeRad, 5.0e-4f)) {
    return 1;
  }

  // P1 #11: BMI088_read 返回 false 时 imu_update 必须失败。
  g_mock_read_ok = false;
  assert(!imu_update());
  g_mock_read_ok = true;

  // P1 #10: MahonyAHRSupdateIMU 对 NaN / 极小加速度 / 零四元数必须安全。
  float q[4] = {1.0f, 0.0f, 0.0f, 0.0f};
  MahonyAHRSupdateIMU(q, NAN, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
  assert(std::isfinite(q[0]) && std::isfinite(q[1]) &&
         std::isfinite(q[2]) && std::isfinite(q[3]));
  MahonyAHRSupdateIMU(q, 0.0f, 0.0f, 0.0f, 1e-20f, 1e-20f, 1e-20f);
  assert(std::isfinite(q[0]) && std::isfinite(q[1]) &&
         std::isfinite(q[2]) && std::isfinite(q[3]));
  float q_zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
  MahonyAHRSupdateIMU(q_zero, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
  assert(std::isfinite(q_zero[0]) && near(q_zero[0], 1.0f, 5e-3f));
  return 0;
}
