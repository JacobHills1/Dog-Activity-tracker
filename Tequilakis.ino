#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

#ifndef APSSID
#define APSSID "ESPap"
#define APPSK "thereisnospoon"
#endif

/* Set these to your desired credentials. */
const char *ssid = APSSID;
const char *password = APPSK;
int myTime = millis();
float distanceTravelledx;
float TotaldistanceTravelledx;
float TotaldistanceTravelledy;
float TotaldistanceTravelledz;
float ahalfx;
float aonex;
float velocityx;
float vhalfx;
float vonex;
float vriemannx;
float distanceTravelledy;
float ahalfy;
float aoney;
float velocityy;
float vhalfy;
float voney;
float vriemanny;
float distanceTravelledz;
float ahalfz;
float aonez;
float velocityz;
float vhalfz;
float vonez;
float finaldistance;
float vriemannz;
float ghalfx;
float ghalfy;
float ghalfz;
float gonex;
float goney;
float gonez;
float anglex;
float angley;
float anglez;
int sampleinterval = 350;
ESP8266WebServer server(80);
Adafruit_MPU6050 mpu;

// Complementary filter constant
float alpha = 0.70;

void handleRoot() {
  String html = "<h1>Connected</h1>";
  html += "<p>Total Distance Traveled X: " + String(TotaldistanceTravelledx) + " meters</p>";
  html += "<p>Total Distance Traveled Y: " + String(TotaldistanceTravelledy) + " meters</p>";
  html += "<p>final Distance Traveled: " + String(finaldistance) + " meters</p>";

  server.send(200, "text/html", html);
}

void setup() {
  finaldistance = 0;

  delay(1000);
  Serial.begin(115200);
  Serial.println();
  Serial.print("Configuring access point...");
  WiFi.softAP(ssid, password);

  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);
  server.on("/", handleRoot);
  server.begin();
  Serial.println("HTTP server started");

  Serial.begin(115200);
  while (!Serial)
    delay(10);

  Serial.println("Adafruit MPU6050 test!");

  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  Serial.print("Accelerometer range set to: ");
  switch (mpu.getAccelerometerRange()) {
    case MPU6050_RANGE_2_G:
      Serial.println("+-2G");
      break;
    case MPU6050_RANGE_4_G:
      Serial.println("+-4G");
      break;
    case MPU6050_RANGE_8_G:
      Serial.println("+-8G");
      break;
    case MPU6050_RANGE_16_G:
      Serial.println("+-16G");
      break;
  }
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  Serial.print("Gyro range set to: ");
  switch (mpu.getGyroRange()) {
    case MPU6050_RANGE_250_DEG:
      Serial.println("+- 250 deg/s");
      break;
    case MPU6050_RANGE_500_DEG:
      Serial.println("+- 500 deg/s");
      break;
    case MPU6050_RANGE_1000_DEG:
      Serial.println("+- 1000 deg/s");
      break;
    case MPU6050_RANGE_2000_DEG:
      Serial.println("+- 2000 deg/s");
      break;
  }

  mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);
  Serial.print("Filter bandwidth set to: ");
  switch (mpu.getFilterBandwidth()) {
    case MPU6050_BAND_260_HZ:
      Serial.println("260 Hz");
      break;
    case MPU6050_BAND_184_HZ:
      Serial.println("184 Hz");
      break;
    case MPU6050_BAND_94_HZ:
      Serial.println("94 Hz");
      break;
    case MPU6050_BAND_44_HZ:
      Serial.println("44 Hz");
      break;
    case MPU6050_BAND_21_HZ:
      Serial.println("21 Hz");
      break;
    case MPU6050_BAND_10_HZ:
      Serial.println("10 Hz");
      break;
    case MPU6050_BAND_5_HZ:
      Serial.println("5 Hz");
      break;
  }

  Serial.println("");
  delay(100);
}

void loop() {
  server.handleClient();
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  ahalfx = a.acceleration.x;
  ahalfy = a.acceleration.y;
  ahalfz = a.acceleration.z;

  // Apply the complementary filter to remove gravity effect
  float accelAngleX = atan2(ahalfy, ahalfz) * 180.0 / PI;
  float accelAngleY = atan2(-ahalfx, ahalfz) * 180.0 / PI;
  float gyroAngleX = anglex + (ghalfx * 0.00035); // 0.00035 is the sample interval in seconds
  float gyroAngleY = angley + (ghalfy * 0.00035); // 0.00035 is the sample interval in seconds

  anglex = alpha * gyroAngleX + (1 - alpha) * accelAngleX;
  angley = alpha * gyroAngleY + (1 - alpha) * accelAngleY;

  // Calculate corrected acceleration
  float correctedAccelX = ahalfx - sin(angley * (PI / 180.0)) * 9.81;
  float correctedAccelY = ahalfy + sin(anglex * (PI / 180.0)) * 9.81;

  velocityx = abs(correctedAccelX + aonex) * 0.095;
  vriemannx = abs(vonex + vhalfx) * 0.095;
  velocityy = abs(correctedAccelY + aoney) * 0.095;
  vriemanny = abs(voney + vhalfy) * 0.095;
  velocityz = abs(ahalfz + aonez) * 0.095;
  vriemannz = abs(vonez + vhalfz) * 0.095;
  distanceTravelledz = vriemannz;
  distanceTravelledy = vriemanny;
  distanceTravelledx = vriemannx;

  vhalfx = vriemannx;
  vhalfz = vriemannz;
  vhalfy = vriemanny;

  Serial.print("Acceleration X: ");
  Serial.print(correctedAccelX);
  Serial.print(", Y: ");
  Serial.print(correctedAccelY);
  Serial.println(" m/s^2");

  Serial.print("Velocity X: ");
  Serial.print(velocityx);
  Serial.print(", Y: ");
  Serial.print(velocityy);
  Serial.println(" m/s");

  Serial.print("Displacement ");
  Serial.print("X: ");
  Serial.print(distanceTravelledx);
  Serial.print(", Y: ");
  Serial.print(distanceTravelledy);
  Serial.println(" meters");

  Serial.print("Total Distance ");
  Serial.print("X: ");
  Serial.print(TotaldistanceTravelledx);
  Serial.print(", Y: ");
  Serial.print(TotaldistanceTravelledy);
  Serial.println(" meters");

  float distanceOnInterval = sqrt(pow(distanceTravelledx, 2) + pow(distanceTravelledy, 2));
  if (distanceOnInterval > 0.10) {
    finaldistance += sqrt(pow(distanceTravelledx, 2) + pow(distanceTravelledy, 2));
  }

  Serial.println("");
  delay(sampleinterval);

  vonex = velocityx;
  aonex = correctedAccelX;
  voney = velocityy;
  aoney = correctedAccelY;
  vonez = velocityz;
  aonez = ahalfz;
  if (distanceTravelledx > 0.10) {
    TotaldistanceTravelledx += distanceTravelledx;
  }
  if (distanceTravelledy > 0.10) {
    TotaldistanceTravelledy += distanceTravelledy;
  }
}
