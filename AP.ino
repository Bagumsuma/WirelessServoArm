#include <WiFiAP.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <LiquidCrystal.h>

#include "APFunctions.h"

extern const char *ssid;
extern const char *password;
extern bool angleFound;
extern String currentLine;
extern int sAngle;
extern int serAngle; 
extern int sentAng;

//Client angle
extern float clientInputFloat;

//LCD
extern const int rs, en, d4, d5, d6, d7;


extern String readSerAngle(void);
extern void CheckforAngle(void);

extern AsyncWebServer server;
extern LiquidCrystal lcd;

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Configuring access point...");

  if (!WiFi.softAP(ssid, password)) {
    log_e("Soft AP creation failed.");
    while (1);
  }
  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);
  
  serverFunc();

  server.begin();

  Serial.println("Server started");

  lcd.begin(16, 2);
  lcd.print("Initialising...");
}

void loop() {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 2000){
    Serial.print("Current Stored Float value: ");
    Serial.println(clientInputFloat, 2);
    lastPrint = millis();
  }
}
