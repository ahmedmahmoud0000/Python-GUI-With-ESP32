#define LED1 18
#define LED2 19
#define BUZZER 23
#define POT_PIN 34

// 7-Segment Pins
#define segA 13
#define segB 12
#define segC 14
#define segD 27
#define segE 26
#define segF 25
#define segG 33

float x1, x2, y;

// -----------------------------
// قراءة Pot بمتوسط لتقليل الـ noise
// -----------------------------
int readPotAverage() {
  long sum = 0;

  for (int i = 0; i < 5; i++) {
    sum += analogRead(POT_PIN);
    delay(2);
  }

  return sum / 5;
}

// -----------------------------
// عرض رقم على 7-Segment
// -----------------------------
void displayDigit(int num) {

  // Common Cathode

  switch (num) {

    case 0:
      digitalWrite(segA, HIGH);
      digitalWrite(segB, HIGH);
      digitalWrite(segC, HIGH);
      digitalWrite(segD, HIGH);
      digitalWrite(segE, HIGH);
      digitalWrite(segF, HIGH);
      digitalWrite(segG, LOW);
      break;

    case 1:
      digitalWrite(segA, LOW);
      digitalWrite(segB, HIGH);
      digitalWrite(segC, HIGH);
      digitalWrite(segD, LOW);
      digitalWrite(segE, LOW);
      digitalWrite(segF, LOW);
      digitalWrite(segG, LOW);
      break;
  }
}

// -----------------------------
// Setup
// -----------------------------
void setup() {
  Serial.begin(115200);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  pinMode(segA, OUTPUT);
  pinMode(segB, OUTPUT);
  pinMode(segC, OUTPUT);
  pinMode(segD, OUTPUT);
  pinMode(segE, OUTPUT);
  pinMode(segF, OUTPUT);
  pinMode(segG, OUTPUT);

  Serial.println("Ready");
}

// -----------------------------
// Loop
// -----------------------------
void loop() {

  // =========================
  // Pot (اختياري + ثابت)
  // =========================
  static int stablePot = -1;

  int potRaw = readPotAverage();

  // تجاهل لو مفيش Pot
  if (potRaw > 50 && potRaw < 4045) {

    // لازم فرق واضح علشان يبعت
    if (stablePot == -1 || abs(potRaw - stablePot) > 80) {

      stablePot = potRaw;

      float potValue = map(potRaw, 0, 4095, 0, 100);

      Serial.print("POT:");
      Serial.println(potValue);
    }
  }

  // =========================
  // استقبال GUI
  // =========================
  if (Serial.available()) {

    String data = Serial.readStringUntil('\n');

    int commaIndex = data.indexOf(',');

    if (commaIndex > 0) {

      x1 = data.substring(0, commaIndex).toFloat();
      x2 = data.substring(commaIndex + 1).toFloat();

      y = (2 * x1) + (3 * x2) - 5;

      int result;

      // =====================
      // Class 1
      // =====================
      if (y > 0) {

        digitalWrite(LED1, HIGH);
        digitalWrite(LED2, LOW);

        displayDigit(1);

        digitalWrite(BUZZER, HIGH);
        delay(500);
        digitalWrite(BUZZER, LOW);

        result = 1;
      }

      // =====================
      // Class 0
      // =====================
      else {

        digitalWrite(LED1, LOW);
        digitalWrite(LED2, HIGH);

        displayDigit(0);

        digitalWrite(BUZZER, HIGH);
        delay(200);
        digitalWrite(BUZZER, LOW);

        result = 0;
      }

      // =====================
      // Feedback to GUI
      // =====================
      Serial.print("RES:");
      Serial.print(y);
      Serial.print(",");
      Serial.println(result);
    }
  }
}