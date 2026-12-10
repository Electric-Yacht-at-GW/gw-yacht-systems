#include "XBee.hpp"

void XBeeRadio::begin(HardwareSerial& port, uint32_t baud) {
  port_ = &port;
  port_ -> begin(baud);
}

void XBeeRadio::send(const GpsData& gps, bool gps_ok, const ImuData& imu, bool imu_ok) {
  if (port_ == nullptr) {
    return;
  }

  port->print("$,");
  
  port->print(gps_ok ? 1 : 0);
  port->print(',');
  port->print(gps.latitude, 6);
  port->print(',');
  port->print(gps.longitude, 6);
  port->print(',');
  port->print(gps.altitude, 1);
  port->print(',');
  port->print(gps.speed_knots, 1);
  port->print(',');
  port->print(gps.course, 1);
  port->print(',');
  port->print(gps.satellites);
  port->print(',');
  port->print(gps.hours);
  port->print(',');
  port->print(gps.minutes);
  port->print(',');
  port->print(gps.seconds);
  port->print(',');
  
  port->print(imu_ok ? 1 : 0);
  port->print(',');
  port->print(imu.yaw, 1);
  port->print(',');
  port->print(imu.roll, 1);
  port->print(',');
  port->print(imu.pitch, 1);
  port->print(',');
  port->print(imu.accel_x, 2);
  port->print(',');
  port->print(imu.accel_y, 2);
  port->print(',');
  port->print(imu.accel_z, 2);
}
