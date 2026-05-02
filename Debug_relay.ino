#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define I_PIN A0
#define V_PIN A1

#define R1 7
#define R2 8

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---- OFFSETS (adjust if needed) ----
float currentOffset = 512;
float voltageOffset = 512;

// ---- Read Current ----
float readCurrent() {
  float sum = 0;

  for(int i = 0; i < 300; i++) {
    float v = analogRead(I_PIN) - currentOffset;
    sum += v * v;
  }

  return sqrt(sum / 300);
}

// ---- Read Voltage ----
float readVoltage() {
  float sum = 0;

  for(int i = 0; i < 300; i++) {
    float v = analogRead(V_PIN) - voltageOffset;
    sum += v * v;
  }

  return sqrt(sum / 300);
}

void setup() {
  Serial.begin(9600);

  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);

  // 🔥 FORCE BOTH RELAYS ON
  digitalWrite(R1, LOW);
  digitalWrite(R2, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Relay Test Mode");
  delay(2000);
}

void loop() {

  float current = readCurrent();
  float voltage = readVoltage();

  // ---- Serial Monitor ----
  Serial.print("Current: ");
  Serial.print(current);
  Serial.print("   Voltage: ");
  Serial.println(voltage);

  // ---- LCD Display ----
  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("I:");
  lcd.print(current,2);

  lcd.setCursor(0,1);
  lcd.print("V:");
  lcd.print(voltage,2);

  delay(1000);
}
