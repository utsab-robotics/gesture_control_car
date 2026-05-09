#include <SoftwareSerial.h>

SoftwareSerial BT(12, 13);

int in1 = 3;
int in2 = 4;
int in3 = 7;
int in4 = 8;
int enA = 5;
int enB = 6;

// ⚙️ Tune these values (+/-) until both motors spin at equal speed
int trimY = 10;  // trim for forward/backward
int trimX = 10;  // trim for left/right

// ⚙️ How much slower the inner wheel turns while rotating (0.0 - 1.0)
// 0.0 = inner wheel stops completely (sharp turn)
// 1.0 = both wheels same speed (no turn effect)
float turnRatio = 0.5;

String data = "";
float x = 0;
float y = 0;

void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  BT.setTimeout(10);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
}

void setMotors(int speedA, int speedB, bool in1Val, bool in2Val, bool in3Val, bool in4Val) {
  analogWrite(enA, constrain(speedA, 0, 255));
  analogWrite(enB, constrain(speedB, 0, 255));
  digitalWrite(in1, in1Val);
  digitalWrite(in2, in2Val);
  digitalWrite(in3, in3Val);
  digitalWrite(in4, in4Val);
}

void stopMotors() {
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void loop() {
  if (BT.available()) {
    data = BT.readStringUntil('\n');
    int slashIndex = data.indexOf('/');

    if (slashIndex > 0) {
      x = data.substring(0, slashIndex).toFloat();
      y = data.substring(slashIndex + 1).toFloat();

      Serial.print("X = ");
      Serial.print(x);
      Serial.print("   Y = ");
      Serial.println(y);

      int speedX = constrain(map(abs(x * 10), 0, 100, 0, 255), 0, 255);
      int speedY = constrain(map(abs(y * 10), 0, 100, 0, 255), 0, 255);

      // Inner wheel speed (slower wheel during a turn)
      int innerSpeed = (int)(speedX * turnRatio);

      if (y > 2) {
        // ── FORWARD ──────────────────────────────
        Serial.print("FORWARD  speed: ");
        Serial.println(speedY);
        setMotors(speedY, speedY + trimY, LOW, HIGH, HIGH, LOW);
      }
      else if (y < -2) {
        // ── BACKWARD ─────────────────────────────
        Serial.print("BACKWARD  speed: ");
        Serial.println(speedY);
        setMotors(speedY, speedY + trimY, HIGH, LOW, LOW, HIGH);
      }
      else if (x < -2) {
        // ── LEFT ─────────────────────────────────
        // Motor A (left wheel)  → slow  (inner)
        // Motor B (right wheel) → fast  (outer)
        Serial.print("LEFT  outerSpeed: ");
        Serial.print(speedX);
        Serial.print("  innerSpeed: ");
        Serial.println(innerSpeed);
        setMotors(innerSpeed, speedX + trimX, LOW, HIGH, LOW, HIGH);
      }
      else if (x > 2) {
        // ── RIGHT ────────────────────────────────
        // Motor A (left wheel)  → fast  (outer)
        // Motor B (right wheel) → slow  (inner)
        Serial.print("RIGHT  outerSpeed: ");
        Serial.print(speedX);
        Serial.print("  innerSpeed: ");
        Serial.println(innerSpeed);
        setMotors(speedX, innerSpeed + trimX, HIGH, LOW, HIGH, LOW);
      }
      else {
        // ── STOP ─────────────────────────────────
        Serial.println("STOP");
        stopMotors();
      }

      Serial.println("----------------");
    }
  }
}