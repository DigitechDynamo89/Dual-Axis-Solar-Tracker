#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

// =======================
// SERVO
// D10 = Left Right
// D9  = Tilt
// =======================

Servo servohori;
Servo servoverti;

int servoh = 90;
int servov = 90;

int servohLimitHigh = 160;
int servohLimitLow  = 20;

int servovLimitHigh = 160;
int servovLimitLow  = 20;

// =======================
// LDR PINS
// =======================

int ldrtopl = A2;   // Top Left
int ldrtopr = A1;   // Top Right
int ldrbotl = A3;   // Bottom Left
int ldrbotr = A0;   // Bottom Right

// =======================
// BUZZER
// =======================

int buzzer = 8;

// =======================
void setup() {

  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(4,0);
  lcd.print("WELCOME");
  lcd.setCursor(1,1);
  lcd.print("SOLAR TRACKER");
  delay(2500);

  lcd.clear();
  lcd.setCursor(2,0);
  lcd.print("CALIBRATE");
  lcd.setCursor(4,1);
  lcd.print("WAIT...");
  delay(2500);

  servohori.attach(10);   // Left Right
  servoverti.attach(9);   // Tilt

  servohori.write(90);
  servoverti.write(90);

  delay(1000);
}

// =======================
void loop() {

  servoh = servohori.read();
  servov = servoverti.read();

  // Read LDR
  int topl = analogRead(ldrtopl);
  int topr = analogRead(ldrtopr);
  int botl = analogRead(ldrbotl);
  int botr = analogRead(ldrbotr);

  // =======================
  // LOW LIGHT MODE
  // =======================

  int totalLight = topl + topr + botl + botr;

  if (totalLight < 250) {

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("LOW LIGHT");
    lcd.setCursor(0,1);
    lcd.print("TRACK HOLD");

    delay(400);
    return;
  }

  // Average
  int avgtop   = (topl + topr) / 2;
  int avgbot   = (botl + botr) / 2;
  int avgleft  = (topl + botl) / 2;
  int avgright = (topr + botr) / 2;

  bool moved = false;

  // =======================
  // VERTICAL (D9 Tilt)
  // =======================

  if (avgtop < avgbot) {

    servov++;
    if (servov > servovLimitHigh) servov = servovLimitHigh;

    servoverti.write(servov);
    moved = true;
  }

  else if (avgbot < avgtop) {

    servov--;
    if (servov < servovLimitLow) servov = servovLimitLow;

    servoverti.write(servov);
    moved = true;
  }

  // =======================
  // HORIZONTAL (D10 Left Right)
  // =======================

  if (avgleft > avgright) {

    servoh++;
    if (servoh > servohLimitHigh) servoh = servohLimitHigh;

    servohori.write(servoh);
    moved = true;
  }

  else if (avgright > avgleft) {

    servoh--;
    if (servoh < servohLimitLow) servoh = servohLimitLow;

    servohori.write(servoh);
    moved = true;
  }

  // =======================
  // BUZZER
  // =======================

  if (moved) {
    digitalWrite(buzzer, HIGH);
    delay(40);
    digitalWrite(buzzer, LOW);
  }

  // =======================
  // LCD DISPLAY
  // =======================

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("X:");
  lcd.print(servoh);

  lcd.setCursor(8,0);
  lcd.print("Y:");
  lcd.print(servov);

  lcd.setCursor(0,1);
  lcd.print("Angle:");
  lcd.print((servoh + servov) / 2);

  delay(150);
}
