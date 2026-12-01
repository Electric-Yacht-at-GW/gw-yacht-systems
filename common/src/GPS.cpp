#include "GPS.hpp"



static const uint32_t MAX_AGE_MS = 2000;



void GpsSensor::begin(HardwareSerial& port, uint32_t baud) {
  port_ = &port;
  port_->begin(baud);
}



bool GpsSensor::update() {
  if (port_ == nullptr) {
    return false;
  }

  bool got_sentence = false;
  while (port_->avalable() > 0) {
    if (gps_.encode(port_->read())) {
      got_sentence = true;
    }
  }
  return got_sentence;
}



bool GPSSensor::read(GpsData& data) {
  bool fresh = gps_.location.isValid() && gps_.location.age() < MAX_AGE_MS;

  data.latitude = gps_.location.lat();
  data.longitude = gps_.location.lng();
  data.altitude = (float)gps_.altitude.meters();
  data.speed_knots = (float)gps_.speed.knots();
  data.course = (float)gps_.course.deg();
  data.satellites = (int)gps_.satellites.value();
  data.hours = gps_.time.hour();
  data.minutes = gps_.time.minute();
  data.seconds = gps_.time.second();

  return fresh;
}

static GpsSensor gps;
void setup() {
  gps.begin(Serial1);
  Serial.println("GPS waiting for fix...");
}

void loop() {
  gps.update();

  GpsData d;
  if (gps.read(d)) {
    Serial.print("Latitude: "); 
    Serial.println(d.latitude, 6);
    Serial.print("Longitude: ");
    Serial.println(d.longitude, 6);
    Serial.print("Altitude: ");
    Serial.println(d.altitude);
    Serial.print("Satellites: ");
    Serial.println(d.satellites);
    Serial.print("Time: ");
    Serial.print(d.hours);
    Serial.print(":");
    Serial.println(d.minutes);
    Serial.print(":");
    Serial.println(d.seconds);

  } else {
    Serial.println("No fix yet");
  }
  delay(200);
}







