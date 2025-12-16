#include <WiFi.h>
#include <HTTPClient.h>
#include <string.h>
#include <ESP32Servo.h>

// Servo and ADC declarations
#define SIG 35

static const int servoPin = 13;



int posDegrees = 0;
float FloatDegrees = posDegrees * 270.0 / 180.0;
float avgZero;
float AngleValue;

Servo servo1;
NetworkClient client;
String currentLine;
int sAngle;

void ZeroCalibration(void);
void encoderAngle(void);
String serialAngleInput(const char* serialServerName);
void sendEncoderAngle(float valueToSend);

// Wifi client declarations
const char *ssid = "WiFi_Servo";          // Change this to your WiFi SSID
const char *password = "esp_servo";  // Change this to your WiFi password

const char* serialServerName = "http://192.168.4.1/serial_angle";
const char* encoderServerName = "http://192.168.4.1/encoder_angle";

String angle;
String SerAngle;
int SerAngleInt;




const char *host = "192.168.4.1";        // This should not be changed
const int httpPort = 80;                        // This should not be changed



unsigned long previousMillis = 0;
const long interval = 5000; 







void setup() {
  Serial.begin(115200);

  // WiFi init ----------------------------------------------------------------
  Serial.println();
  Serial.println("*****************************");
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  //Servo and ADC init -------------------------------------------------------------
  servo1.attach(servoPin);

  //set the ADC resolution to 12 bits (0-4095) (but we want ~180 to 3700)
  analogReadResolution(12);
  delay(5000);
  ZeroCalibration();
  delay(5000);
}

void loop() {
  unsigned long currentMillis = millis();

  if(currentMillis - previousMillis >= interval) {
     // Check WiFi connection status
    if(WiFi.status()== WL_CONNECTED){ 
      SerAngle = serialAngleInput(serialServerName);

      Serial.println("Serial Angle: " + SerAngle);
      SerAngleInt = SerAngle.toInt();
      servo1.write(SerAngleInt*270/360);

      encoderAngle();
      sendEncoderAngle(AngleValue);
      previousMillis = currentMillis;
    }
    else {
      Serial.println("WiFi Disconnected");
    }
  }
  delay(1000);
}

// Servo and ADC function defenitions -------------------------------------------------------------------

void ZeroCalibration(void){
  servo1.write(0);
  delay(1000);  // Wait for servo arm to move to zero position

  int analogValueArr[50];
  int tot = 0;
  for(int i = 0; i < 50; i++){
    analogValueArr[i] = analogRead(SIG);
    //Serial.printf("analogValueArr[%d]: %d\n", i, analogValueArr[i]);
    tot += analogValueArr[i];
    delay(100);
  }
  
  avgZero = tot / 50.0;

  Serial.printf("Average Zero: %.2f\n", avgZero);
  delay(500);
}

void encoderAngle(void){
  int analogValueArr[5];
  int tot = 0;
  for(int i = 0; i < 5; i++){
    delay(50);
    analogValueArr[i] = analogRead(SIG);
    tot += analogValueArr[i];
  }

  float avgAnalogValue = tot / 5.0;
  int analogVolts = analogReadMilliVolts(SIG);

  AngleValue = ((avgAnalogValue - 140) / (3700.0 - avgZero)) *270.0;

  // print out the values 
  Serial.printf("ADC analog value = %.2f\n", avgAnalogValue);
  Serial.printf("ADC millivolts value = %d\n", analogVolts);
  Serial.printf("Angle value = %.2f\n", AngleValue);
}

// WiFi function defenitions -----------------------------------------------------------

String serialAngleInput(const char* serialServerName) {
  WiFiClient client;
  HTTPClient http;

  http.begin(client, serialServerName);

  int httpResponseCode = http.GET();

  String payload = "--";

  if (httpResponseCode > 0) {
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    payload = http.getString();
  }
  else {
    Serial.print("Error Code: ");
    Serial.println(httpResponseCode);
  }
  http.end();

  return payload;
}

void sendEncoderAngle(float valueToSend) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    // Construct the full URL with the parameter
    String url = encoderServerName + String("?value=") + String(valueToSend);
    
    http.begin(url); // Specify the URL
    int httpCode = http.GET();  // Send the HTTP GET request

    if (httpCode > 0) {
      // HTTP header has been send and server response header has been received
      Serial.printf("HTTP Response Code: %d\n", httpCode);

      // Print server response payload
      String payload = http.getString();
      Serial.println("Server Response: " + payload);
    } else {
      Serial.printf("HTTP GET request failed, error: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end(); // Close the connection
  }
}
