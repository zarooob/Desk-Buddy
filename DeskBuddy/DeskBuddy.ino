#include <LiquidCrystal.h>

const int trigPin = 6;
const int echoPin = 5;
const int buzzerPin = 4;

const unsigned long heartTime = 5000;
const unsigned long grumpyTime = 15000;

unsigned long lastBlink = 0;
unsigned long closeSince = 0;
unsigned long farSince = 0;
int lastShape = 0;

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

byte eye[8] = {
  B01110,
  B11111,
  B11001,
  B11001,
  B11111,
  B11111,
  B01110,
  B00000
};

byte eyeClosed[8] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B11111,
  B00000,
  B00000,
  B00000
};

byte eyeSleepy[8] = {
  B00000,
  B00000,
  B00000,
  B11111,
  B11111,
  B01110,
  B00000,
  B00000
};

byte eyeSurprised[8] = {
  B01110,
  B10001,
  B10001,
  B10101,
  B10001,
  B10001,
  B01110,
  B00000
};

byte eyeHeart[8] = {
  B00000,
  B01010,
  B11111,
  B11111,
  B01110,
  B00100,
  B00000,
  B00000
};

byte eyeGrumpy[8] = {
  B11111,
  B00000,
  B01110,
  B11111,
  B11111,
  B01110,
  B00000,
  B00000
};

byte smileLeft[8] = {
  B00000,
  B00000,
  B10000,
  B01000,
  B00111,
  B00000,
  B00000,
  B00000
};

byte smileRight[8] = {
  B00000,
  B00000,
  B00001,
  B00010,
  B11100,
  B00000,
  B00000,
  B00000
};

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.createChar(0, eye);
  lcd.createChar(1, eyeClosed);
  lcd.createChar(2, eyeSleepy);
  lcd.createChar(3, eyeSurprised);
  lcd.createChar(4, eyeHeart);
  lcd.createChar(5, eyeGrumpy);
  lcd.createChar(6, smileLeft);
  lcd.createChar(7, smileRight);

  lcd.clear();
  drawEyes(0);
}

void loop() {
  long distance = readDistance();
  Serial.println(distance);
  unsigned long now = millis();

  int shape;
  if (distance < 20) {
    farSince = 0;
    if (closeSince == 0) {
      closeSince = now;
    }
    if (now - closeSince > heartTime) {
      shape = 4;
    } else {
      shape = 3;
    }
  } else if (distance < 100) {
    closeSince = 0;
    farSince = 0;
    shape = 0;
  } else {
    closeSince = 0;
    if (farSince == 0) {
      farSince = now;
    }
    if (now - farSince > grumpyTime) {
      shape = 5;
    } else {
      shape = 2;
    }
  }

  if ((shape == 0 || shape == 3) && now - lastBlink > 3000) {
    drawEyes(1);
    delay(150);
    lastBlink = millis();
  }

  if (shape == 3 && lastShape != 3) {
    tone(buzzerPin, 1200, 60);
    delay(70);
    tone(buzzerPin, 1800, 80);
  }
  lastShape = shape;

  drawEyes(shape);

  if (shape == 0 || shape == 4) {
    drawSmile();
  } else {
    clearSmile();
  }

  delay(100);
}

void drawEyes(int shape) {
  lcd.setCursor(5, 0);
  lcd.write(byte(shape));
  lcd.setCursor(10, 0);
  lcd.write(byte(shape));
}

void drawSmile() {
  lcd.setCursor(7, 1);
  lcd.write(byte(6));
  lcd.write(byte(7));
}

void clearSmile() {
  lcd.setCursor(7, 1);
  lcd.print("  ");
}

long readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  return duration / 58;
}
