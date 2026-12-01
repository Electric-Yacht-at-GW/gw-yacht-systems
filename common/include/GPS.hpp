#pragma once
#include <Arduino.h>
#include <TinyGPSPlus.h>

struct GpsData {
  double latitude;
  double longitude;
  float altitude;
  float speed_knots;
  float course;
  int satellites;
  int hours;
  int minutes;
  int seconds;
};

class GpsSensor {
public:
  void begin(HardwareSerial& port, uint32_t baud = 9600);
  bool update();
  bool read(GpsData& data);

private:
  TinyGPSPlus gps_;
  HardwareSerial* port_ = nullptr;
};
