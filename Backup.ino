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
float OldA;
float totTime;
float NewA;
float NewAngA;
float oldx;
float oldy; 
float x;
float y;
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
int sampleinterval = 200;
ESP8266WebServer server(80);
Adafruit_MPU6050 mpu;


/* Just a little test message.  Go to http://192.168.4.1 in a web browser
   connected to this access point to see it.
*/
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
  
  velocityx = abs(ahalfx+aonex)*.27;
  vriemannx = abs(vonex+vhalfx)*.27;
  velocityy = abs(ahalfy+aoney)*.27;
  vriemanny = abs(voney+vhalfy)*.27;
  velocityz = abs(ahalfz+aonez)*.27;
  vriemannz = abs(vonez+vhalfz)*.27;
  distanceTravelledz = vriemannz;
  distanceTravelledy = vriemanny;
  distanceTravelledx = vriemannx;

  vhalfx = vriemannx;
  vhalfz = vriemannz;
  vhalfy = vriemanny;
  /* Print out the values */
   Serial.print("Acceleration X: ");
  Serial.print(a.acceleration.x);
  Serial.print(", Y: ");
  Serial.print(a.acceleration.y);
  Serial.println(" m/s^2");
  
   Serial.print("Velocity X: ");
  Serial.print(velocityx);
  Serial.print(", Y: ");
  Serial.print(velocityy);
  //Serial.print(", Z: ");
  //Serial.print(velocityz);
  Serial.println(" m/s");

   Serial.print("Displacement ");
  Serial.print("X: ");
  Serial.print(distanceTravelledx);
  Serial.print(", Y: ");
  Serial.print(distanceTravelledy);
  //Serial.print(", Z: ");
  //Serial.print(distanceTravelledz);
  Serial.println(" meters");

   Serial.print("Total Distance ");
  Serial.print("X: ");
  Serial.print(TotaldistanceTravelledx);
  Serial.print(", Y: ");
  Serial.print(TotaldistanceTravelledy);
  //Serial.print(", Z: ");
  //Serial.print(TotaldistanceTravelledz);
  Serial.println(" meters");

 float accelerationWithoutGravity = a.acceleration.x - 9.81; // Assuming gravity is approximately 9.81 m/s^2
  x = oldx + abs(0.5 * (a.acceleration.x * cos(a.orientation.z) * cos(a.orientation.x) -
                    a.acceleration.x * cos(a.orientation.z) * cos(g.orientation.x * sampleinterval)) * pow(sampleinterval, 2));
  y = oldy + abs(0.5 * (a.acceleration.y * cos(a.orientation.z) * cos(a.orientation.y) -
                    a.acceleration.y * cos(a.orientation.z) * cos(g.orientation.y * sampleinterval)) * pow(sampleinterval, 2));
  Serial.println("x: ");
  Serial.println(x);
  Serial.println("y: ");
  Serial.println(y);
    float distanceOnInterval = sqrt(pow(distanceTravelledx, 2) + pow(distanceTravelledy, 2));
  if (distanceOnInterval > 0.15 ) {
    finaldistance += sqrt(pow(distanceTravelledx, 2) + pow(distanceTravelledy, 2));
  }

  Serial.println("");

  Serial.println("");
  delay(sampleinterval);
  vonex = velocityx;
  aonex = a.acceleration.x;
  voney = velocityy;
  aoney = a.acceleration.y;
  vonez = velocityz;
  aonez = a.acceleration.z;
  if (distanceTravelledx > 0.15){ 
  TotaldistanceTravelledx += distanceTravelledx;
  }
  if (distanceTravelledy > 0.15){
  TotaldistanceTravelledy += distanceTravelledy;
  }
 // TotaldistanceTravelledz += distanceTravelledz;
}


