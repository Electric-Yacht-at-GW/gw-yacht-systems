#pragma once
#include <stdint.h>


struct ImuData {
  float yaw;
  float roll;
  float pitch;
  float accel_x;
  float accel_y;
  float accel_z;
};


class ImuSensor {
public:
  bool begin();
  bool read(ImuData& data);
  uint8_t calibration();

  // For debugging
  uint8_t status() const { return status_; }
  uint8_t error() const { return error_; }


private:
  bool write_register(uint8_t reg, uint8_t value);
  bool read_registers(uint8_t start_reg, uint8_t* dest, uint8_t length);
  bool wait_for_chip();
  
  bool started_ = false;
  uint8_t status_ = 0;
  uint8_t error_ = 0;
};
