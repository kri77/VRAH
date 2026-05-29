#include <Servo.h>
// VRAH - Villa Rolands Automatiske Historieforteller
// Copyright (c) 2025 Kjetil Ringstad
// MIT License — see LICENSE file
Servo myServo;

#define PIN_RED     2
#define PIN_YELLOW  4
#define PIN_BLUE    5
#define PIN_GREEN   6
#define PIN_BUZ_ACT 7
#define PIN_BUZ_PAS 8
#define PIN_SERVO   9
#define PIN_WHITE   10

void setup() {
  Serial.begin(9600);
  pinMode(PIN_RED,     OUTPUT);
  pinMode(PIN_YELLOW,  OUTPUT);
  pinMode(PIN_BLUE,    OUTPUT);
  pinMode(PIN_GREEN,   OUTPUT);
  pinMode(PIN_WHITE,   OUTPUT);
  pinMode(PIN_BUZ_ACT, OUTPUT);
  pinMode(PIN_BUZ_PAS, OUTPUT);
  myServo.attach(PIN_SERVO);
  myServo.write(90);
  selfTest();
  Serial.println(F("Ready"));
}

void allOff() {
  digitalWrite(PIN_RED,     LOW);
  digitalWrite(PIN_YELLOW,  LOW);
  analogWrite(PIN_BLUE,     0);
  analogWrite(PIN_GREEN,    0);
  digitalWrite(PIN_WHITE,   LOW);
  digitalWrite(PIN_BUZ_ACT, LOW);
  noTone(PIN_BUZ_PAS);
}

void servoSlow(int target) {
  int pos = myServo.read();
  int step = (target > pos) ? 1 : -1;
  while (pos != target) {
    pos += step;
    myServo.write(pos);
    delay(15);
  }
}

// =====================
// SCENES
// =====================
void sceneThunder() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(PIN_WHITE, HIGH); delay(80);
    digitalWrite(PIN_WHITE, LOW);  delay(60);
  }
  for (int i = 0; i < 6; i++) {
    tone(PIN_BUZ_PAS, random(40, 90));
    delay(random(80, 180));
  }
  noTone(PIN_BUZ_PAS);
  myServo.write(70); delay(150); myServo.write(90);
}

void sceneFire() {
  unsigned long start = millis();

  while (millis() - start < 5000) {

    // Base flicker — red always on, yellow random
    digitalWrite(PIN_RED, HIGH);
    digitalWrite(PIN_YELLOW, random(0, 3) > 0 ? HIGH : LOW);

    // Occasional white spark
    if (random(0, 18) == 0) {
      digitalWrite(PIN_WHITE, HIGH);
      delay(random(15, 45));
      digitalWrite(PIN_WHITE, LOW);
    }

    // Crackle — short random tone burst
    if (random(0, 5) == 0) {
      tone(PIN_BUZ_PAS, random(80, 380), random(15, 50));
    }

    // Deep pop — occasional active buzzer thump
    if (random(0, 22) == 0) {
      digitalWrite(PIN_BUZ_ACT, HIGH);
      delay(18);
      digitalWrite(PIN_BUZ_ACT, LOW);
    }

    // Variable flicker speed — makes it feel alive
    delay(random(25, 90));
  }

  // Dying embers — fire slowly fades out
  for (int i = 0; i < 8; i++) {
    digitalWrite(PIN_RED, HIGH);
    delay(random(80, 250));
    digitalWrite(PIN_RED, LOW);
    delay(random(40, 120));
  }

  allOff();
}

void sceneSpooky() {
  for (int i = 0; i <= 180; i += 2) {  // was 70, now 180
    analogWrite(PIN_GREEN, i); delay(20);
  }
  for (int f = 150; f <= 300; f += 2) { tone(PIN_BUZ_PAS, f); delay(8); }
  for (int f = 300; f >= 150; f -= 2) { tone(PIN_BUZ_PAS, f); delay(8); }
  noTone(PIN_BUZ_PAS);
}

void sceneJump() {
  digitalWrite(PIN_RED,     HIGH);
  digitalWrite(PIN_WHITE,   HIGH);
  digitalWrite(PIN_YELLOW,  HIGH);
  digitalWrite(PIN_BUZ_ACT, HIGH);
  myServo.write(180);
  delay(600);
  allOff();
  myServo.write(90);
}

void sceneCreak() {
  servoSlow(0);
  for (int f = 300; f >= 80; f -= 3) { tone(PIN_BUZ_PAS, f); delay(18); }
  noTone(PIN_BUZ_PAS);
}

void sceneHeart() {
  for (int i = 0; i < 4; i++) {
    tone(PIN_BUZ_PAS, 60, 80);
    digitalWrite(PIN_RED, HIGH); delay(80);
    digitalWrite(PIN_RED, LOW);  delay(90);
    tone(PIN_BUZ_PAS, 60, 80);
    digitalWrite(PIN_RED, HIGH); delay(80);
    digitalWrite(PIN_RED, LOW);  delay(550);
  }
}

void sceneNight() {
  allOff();
  for (int i = 0; i <= 160; i++) {     // was 55, now 160
    analogWrite(PIN_BLUE, i); delay(25);
  }
}

void sceneWind() {
  for (int f = 150; f <= 700; f += 6) { tone(PIN_BUZ_PAS, f); delay(4); }
  for (int f = 700; f >= 150; f -= 6) { tone(PIN_BUZ_PAS, f); delay(4); }
  noTone(PIN_BUZ_PAS);
}

void sceneCalm() {
  allOff();
  servoSlow(90);                           // center the servo gently
  for (int f = 280; f >= 180; f -= 2) {   // soft descending tone
    tone(PIN_BUZ_PAS, f);
    delay(8);
  }
  noTone(PIN_BUZ_PAS);
  for (int i = 0; i <= 120; i += 2) {     // slow blue fade in
    analogWrite(PIN_BLUE, i);
    delay(25);
  }
  digitalWrite(PIN_YELLOW, HIGH);          // warm yellow accent
}

void sceneChase() {
  for (int i = 0; i < 12; i++) {          // 12 flashes = ~2.5 seconds
    digitalWrite(PIN_RED,     HIGH);
    digitalWrite(PIN_WHITE,   LOW);
    digitalWrite(PIN_BUZ_ACT, HIGH);
    myServo.write(60);
    delay(100);
    digitalWrite(PIN_RED,     LOW);
    digitalWrite(PIN_WHITE,   HIGH);
    digitalWrite(PIN_BUZ_ACT, LOW);
    myServo.write(120);
    delay(100);
  }
  allOff();
  myServo.write(90);
}

// =====================
// SELF TEST
// =====================
void selfTest() {
  Serial.println(F("=== SELF TEST START ==="));
  
  // LED Testing
  Serial.println(F("Testing LEDs..."));
  
  // RED LED
  digitalWrite(PIN_RED, HIGH);
  delay(500);
  digitalWrite(PIN_RED, LOW);
  delay(100);
  
  // YELLOW LED
  digitalWrite(PIN_YELLOW, HIGH);
  delay(500);
  digitalWrite(PIN_YELLOW, LOW);
  delay(100);
  
   // WHITE LED
  digitalWrite(PIN_WHITE, HIGH);
  delay(500);
  digitalWrite(PIN_WHITE, LOW);
  delay(100);

  // BLUE LED (PWM)
  analogWrite(PIN_BLUE, 255);
  delay(500);
  analogWrite(PIN_BLUE, 0);
  delay(100);
  
  // GREEN LED (PWM)
  analogWrite(PIN_GREEN, 255);
  delay(500);
  analogWrite(PIN_GREEN, 0);
  delay(100);
   
  
  // Passive Buzzer Testing
  Serial.println(F("Testing passive buzzer..."));
  tone(PIN_BUZ_PAS, 440, 500);  // A4 note, 500ms
  delay(600);
  
  // Active Buzzer Testing
  Serial.println(F("Testing active buzzer..."));
  for (int i = 0; i < 2; i++) {
    digitalWrite(PIN_BUZ_ACT, HIGH);
    delay(100);
    digitalWrite(PIN_BUZ_ACT, LOW);
    delay(100);
  }
  
  // Servo Testing
  Serial.println(F("Testing servo..."));
  servoSlow(0);
  delay(300);
  servoSlow(180);
  delay(300);
  servoSlow(90);
  
  Serial.println(F("=== SELF TEST COMPLETE ==="));
  allOff();
}

// =====================
// COMMAND PARSER
// =====================
void processCommand(String cmd) {
  cmd.trim();

  // SC:scene
  if (cmd.startsWith(F("SC:"))) {
    String s = cmd.substring(3);
    if      (s == F("THUNDER")) sceneThunder();
    else if (s == F("FIRE"))    sceneFire();
    else if (s == F("SPOOKY"))  sceneSpooky();
    else if (s == F("JUMP"))    sceneJump();
    else if (s == F("CREAK"))   sceneCreak();
    else if (s == F("HEART"))   sceneHeart();
    else if (s == F("NIGHT"))   sceneNight();
    else if (s == F("WIND"))    sceneWind();
    else if (s == F("CALM"))    sceneCalm();   
    else if (s == F("CHASE"))   sceneChase();
    else if (s == F("OFF"))     allOff();
  }

  // SV:angle or SV:angle:S
  else if (cmd.startsWith(F("SV:"))) {
    bool slow = cmd.endsWith(F(":S"));
    int angle = cmd.substring(3).toInt();
    slow ? servoSlow(angle) : myServo.write(angle);
  }

  // TN:freq:duration
  else if (cmd.startsWith(F("TN:"))) {
    int c = cmd.indexOf(':', 3);
    int freq = cmd.substring(3, c).toInt();
    int dur  = cmd.substring(c + 1).toInt();
    tone(PIN_BUZ_PAS, freq, dur);
  }

  // BZ:0 or BZ:1
  else if (cmd.startsWith(F("BZ:"))) {
    digitalWrite(PIN_BUZ_ACT, cmd.charAt(3) == '1' ? HIGH : LOW);
  }

// L:COLOR:VALUE
else if (cmd.startsWith(F("L:"))) {
  int c = cmd.indexOf(':', 2);
  String color = cmd.substring(2, c);
  int val = cmd.substring(c + 1).toInt();

  // treat 1 as full ON for PWM pins
  int pwmVal = (val == 1) ? 255 : val;

  if (color == F("ALL") && val == 0) { allOff(); }
  else if (color == F("R")) digitalWrite(PIN_RED,    val ? HIGH : LOW);
  else if (color == F("Y")) digitalWrite(PIN_YELLOW, val ? HIGH : LOW);
  else if (color == F("W")) digitalWrite(PIN_WHITE,  val ? HIGH : LOW);
  else if (color == F("B")) analogWrite(PIN_BLUE,    pwmVal);
  else if (color == F("G")) analogWrite(PIN_GREEN,   pwmVal);
}

  Serial.println(F("OK"));
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    processCommand(cmd);
  }
}