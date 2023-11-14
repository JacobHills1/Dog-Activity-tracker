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
float ariemannx; 
float vhalfx;
float vonex;
float vriemannx; 
float distanceTravelledy;
float ahalfy;
float aoney;
float ariemanny; 
float vhalfy;
float voney;
float vriemanny; 
float distanceTravelledz;
float ahalfz;
float aonez;
float ariemannz; 
float vhalfz;
float vonez;
float vriemannz; 
int sampleinterval = 500;
ESP8266WebServer server(80);
Adafruit_MPU6050 mpu;


/* Just a little test message.  Go to http://192.168.4.1 in a web browser
   connected to this access point to see it.
*/
void handleRoot() {
  server.send(200, "text/html", "<h1>Connected </h1>");
}

void setup() {

  
  delay(1000);
  Serial.begin(115200);
  Serial.println();
  Serial.print("Configuring access point...");
  /* You can remove the password parameter if you want the AP to be open. */
  WiFi.softAP(ssid, password);

  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);
  server.on("/", handleRoot);
  server.begin();
  Serial.println("HTTP server started");

   Serial.begin(115200);
  while (!Serial)
    delay(10); // will pause Zero, Leonardo, etc until serial console opens

  Serial.println("Adafruit MPU6050 test!");

  // Try to initialize!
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
  
  ariemannx = abs(ahalfx+aonex)*.27;
  vriemannx = abs(vonex+vhalfx)*.27;
  ariemanny = abs(ahalfy+aoney)*.27;
  vriemanny = abs(voney+vhalfy)*.27;
  ariemannz = abs(ahalfz+aonez)*.27;
  vriemannz = abs(vonez+vhalfz)*.27;
  distanceTravelledz = vriemannz;
  distanceTravelledy = vriemanny;
  distanceTravelledx = vriemannx;

  vhalfx = vriemannx;
  vhalfz = vriemannz;
  vhalfy = vriemanny;
  /* Print out the values */
  Serial.print("Velocity X: ");
  Serial.print(ariemannx);
  Serial.print(", Y: ");
  Serial.print(ariemanny);
  Serial.print(", Z: ");
  Serial.print(ariemannz);
  Serial.println(" m/s^2");

   Serial.print("actual Acceleration X: ");
  Serial.print(a.acceleration.x);
  Serial.print(", Y: ");
  Serial.print(a.acceleration.y);

    Serial.print("Velocity y: ");
  Serial.print(vriemannx);
  Serial.print(", Y: ");
  Serial.print(vriemanny);
  Serial.print(", Z: ");
  Serial.print(vriemannz);
  Serial.println(" m/s");

   Serial.print("displacement : ");
  Serial.print(distanceTravelledy);
  Serial.print(", Y: ");
  Serial.print(distanceTravelledx);
  Serial.print(", Z: ");
  Serial.print(distanceTravelledz);
  Serial.println(" meters");

   Serial.print(" total displacement : ");
  Serial.print(TotaldistanceTravelledy);
  Serial.print(", Y: ");
  Serial.print(TotaldistanceTravelledx);
  Serial.print(", Z: ");
  Serial.print(TotaldistanceTravelledz);
  Serial.println(" meters");

  //Serial.print("Rotation X: ");
  //Serial.print(g.gyro.x);
  //Serial.print(", Y: ");
  //Serial.print(g.gyro.y);
  //Serial.print(", Z: ");
  //Serial.print(g.gyro.z);
  //Serial.println(" rad/s");

  Serial.println("");

  Serial.println("");
  delay(sampleinterval);
  vonex = ariemannx;
  aonex = a.acceleration.x;
  voney = ariemanny;
  aoney = a.acceleration.y;
  vonez = ariemannz;
  aonez = a.acceleration.z;
  TotaldistanceTravelledx += distanceTravelledx;
  TotaldistanceTravelledy += distanceTravelledy;
  TotaldistanceTravelledz += distanceTravelledz;
}
