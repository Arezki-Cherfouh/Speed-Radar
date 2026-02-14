#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const float SENSOR_GAP = 10.0;     // cm
const int TRIGGER_DIST = 20;       // Detection threshold
const float SPEED_LIMIT_KMH = 15.0;
const int BUZZER_PIN = 8;

const int TRIG1 = 2; const int ECHO1 = 3;
const int TRIG2 = 4; const int ECHO2 = 5;

float getDist(int trig, int echo) {
  digitalWrite(trig, LOW); delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 30000); // 30ms timeout
  if (duration == 0) return 400;
  return duration * 0.0343 / 2;
}

void setup() {
  pinMode(TRIG1, OUTPUT); pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT); pinMode(ECHO2, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  showReady();
}

void showReady() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(30, 25);
  display.println("READY...");
  display.display();
}

void loop() {
  float d1 = getDist(TRIG1, ECHO1);
  float d2 = getDist(TRIG2, ECHO2);
  unsigned long t1, t2;
  bool directionAToB = false;

  // Check which sensor is triggered first
  if (d1 < TRIGGER_DIST) {
    t1 = micros();
    while (getDist(TRIG2, ECHO2) > TRIGGER_DIST);
    t2 = micros();
    directionAToB = true;
  }
  else if (d2 < TRIGGER_DIST) {
    t2 = micros();
    while (getDist(TRIG1, ECHO1) > TRIGGER_DIST);
    t1 = micros();
    directionAToB = false;
  }
  else {
    return; // No object, keep looping
  }

  // Calculate Speed
  unsigned long deltaT = (t1 > t2) ? (t1 - t2) : (t2 - t1);
  float speedKMH = (SENSOR_GAP / (deltaT / 1000000.0)) * 0.036;

  // Display Result
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.print("DIR: ");
  display.println(directionAToB ? "L >> R" : "R >> L");
  display.setTextSize(2);
  display.print(speedKMH, 1);
  display.println(" km/h");

  if (speedKMH > SPEED_LIMIT_KMH) {
    tone(BUZZER_PIN, 1000, 200);
    display.setTextSize(1);
    display.println("! OVER SPEED !");
  }
  display.display();

  // CLEAR OUTPUT LOGIC: Wait until BOTH sensors are clear
  delay(1000); // Minimum view time
  while (getDist(TRIG1, ECHO1) < TRIGGER_DIST || getDist(TRIG2, ECHO2) < TRIGGER_DIST) {
    delay(50); // Wait for object to move away completely
  }

  showReady();
}
