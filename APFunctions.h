#ifndef APFunctions_h
#define APFunctions_h

#include <WiFi.h>
#include <WiFiAP.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <LiquidCrystal.h>
#include <string.h>

extern const char *ssid;
extern const char *password;
extern bool angleFound;

extern int sAngle;
extern int serAngle; 
extern int sentAng;

extern AsyncWebServer server;
extern LiquidCrystal lcd;    

//Client angle
extern float clientInputFloat;

//LCD
extern const int rs, en, d4, d5, d6, d7;

void serverFunc(void);

String readSerAngle(void);

#endif