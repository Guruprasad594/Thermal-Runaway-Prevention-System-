#include <WiFi.h>
#include <HTTPClient.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
const int currentPin = 35;  
float cooler_temp=27.7;
float sensorOffset = 0;  
const float sensitivity = 0.066;  
float readCurrent() {
  float totalVoltage = 0;
  for (int i = 0; i < 100; i++) {
    int adcValue = analogRead(currentPin);
    float voltage = (adcValue * 3.3) / 4095.0; 
    totalVoltage += voltage;
    delay(1);
  }
  float averageVoltage = totalVoltage / 100;
  float current = (averageVoltage - sensorOffset) / sensitivity; 
  if(current>0){
  return current;
}
 else{
  return 0;
 }
}
const char* ssid = "Airtel_shre_0704";
const char* password = "AirAirtel@1029*";
const char* server = "http://api.thingspeak.com";
const char* writeAPIKey = "YVJ6X1X1D4ENW48H";  
LiquidCrystal_I2C lcd(0x27, 16, 2); 
const int voltagePin = 34;  
const int oneWireBus = 4;  
const int buzzerPin = 15; 
const int coolerPin1 = 32; 
const int coolerPin2 = 33;  
OneWire oneWire(oneWireBus); 
DallasTemperature sensors(&oneWire); 
float totalDischargeRate = 0;
int readingsCount = 0;
float averageDischargeRate = 0;
bool buzzerState = false;
unsigned long previousMillis = 0;
const long interval = 250; 
bool warningActive = false;
void setup() {
  Serial.begin(74880);
  pinMode(voltagePin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(coolerPin1, OUTPUT);
  pinMode(coolerPin2, OUTPUT);
  digitalWrite(buzzerPin, LOW); 
  digitalWrite(coolerPin1, HIGH);
   digitalWrite(coolerPin2, HIGH);  
  sensors.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected");
  ////////////////////////
   float totalVoltage = 0;
  for (int i = 0; i < 100; i++) {
    int adcValue = analogRead(currentPin);
    float voltage = (adcValue * 3.3) / 4095.0;
    totalVoltage += voltage;
    delay(10);
  }
  sensorOffset = totalVoltage / 100.0;

  Serial.print("Calibrated sensor offset voltage: ");
  Serial.println(sensorOffset);
 
}

float getTemperature() {
  sensors.requestTemperatures();
  return sensors.getTempCByIndex(0);
}

void loop() {
  unsigned long currentMillis = millis();  
  if (WiFi.status() == WL_CONNECTED) {
    int voltage_1 = analogRead(voltagePin);
    float temperature = getTemperature();
    float batteryVoltage = (voltage_1 * 3.3 / 4095.0) * 5.0;  
    float batteryCurrent = readCurrent();
    float dischargeRate = batteryVoltage * batteryCurrent;
    totalDischargeRate += dischargeRate;
    readingsCount++;
    averageDischargeRate = totalDischargeRate / readingsCount;
    if (temperature >cooler_temp) {
      digitalWrite(coolerPin1, LOW);
      digitalWrite(coolerPin2, LOW);
       
    } else {
      digitalWrite(coolerPin1, HIGH);
      digitalWrite(coolerPin2, HIGH); 
    }
 
    if (temperature >warning_temp ) {
      warningActive = true;
      Serial.println("Warning: Very High Temperature!");
    } else {
      warningActive = false;
      digitalWrite(buzzerPin, LOW); 
    }  
    if (warningActive) {
      if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;
        buzzerState = !buzzerState;
        digitalWrite(buzzerPin, buzzerState);
      }
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("High Temperature");
      lcd.setCursor(3, 1);
      lcd.print(temperature);
      Serial.println("Warning: Very High Temperature!");
    } else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("V:");
      lcd.print(batteryVoltage, 1);
      lcd.print("V  I:");
      lcd.print(batteryCurrent, 1);
      lcd.print("A");
      lcd.setCursor(0, 1);
      lcd.print("T:");
      lcd.print(temperature, 1);
      lcd.print("C DR:");
      lcd.print(dischargeRate, 1);
      lcd.print("W");
    }
 
    HTTPClient http;
    String url = String(server) + "/update?api_key=" + writeAPIKey + 
                 "&field1=" + String(batteryVoltage) + 
                 "&field2=" + String(batteryCurrent) +
                 "&field3=" + String(temperature) +
                 "&field4=" + String(dischargeRate);
    http.begin(url);
    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.println("Data sent to ThingSpeak successfully");
      Serial.print("Battery Voltage: ");
      Serial.println(batteryVoltage);
      Serial.print("Battery current: ");
      Serial.println(batteryCurrent);
      Serial.print("Battery dischargeRate: ");
      Serial.println(batteryCurrent);
    } else {
      Serial.println("Error sending data to ThingSpeak");
      Serial.print("HTTP Code: ");
      Serial.println(httpCode);
    }
    http.end();
    delay(2000); 
  } else {
    Serial.println("WiFi disconnected");
  }
}
