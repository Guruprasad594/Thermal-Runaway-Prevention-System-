#include <WiFi.h>
#include <HTTPClient.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
//////////
const int currentPin = 35; 
float sensorOffset = 0;
const float sensitivity = 0.066; // ACS712-30A has 66mV/A
const float vRef = 5.0;          // For 5V ADC range (not standard on ESP32)
const int adcMax = 4095; 

// Function to read current from ACS712
float readCurrent() {
  float totalVoltage = 0;
  for (int i = 0; i < 100; i++) {
    int adcValue = analogRead(currentPin);
    float voltage = (adcValue * vRef) / adcMax;  // 5V reference
    totalVoltage += voltage;
    delay(1);
  }
  float avgVoltage = totalVoltage / 100;
  float current = (avgVoltage - sensorOffset) / sensitivity; 
  if(current>0.0){
  return current;
}
 else{
  return 0;
 }
}
const char* ssid = "realme 6i";
const char* password = "11111111";

// ThingSpeak settings
const char* server = "http://api.thingspeak.com";
const char* writeAPIKey = "AJ5F83GZOTCAYTBF"; 
LiquidCrystal_I2C lcd(0x27, 16, 2);  

// Pins for sensors
const int voltagePin = 34; // Pin for voltage sensor

const int oneWireBus = 4; // DS18B20 data pin connected to GPIO 4
const int buzzerPin = 15; // Pin for the buzzer
const int coolerPin1 = 32; // Pin for the thermoelectric cooler
const int coolerPin2 = 33;
OneWire oneWire(oneWireBus);  // Setup a oneWire instance to communicate with any OneWire device
DallasTemperature sensors(&oneWire); // Pass our oneWire reference to Dallas Temperature

// Variables for average discharge rate calculation
float totalDischargeRate = 0;
int readingsCount = 0;
float averageDischargeRate = 0;

// Variables for buzzer control
bool buzzerState = false;
unsigned long previousMillis = 0;
const long interval = 250; // Interval for buzzer blink duration

// Variables for temperature warning
bool warningActive = false;

void setup() {
  Serial.begin(74880);
  pinMode(voltagePin, INPUT);
  // pinMode(currentPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(coolerPin1, OUTPUT);
  pinMode(coolerPin2, OUTPUT);
  digitalWrite(buzzerPin, LOW); // Turn off the buzzer initially
  digitalWrite(coolerPin1, HIGH); // Turn off the cooler initially
  digitalWrite(coolerPin2, HIGH);
  // Initialize DS18B20 sensor
  sensors.begin();
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");

  // Connect to WiFi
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
    float voltage = (adcValue * vRef) / adcMax;
    totalVoltage += voltage;
    delay(10);
  }
  sensorOffset = totalVoltage / 100.0;

  Serial.print("Calibrated sensor offset voltage: ");
  Serial.println(sensorOffset);
  ///////////////////////
}

float getTemperature() {
  sensors.requestTemperatures();
  return sensors.getTempCByIndex(0);
}

void loop() {
  unsigned long currentMillis = millis();
  
  if (WiFi.status() == WL_CONNECTED) {                     
    // Read voltage and current values
    int voltage_1 = analogRead(voltagePin);
    // int current = analogRead(currentPin);  
    // Read temperature from DS18B20 sensor
    float temperature = getTemperature();
    
    // Convert analog readings to actual values
    float batteryVoltage = (voltage_1 * 3.3 / 4095.0) * 5.0; // Assuming 3.3V reference
    // float batteryCurrent = current * (3.3 / 4095.0) * 0.066; // Assuming 66mV/A sensitivity for ACS712-30A
    float batteryCurrent= readCurrent();
    Serial.println(batteryCurrent);
    // Calculate discharge rate (Power = Voltage * Current)
    float dischargeRate = batteryVoltage * batteryCurrent;
    
    // Update average discharge rate
    totalDischargeRate += dischargeRate;
    readingsCount++;
    averageDischargeRate = totalDischargeRate / readingsCount;
    
    // Check for temperature warning and control cooler
    if (temperature > 35.0) {
      warningActive = true;
      digitalWrite(coolerPin1, LOW);
      digitalWrite(coolerPin2, LOW); // Turn on the cooler
      Serial.println("Warning: High Temperature!");
    } else {
      warningActive = false;
      digitalWrite(buzzerPin, LOW); // Turn off the buzzer if no warning
      digitalWrite(coolerPin1, HIGH);
      digitalWrite(coolerPin2, HIGH); // Turn off the cooler if no warning
    }

    // Update display and buzzer state if warning is active
    if (warningActive) {
      // Blink the buzzer
      if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;
        buzzerState = !buzzerState;
        digitalWrite(buzzerPin, buzzerState);
      }

      // Display warning on LCD
      lcd.clear();
      lcd.setCursor(4, 0);
      lcd.print("Warning!");
      lcd.setCursor(3, 1);
      lcd.print("Temp > 35C");

      // Print warning to Serial
      Serial.println("Warning: High Temperature!");
    } else {
      // Display normal values on LCD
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
////////////TEST///////////
  
 

//////////////////////////

    // Send data to ThingSpeak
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
      Serial.print("Temperature: ");
      Serial.println(temperature);
    } else {
      Serial.println("Error sending data to ThingSpeak");
      Serial.print("HTTP Code: ");
      Serial.println(httpCode);
    }
    http.end();

    delay(2000); // Read and send values every 2 seconds
  } else {
    Serial.println("WiFi disconnected");
  }
}
