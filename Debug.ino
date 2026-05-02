#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define I_PIN A0
#define V_PIN A1

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---- OFFSET (adjust later if needed) ----
float currentOffset = 512;
float voltageOffset = 512;

// ---- Read RMS current ----
float readCurrent() {
  float sum = 0;

  for(int i = 0; i < 300; i++) {
    int val = analogRead(I_PIN);
    float v = val - currentOffset;
    sum += v * v;
  }

  return sqrt(sum / 300);
}

// ---- Read RMS voltage (optional) ----
float readVoltage() {
  float sum = 0;

  for(int i = 0; i < 300; i++) {
    int val = analogRead(V_PIN);
    float v = val - voltageOffset;
    sum += v * v;
  }

  return sqrt(sum / 300);
}

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Sensor Debug");
  delay(2000);
}

void loop() {

  float current = readCurrent();
  float voltage = readVoltage();

  // ---- Serial Output ----
  Serial.print("Current: ");
  Serial.print(current);
  Serial.print("   Voltage: ");
  Serial.println(voltage);

  // ---- LCD Output ----
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("I:");
  lcd.print(current, 2);

  lcd.setCursor(0,1);
  lcd.print("V:");
  lcd.print(voltage, 2);

  delay(1000);
}
