#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <Hash.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MPU6050_light.h>

#define SDA_PIN 4  // Replace with your desired SDA pin
#define SCL_PIN 5  // Replace with your desired SCL pin

const char* ssid = "Activity Tracker";
const char* password = "123456789";

MPU6050 mpu;
float distanceTraveled = 0.0; 

const long interval = 10000;  // Updates DHT readings every 10 seconds

// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    html {
     font-family: Arial;
     display: inline-block;
     margin: 0px auto;
     text-align: center;
    }
    h2 { font-size: 3.0rem; }
    p { font-size: 3.0rem; }
    .units { font-size: 1.2rem; }
    .dht-labels{
      font-size: 1.5rem;
      vertical-align:middle;
      padding-bottom: 15px;
    }
  </style>
</head>
<body>
  <h2>ESP8266 MPU6050 Server</h2>
  <p>
    <span class="dht-labels">Distance Traveled</span> 
    <span id="distance">%DISTANCE%</span>
    <sup class="units">m</sup>
  </p>
</body>
<script>
setInterval(function ( ) {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      document.getElementById("distance").innerHTML = this.responseText;
    }
  };
  xhttp.open("GET", "/distance", true);
  xhttp.send();
}, 10000 ) ;
</script>
</html>)rawliteral";

void setup() {
  Wire.begin(SDA_PIN, SCL_PIN);
  mpu.begin();
  mpu.calcGyroOffsets();

  Serial.begin(115200);
  Serial.print("Setting AP (Access Point)...");
  WiFi.softAP(ssid, password);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", index_html);
  });

  server.on("/distance", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/plain", String(distanceTraveled).c_str());
  });

  server.begin();
}

void loop() {
  unsigned long currentMillis = millis();

  // Read MPU6050 data
  mpu.update();

  // Calculate distance traveled using accelerometer data from MPU6050
  float acceleration = mpu.calcRealAccel(mpu.ax); 
  distanceTraveled += 0.5 * acceleration * pow(interval / 1000.0, 2); 

  delay(interval);

  // Here you can add other functionalities that you might need to run in the loop.
}
