#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

#ifndef APSSID
#define APSSID "DogTracker"
#define APPSK "SavingGrace"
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
float fixedaccelx;
float fixedaccely;
float fixedaccelz;
float totalanglex;
float totalangley;
float Actvelocityx;
float Actvelocityy;
float Actvelocityz;
float totaltime = 0; 
int sampleinterval = 100;
ESP8266WebServer server(80);
Adafruit_MPU6050 mpu;


/* Just a little test message.  Go to http://192.168.4.1 in a web browser
   connected to this access point to see it.
*/
void handleRoot() {
  String html = "<h1>Your Dog's Activity</h1>";
    html += "<p>Final Distance Traveled: " + String(finaldistance) + " meters</p>";
    html += "<p>Total Time Active: " +String(totaltime/60000) + " minutes<p>";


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
  
  Serial.print("Rotation X: ");
  Serial.print(g.gyro.x-.02);
  Serial.print(", Y: ");
  Serial.print(g.gyro.y);
  Serial.print(", Z: ");
  Serial.print(g.gyro.z);
  Serial.print(" rad/s");
  ghalfx = g.gyro.x-.02;
  ghalfy = g.gyro.y;
  ghalfz = g.gyro.z;

if (((gonex+ghalfx)*0.175)>.02){
  anglex = (gonex+ghalfx)*0.175;
}
if (((goney+ghalfy)*0.175)>.02){
  angley = (goney+ghalfy)*0.175;
}
if (((gonez+ghalfz)*0.175)>.02){
  anglez = (gonez+ghalfz)*0.175;
}
  gonex = g.gyro.x-.02;
  goney = g.gyro.y;
  gonez = g.gyro.z;
  Serial.println("");
  Serial.print("Angle X: ");
  Serial.print(anglex);
  Serial.print(", Y: ");
  Serial.print(angley);
  Serial.print(", Z: ");
  Serial.println(anglez);

  fixedaccelx = abs(a.acceleration.x) - abs(a.acceleration.x*cos(anglex));
  fixedaccely = abs(a.acceleration.y) - abs(a.acceleration.y*cos(angley));
  fixedaccelz = abs(a.acceleration.z) - abs(a.acceleration.z*cos(anglez));
  
  ahalfx = fixedaccelx; 
  ahalfy = fixedaccely; 
  ahalfz = fixedaccelz; 
  
  velocityx = abs(ahalfx+aonex)*0.175;
  vriemannx = abs(vonex+vhalfx)*0.175;
  velocityy = abs(ahalfy+aoney)*0.175;
  vriemanny = abs(voney+vhalfy)*0.175;
  velocityz = abs(ahalfz+aonez)*0.175;
  vriemannz = abs(vonez+vhalfz)*0.175;
  distanceTravelledz = abs(vriemannz*cos(anglez));
  distanceTravelledy = abs(vriemanny*cos(angley));
  distanceTravelledx = abs(vriemannx*cos(anglex));
  Actvelocityz = abs(velocityz*cos(anglez));
  Actvelocityy = abs(velocityy*cos(angley));
  Actvelocityx = abs(velocityx*cos(anglex));

  vhalfx = vriemannx;
  vhalfz = vriemannz;
  vhalfy = vriemanny;
  /* Print out the values */
   Serial.print("Acceleration X: ");
  Serial.print(fixedaccelx);
  Serial.print(", Y: ");
  Serial.print(fixedaccely);
  Serial.print(", Z: ");
  Serial.print(fixedaccelz);
  Serial.println(" m/s^2");
  
   Serial.print("Velocity X: ");
  Serial.print(velocityx);
  Serial.print(", Y: ");
  Serial.print(velocityy);
  Serial.print(", Z: ");
  Serial.print(velocityz);
  Serial.println(" m/s");

   Serial.print("Displacement ");
  Serial.print("X: ");
  Serial.print(distanceTravelledx);
  Serial.print(", Y: ");
  Serial.print(distanceTravelledy);
  Serial.print(", Z: ");
  Serial.print(distanceTravelledz);
  Serial.println(" meters");

   Serial.print("Total Distance ");
  Serial.print("X: ");
  Serial.print(TotaldistanceTravelledx);
  Serial.print(", Y: ");
  Serial.print(TotaldistanceTravelledy);
  Serial.print(", Z: ");
  Serial.print(TotaldistanceTravelledz);
  Serial.print(" meters");

   float distanceOnInterval = sqrt(pow(distanceTravelledx, 2) + pow(distanceTravelledy, 2) + pow(distanceTravelledz, 2));
  if (distanceOnInterval > 0.1 ) {
    finaldistance += sqrt(pow(distanceTravelledx, 2) + pow(distanceTravelledy, 2) + pow(distanceTravelledz, 2));
    totaltime += sampleinterval;
  }
  Serial.println("");
Serial.print("Overall distance:");
  Serial.println(finaldistance);
Serial.print("Total Time: ");
Serial.print(totaltime/60000);
Serial.println(" minutes");
  Serial.println("");
  delay(sampleinterval);
  vonex = velocityx;
  aonex = fixedaccelx;
  voney = velocityy;
  aoney = fixedaccely;
  vonez = velocityz;
  aonez = fixedaccelz;
 // if (distanceTravelledx > 0.1){ 
  TotaldistanceTravelledx += distanceTravelledx;
  
  if (distanceTravelledy > 0.01){
  TotaldistanceTravelledy += distanceTravelledy;
  }
  if (distanceTravelledz > 0.05){
  TotaldistanceTravelledz += distanceTravelledz;
  }
}
