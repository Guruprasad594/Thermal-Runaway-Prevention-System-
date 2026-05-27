const int sensorPin = 35; // GPIO35 connected directly to ACS712 OUT
float sensorOffset = 0;
const float sensitivity = 0.066; // ACS712-30A has 66mV/A
const float vRef = 5.0;          // For 5V ADC range (not standard on ESP32)
const int adcMax = 4095;         // 12-bit resolution

float readCurrent() {
  float totalVoltage = 0;
  for (int i = 0; i < 100; i++) {
    int adcValue = analogRead(sensorPin);
    float voltage = (adcValue * vRef) / adcMax;  // 5V reference
    totalVoltage += voltage;
    delay(1);
  }
  float avgVoltage = totalVoltage / 100;
  float current = (avgVoltage - sensorOffset) / sensitivity;
  return (current > 0) ? current : 0;
}

void setup() {
  Serial.begin(74880);

  // Calibrate sensorOffset at 0A current
  float totalVoltage = 0;
  for (int i = 0; i < 100; i++) {
    int adcValue = analogRead(sensorPin);
    float voltage = (adcValue * vRef) / adcMax;
    totalVoltage += voltage;
    delay(10);
  }
  sensorOffset = totalVoltage / 100.0;

  Serial.print("Calibrated sensor offset voltage: ");
  Serial.println(sensorOffset);
}

void loop() {
  float current = readCurrent();
  Serial.print("Current: ");
  Serial.print(current, 1); // 3 decimal places
  Serial.println(" A");
  delay(5);
}
