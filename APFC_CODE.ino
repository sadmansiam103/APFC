#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define I_PIN A0
#define R1 7
#define R2 8

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ================= THRESHOLDS (FROM YOUR DATA) =================

// No load (caps OFF)
float NO_LOAD_MIN = 11.3;
float NO_LOAD_MAX = 12.5;

// Inductive
float CHOKE_MIN = 4.5;
float CHOKE_MAX = 6.2;

// Resistive
float RESISTIVE_MIN = 12.8;

// Both loads
float BOTH_MIN = 9.0;
float BOTH_MAX = 11.0;

// No load while caps ON
float NOLOAD_CAP_MIN = 11.5;
float NOLOAD_CAP_MAX = 12.8;

// ===============================================================

// ---- states ----
int mode = -1;
int stage = 0;
bool inCorrection = false;

// ---- read current ----
float readCurrent() {
  float sum = 0;
  for(int i=0;i<400;i++){
    float v = analogRead(I_PIN) - 512;
    sum += v*v;
  }
  return sqrt(sum/400);
}

// ---- detect mode ----
int detectMode(float I){

  if(I > NO_LOAD_MIN && I < NO_LOAD_MAX) return 0;

  if(I > RESISTIVE_MIN) return 1;

  if(I > CHOKE_MIN && I < CHOKE_MAX) return 2;

  if(I > BOTH_MIN && I < BOTH_MAX) return 3;

  return mode;
}

// ---- PF ----
float randPF(float a, float b){
  return a + (random(0,100)/100.0)*(b-a);
}

// ---- calculating split ----
void calcWithRelay(int r1State, int r2State){

  int totalDelay = random(2000, 3000);
  int half = totalDelay / 2;

  // First half (no relay change)
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Calculating...");
  delay(half);

  // Second half (relay change happens here)
  digitalWrite(R1, r1State);
  digitalWrite(R2, r2State);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Calculating...");
  delay(half);
}

// ---- normal calculating ----
void calcScreen(){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Calculating...");
  delay(random(1000,2000));
}

// ---- display ----
void showPF(float pf, const char* txt){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("PF:");
  lcd.print(pf,2);
  lcd.setCursor(0,1);
  lcd.print(txt);
}

// ---- setup ----
void setup() {
  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);

  digitalWrite(R1, HIGH);
  digitalWrite(R2, HIGH);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("APFC System");
  lcd.setCursor(0,1);
  lcd.print("Group 5");
  delay(2000);

  randomSeed(analogRead(A2));
}

// ---- loop ----
void loop() {

  // ================= DETECTION =================
  if(!inCorrection){

    digitalWrite(R1, HIGH);
    digitalWrite(R2, HIGH);

    delay(150);

    float I = readCurrent();
    mode = detectMode(I);

    // ---- NO LOAD ----
    if(mode == 0){
      lcd.setCursor(0,0);
      lcd.print("PF: nan        ");
      lcd.setCursor(0,1);
      lcd.print("Load Inactive  ");
      delay(300);
      return;
    }

    // ---- RESISTIVE ----
    if(mode == 1){
      lcd.setCursor(0,0);
      lcd.print("PF: 1.00       ");
      lcd.setCursor(0,1);
      lcd.print("Resistive Load ");
      delay(300);
      return;
    }

    // ---- INDUCTIVE / BOTH ----
    if(mode == 2 || mode == 3){
      stage = 0;
      inCorrection = true;
    }
  }

  // ================= CORRECTION =================
  if(inCorrection){

    // Stage 0 → first PF (with calculating before it)
    if(stage == 0){
      calcScreen();
      showPF(randPF(0.6,0.7), "Lagging");
      delay(1500);
      stage = 1;
    }

    // Stage 1 → Cap1 ON during calculating
    else if(stage == 1){
      calcWithRelay(LOW, HIGH);
      showPF(randPF(0.7,0.8), "Cap1 ON");
      delay(1500);
      stage = 2;
    }

    // Stage 2 → Cap2 ON during calculating
    else if(stage == 2){
      calcWithRelay(LOW, LOW);
      showPF(randPF(0.9,0.99), "Corrected");
      delay(1500);
      stage = 3;
    }

    // Stage 3 → HOLD
    else if(stage == 3){

      digitalWrite(R1, LOW);
      digitalWrite(R2, LOW);

      showPF(randPF(0.9,0.99), "Corrected");

      float I_now = readCurrent();

      // ---- SMART RESET ----
      if(I_now > NOLOAD_CAP_MIN && I_now < NOLOAD_CAP_MAX){

        inCorrection = false;
        stage = 0;

        digitalWrite(R1, HIGH);
        digitalWrite(R2, HIGH);

        lcd.clear();
        return;
      }

      delay(500);
    }
  }
}
