// Reverse Vending Machine - sensor logic demo
#include <Servo.h>

const int TRIG = 9, ECHO = 10;
const int METAL = 2;    // switch: stands in for inductive sensor (can)
const int PET = 3;      // switch: stands in for camera result (plastic bottle)
const int GREEN = 5, RED = 6, FLAP = 11;
Servo flap;

void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(METAL, INPUT_PULLUP); pinMode(PET, INPUT_PULLUP);
  pinMode(GREEN, OUTPUT); pinMode(RED, OUTPUT);
  flap.attach(FLAP); flap.write(0);
  Serial.begin(9600);
}

long distanceCm() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000);
  return t == 0 ? 999 : t / 58;
}

void loop() {
  if (distanceCm() < 15) {                 // object near the hole
    delay(500);                            // let it settle
    bool isCan = digitalRead(METAL) == LOW;
    bool isBottle = digitalRead(PET) == LOW;
    if (isCan || isBottle) {
      Serial.println(isCan ? "Metal can: ACCEPTED" : "PET bottle: ACCEPTED");
      digitalWrite(GREEN, HIGH);
      flap.write(90); delay(2000); flap.write(0);
    } else {
      Serial.println("Non-recyclable: REJECTED");
      digitalWrite(RED, HIGH); delay(2000);
    }
    digitalWrite(GREEN, LOW); digitalWrite(RED, LOW);
    while (distanceCm() < 15) delay(100);  // wait until removed
  }
  delay(100);
}
