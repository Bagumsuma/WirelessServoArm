#include "APFunctions.h"
#include <WiFi.h>
#include <WiFiAP.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <LiquidCrystal.h>
#include <string.h>

AsyncWebServer server(80);
const char *ssid = "WiFi_Servo";
const char *password = "esp_servo";
bool angleFound = false;
String currentLine;
NetworkClient client;
int sAngle = 30;
int serAngle; 
int sentAng;
float clientInputFloat = 0.0;

const int rs = 19, en = 23, d4 = 18, d5 = 17, d6 = 16, d7 = 15;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void serverFunc(void);
String readSerAngle(void);

void serverFunc(void){
    server.on("/serial_angle", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(200, "text/plain", readSerAngle().c_str());
    });

    server.on("/encoder_angle", HTTP_GET, [](AsyncWebServerRequest *request) {
        if(request -> hasParam("value")){
            String inputStr = request -> getParam("value") -> value();

            clientInputFloat = inputStr.toFloat();

            Serial.print("Received Angle: ");
            Serial.println(clientInputFloat, 2);
            lcd.setCursor(0, 1);
            lcd.clear();
            lcd.print("Angle: " + inputStr);
            request -> send(200, "text/plain", "Data received Successfully. Angle value: " + String(clientInputFloat, 2));
        }else {
            request-> send(400, "text/plain", "Error: Missing 'value' param");
        }
    });
}

String readSerAngle(void){
  while (Serial.available()) {
    char serRead = Serial.read();

    if(serRead == '\n'){
      if(currentLine.length() > 0){
        serAngle = currentLine.toInt();
        currentLine = "";

        if (currentLine.length() == 0) {
          // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
          // and a content-type so the client knows what's coming, then a blank line:
          client.println("HTTP/1.1 200 OK");
          client.println("Content-type:text/html");
          client.println();

          // the content of the HTTP response follows the header:
          client.print(serAngle);
            
          client.println("Remote IP: ");
          client.print(client.remoteIP());

          client.println();

          client.println("Local IP: ");
          client.print(client.localIP());
          // The HTTP response ends with another blank line:
          client.println();
          // break out of the while loop:
          //break;
        }
      }
    }
    else if(serRead != '\r') {
      currentLine += serRead;
    }
  }
  Serial.printf("serAngle: %d\n", serAngle);
  sentAng = 0;
  return String(serAngle);
}