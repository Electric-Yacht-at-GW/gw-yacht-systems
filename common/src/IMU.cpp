#include "IMU.hpp"
#include <Arduino.h>
#include <Wire.h>

// Constants - register addresses and values
static const uint8_t I2C_ADDRESS = 0x28;

static const uint8_t REG_CHIP_ID = 0x00;
static const uint8_t REG_PAGE_ID = 0x07;
static const uint8_t REG_DATA_START = 0x1A;
static const uint8_t REG_ACCEL_START = 0x28;
static const uint8_t REG_CALIB_START = 0x35;
static const uint8_t REG_SYS_STAT = 0x39;
static const uint8_t REG_SYS_ERR = 0x3A;
static const uint8_t REG_UNIT_SEL = 0x3B;
static const uint8_t REG_OPR_MODE = 0x3D;
static const uint8_t REG_PWR_MODE = 0x3E;
static const uint8_t REG_SYS_TRIGGER = 0x3F;

static const uint8_t EXPECTED_CHIP_ID = 0xA0;
static const uint8_t MODE_CONFIG = 0x00;
static const uint8_t MODE_NDOF = 0x0C;
static const uint8_t POWER_NORMAL = 0x00;
static const uint8_t UNITS_DEG_MS2 = 0x00;
static const uint8_t RESET_COMMAND = 0x20;
static const uint8_t FUSION_RUNNING = 5;



bool ImuSensor::write_register(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(I2C_ADDRESS);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}



bool ImuSensor::read_registers(uint8_t start_reg, uint8_t* dest, uint8_t length) {
  Wire.beginTransmission(I2C_ADDRESS);
  Wire.write(start_reg);
  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  uint8_t recieved = (uint8_t)Wire.requestFrom((uint8_t)I2C_ADDRESS, (uint8_t)length);
  if (recieved < length) {
    return false;
  }

  for (uint8_t i=0; i<length; i++) {
    dest[i] = (uint8_t)Wire.read();
  }
  return true;

}



bool ImuSensor::wait_for_chip() {
  for (int attempt=0; attempt<10; attempt++) {
    uint8_t id = 0;
    write_register(REG_PAGE_ID, 0);
    if (read_registers(REG_CHIP_ID, &id, 1) && id == CHIP_ID_EXPECTED) {
      return true;
    }
    delay(100);
  }
  return false;
}


bool ImuSensor::begin() {
  started_ = false;

  Wire.begin();
  Wire.setClock(100000);
  delay(500);

  if (!wait_for_chip()) return false;

  if (!write_register(REG_SYS_TRIGGER, RESET_COMMAND)) return false;
  delay(700);
  if (!wait_for_chip()) return false;\

  if (!write_register(REG_OPR_MODE, MODE_CONFIG)) return false;
  delay(20);
  if (!write_register(REG_PWR_MODE, POWER_NORMAL)) return false;
  if (!write_register(REG_UNIT_SEL, UNITS_DEG_MS2)) return false;

  if (!write_register(REG_OPR_MODE, MODE_NDOF)) return false;
  delay(600);

  for (int attempt=0; attempt<10; attempt++) {
    if (read_registers(REG_SYS_STAT, &status_, 1) && read_registers(REG_SYS_ERR, &error_, 1) && status_ == FUSION_RUNNING && error_ == 0) {
      started_ = true;
      return true;
    }
    delay(50);
  }
  return false;
}

bool ImuSensor::read(ImuData& data) {
  if (!started_) return false;

  uint8_t b[20];
  if (!read_registers(REG_DATA_START, b, 20)) return false;

  int16_t yaw = (int16_t)(b[0] | (b[1] << 8));
  int16_t roll = (int16_t)(b[2] | (b[3] << 8));
  int16_t pitch = (int16_t)(b[4] | (b[5] << 8));
  int16_t ax = (int16_t)(b[14] | (b[15] << 8));
  int16_t ay = (int16_t)(b[16] | (b[17] << 8));
  int16_t az = (int16_t)(b[18] | (b[19] << 8));

  data.yaw = (uint16_t)yaw / 16.0f;
  data.roll = roll / 16.0f;
  data.pitch = pitch / 16.0f;
  data.accel_x = ax / 100.0f;
  data.accel_y = ay / 100.0f;
  data.accel_z = az / 100.0f;
  return true;
}



uint8_t ImuSensor::calibration() {
  uint8_t value = 0;
  if (started_) {
    read_registers(REG_CALIB_STAT, &value, 1);
  }
  return value;
}


