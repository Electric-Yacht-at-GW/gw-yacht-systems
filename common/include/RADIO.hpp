#pragma once
#include <Arduino.h>
#include "GPS.hpp"
#include "IMU.hpp"

class XBeeRadio {
public:
  void begin(HardwareSerial& port, uint32_t baud = 9600);
  void send(const GpsData& gps, bool gps_ok, const ImuData& imu, bool imu_ok);

private:
  HardwareSerial* port_ = nullptr;
};

