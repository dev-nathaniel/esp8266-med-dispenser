#include <ESP8266mDNS.h>

#include <ESP8266WebServer.h>

#include <NTPClient.h>

#include <SoftwareSerial.h>

#include <ArduinoOTA.h>

#include <ArduinoWiFiServer.h>
#include <ESP8266WiFi.h>
#include <ESP8266WiFiAP.h>
#include <ESP8266WiFiGeneric.h>
#include <ESP8266WiFiGratuitous.h>
#include <ESP8266WiFiMulti.h>
#include <ESP8266WiFiSTA.h>
#include <ESP8266WiFiScan.h>
#include <ESP8266WiFiType.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>
#include <WiFiClientSecureBearSSL.h>
#include <WiFiServer.h>
#include <WiFiServerSecureBearSSL.h>
#include <WiFiUdp.h>
#include <StreamString.h>

SoftwareSerial arduinoSerial(D4, D3); // RX, TX

ESP8266WebServer server(80);



String scheduledTime = "04:00";
String dosage = "1";

bool buzzed = false;


const char* ssid = "SSID";
const char* password = "PASS";

String ReadAPIKey = "3HASVD5YTRZXN4DX";
// const char* server = "https://api.thingspeak.com/channels/2974875/fields/1.json?api_key=3HASVD5YTRZXN4DX&results=2";

WiFiClient client;

WiFiUDP ntpUDP;

// Offset in seconds  (for UTC+1, it's 1 hour = 3600 seconds)
const long utcOffsetInSeconds = 3600;
NTPClient timeClient(ntpUDP, "pool.ntp.org", utcOffsetInSeconds, 60000); // sync every 60s

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  arduinoSerial.begin(9600);
  delay(1000);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.println("Connection Failed! Rebooting...");
    delay(500);
    ESP.restart();
  }

  timeClient.begin();

  // OTA setup
  ArduinoOTA.setHostname("esp8266-ota");
  ArduinoOTA.setPassword("yourOTAPassword");

  ArduinoOTA.begin();
  Serial.println("Ready for OTA");

  if (MDNS.begin("esp8266")) {
    Serial.println("MDNS responder started");
  }

  server.on("/", handleRoot);
  server.on("/settime", handleSetTime);
  server.begin();
  Serial.println("HTTP server started");
 
}

void loop() {
  // put your main code here, to run repeatedly:
  ArduinoOTA.handle();
  timeClient.update();
  // Serial.println(WiFi.localIP());
  String currentTime = timeClient.getFormattedTime().substring(0, 5); // HH:MM
  // Serial.println(currentTime);
  // Serial.print("scheduled time: ");
  // Serial.println(scheduledTime);

 

    if (currentTime == scheduledTime && !buzzed) {
      Serial.println("buzz");
      Serial.flush();
      buzzed = true;
    }



  
  if (arduinoSerial.available()) {
    Serial.print("From Arduino: ");
    String received = arduinoSerial.readStringUntil('\n');
    Serial.println(received);
  }

  
  server.handleClient();
  MDNS.update();
  delay(1000);
}

void handleRoot() {

  int sec = millis() / 1000;
  int min = sec / 60;
  int hr = min / 60;

  StreamString temp;
  temp.reserve(500);
  temp.printf("\
<html>\
    <head>\
      <meta name='viewport' content='width=device-width, initial-scale=1'>\
      <title>Smart Medication Dispenser</title>\
      <style>\
        body {\
          background-color: #f2f2f2;\
          font-family: Arial, sans-serif;\
          color: #333;\
          display: flex;\
          flex-direction: column;\
          align-items: center;\
          padding: 20px;\
        }\
        h1 {\
          color: #2c3e50;\
        }\
        form {\
          background-color: white;\
          padding: 20px;\
          border-radius: 10px;\
          box-shadow: 0 4px 8px rgba(0,0,0,0.1);\
          width: 300px;\
        }\
        input[type='text'], input[type='number'] {\
          width: 100%;\
          padding: 10px;\
          margin: 10px 0;\
          border: 1px solid #ccc;\
          border-radius: 5px;\
          box-sizing: border-box;\
        }\
        input[type='submit'] {\
          background-color: #4CAF50;\
          color: white;\
          padding: 10px;\
          width: 100%;\
          border: none;\
          border-radius: 5px;\
          cursor: pointer;\
          font-weight: bold;\
        }\
        input[type='submit']:hover {\
          background-color: #45a049;\
        }\
      </style>\
    </head>\
    <body>\
      <h1>Smart Medication Dispenser</h1>\
      <form action='/settime' method='get'>\
        <label for='time'>Time (HH:MM):</label>\
        <input name='time' type='text' placeholder='e.g. 14:30'><br>\
        <label for='dosage'>Dosage (pills):</label>\
        <input name='dosage' type='number' min='1' placeholder='e.g. 2'><br>\
        <input type='submit'>\
      </form>\
    </body>\
  </html>",
              hr, min % 60, sec % 60);
  server.send(200, "text/html", temp.c_str());
}

void handleSetTime() {
  if (server.hasArg("time")) {
    scheduledTime = server.arg("time");
    buzzed = false; // reset so it can buzz for new time
    Serial.println("New Scheduled Time: " + scheduledTime);
  }
  if (server.hasArg("dosage")) {
    dosage = server.arg("dosage");
    buzzed = false; // reset so it can buzz for new time
    Serial.println("New dosage: " + dosage);
  }
  int sec = millis() / 1000;
  int min = sec / 60;
  int hr = min / 60;
  StreamString temp;
  temp.reserve(500);
  temp.printf("<!DOCTYPE html>\
  <html>\
    <head>\
      <meta name='viewport' content='width=device-width, initial-scale=1'>\
      <title>Schedule Confirmed</title>\
      <style>\
        body {\
          background-color: #f9f9f9;\
          font-family: Arial, sans-serif;\
          color: #333;\
          display: flex;\
          flex-direction: column;\
          align-items: center;\
          padding: 40px;\
        }\
        .card {\
          background-color: #ffffff;\
          padding: 20px;\
          border-radius: 10px;\
          box-shadow: 0 4px 8px rgba(0,0,0,0.1);\
          width: 90%;\
          max-width: 400px;\
          text-align: center;\
        }\
        h2 {\
          color: #2c3e50;\
        }\
        a {\
          display: inline-block;\
          margin-top: 20px;\
          text-decoration: none;\
          color: #ffffff;\
          background-color: #4CAF50;\
          padding: 10px 20px;\
          border-radius: 5px;\
        }\
        a:hover {\
          background-color: #45a049;\
        }\
      </style>\
    </head>\
    <body>\
      <div class='card'>\
        <h2>Schedule Set Successfully!</h2>\
        <p><strong>Time:</strong> %s </p>\
        <p><strong>Dosage:</strong> %s pill(s)</p>\
        <a href='/'>Back to Home</a>\
      </div>\
    </body>\
  </html>",
                scheduledTime.c_str(), dosage.c_str());   
  server.send(200, "text/html", temp.c_str());
}
