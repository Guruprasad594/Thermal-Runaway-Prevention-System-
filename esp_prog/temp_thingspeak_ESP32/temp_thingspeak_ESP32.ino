#include <WiFi.h>
#include <ThingSpeak.h>

const char* ssid = "ManvithFamily";         // Replace with your WiFi SSID
const char* password =  "Manvith@123";  // Replace with your WiFi password

unsigned long myChannelNumber = 2792677;    // Replace with your ThingSpeak Channel Number
const char* myWriteAPIKey = "YVJ6X1X1D4ENW48H";             // Replace with your ThingSpeak Write API Key

const int ledPin = 2;     // B-Coefficient of the thermistor

WiFiClient client;

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  Serial.begin(57600);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  ThingSpeak.begin(client);
}

void loop() {
  int adcValue = analogRead(thermistorPin);
  float voltage = adcValue * (3.3 / 4095.0);
  float resistance = (referenceResistance * (3.3 / voltage - 1));
  
  float steinhart;
  steinhart = resistance / nominalResistance;      // (R/Ro)
  steinhart = log(steinhart);                      // ln(R/Ro)
  steinhart /= bCoefficient;                       // 1/B * ln(R/Ro)
  steinhart += 1.0 / (nominalTemperature + 273.15);// + (1/To)
  steinhart = 1.0 / steinhart;                     // Invert
  steinhart -= 273.15;                             // Convert to Celsius


  Serial.print("Temperature: ");
  Serial.print(steinhart);
  Serial.println(" *C");

  ThingSpeak.setField(1, steinhart);
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

  if (x == 200) {
    Serial.println("Channel update successful.");
  } else {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }

  delay(20000); // Wait 20 seconds to update ThingSpeak again
}
