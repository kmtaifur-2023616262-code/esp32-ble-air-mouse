// AIR MOUSE WITH touch pin
#include <BleMouse.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <BLEDevice.h>
#include <BLEServer.h>

BleMouse bleMouse("ESP32 Air Mouse", "Espressif", 100);
Adafruit_MPU6050 mpu;

const int pinLeftClick  = 4;
const int pinRightClick = 13;
const int pinScrollUp   = 15;
const int pinScrollDown = 14;

int valLeftClick  = 0;
int valRightClick = 0;
int valScrollUp   = 0;
int valScrollDown = 0;

int thresholdLeft;
int thresholdRight;
int thresholdScrollUp;
int thresholdScrollDown;

float sensitivity = 15.0;
unsigned long lastRetry = 0;

int getTouchThreshold(int pinNumber) {
  int baseline = 0;
 
  Serial.print("Calibrating Pin GPIO ");
  Serial.print(pinNumber);
  Serial.println("... DO NOT touch!");
 
  for(int i = 0; i < 10; i++) {
    baseline += touchRead(pinNumber);
    delay(50);
  }
  baseline = baseline / 10;
 
  int calculatedThreshold = baseline * 0.80;
 
  Serial.print("-> Baseline: ");
  Serial.print(baseline);
  Serial.print(" | Threshold Set To: ");
  Serial.println(calculatedThreshold);
  Serial.println("-------------------------------------");
 
  return calculatedThreshold;
}

void setup() {
  Serial.begin(115200);
  delay(1200);

  bleMouse.begin();
  Serial.println("BLE Mouse Started!");

  Serial.println("=== Starting Calibration ===");
  thresholdLeft       = getTouchThreshold(pinLeftClick);
  thresholdRight      = getTouchThreshold(pinRightClick);
  thresholdScrollUp   = getTouchThreshold(pinScrollUp);
  thresholdScrollDown = getTouchThreshold(pinScrollDown);
  Serial.println("Calibration Done! Touch System Ready.");

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1) delay(10);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("MPU Ready!");
}

void loop() {
  // ৪টি পিনের ক্যাপাসিট্যান্স ভ্যালু রিড করা (ব্লুটুথ কানেকশনের উপরে আনা হয়েছে টেস্ট করার জন্য)
  valLeftClick  = touchRead(pinLeftClick);
  valRightClick = touchRead(pinRightClick);
  valScrollUp   = touchRead(pinScrollUp);
  valScrollDown = touchRead(pinScrollDown);

  // সিরিয়াল মনিটরে লাইভ ভ্যালু দেখার জন্য (কোনো সমস্যা হলে এই ভ্যালু দেখে ধরা যাবে)
  // স্ক্রিন জ্যাম এড়াতে প্রতি ১ সেকেন্ড পর পর দেখতে পারেন, আপাতত কমেন্টেড রাখলাম।
  /*
  Serial.print("L: "); Serial.print(valLeftClick);
  Serial.print(" | R: "); Serial.print(valRightClick);
  Serial.print(" | U: "); Serial.print(valScrollUp);
  Serial.print(" | D: "); Serial.println(valScrollDown);
  */

  // ব্লুটুথ কানেকশন চেক
  if (!bleMouse.isConnected()) {
    if (millis() - lastRetry > 2000) {
      BLEDevice::startAdvertising();
      Serial.println("Re-Advertising BLE... Please Connect to PC/Phone!");
      lastRetry = millis();
    }
    delay(10);
    return; // ব্লুটুথ কানেক্ট না হলে মাউস মুভমেন্ট বা ক্লিক কাজ করবে না
  }

  // Sensor read
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float gyroX = g.gyro.x;
  float gyroZ = g.gyro.z;

  // ------------------- Cursor Movement -------------------
  int moveX = -(gyroZ * sensitivity);
  int moveY = -(gyroX * sensitivity);

  if (abs(moveX) < 2) moveX = 0;
  if (abs(moveY) < 2) moveY = 0;

  bleMouse.move(moveX, moveY);

  // ------------------- Touch Button Handling -------------------
  if (valLeftClick < thresholdLeft) {
    bleMouse.press(MOUSE_LEFT);
    Serial.println("Left Clicked");
  } else {
    bleMouse.release(MOUSE_LEFT);
  }

  if (valRightClick < thresholdRight) {
    bleMouse.press(MOUSE_RIGHT);
    Serial.println("Right Clicked");
  } else {
    bleMouse.release(MOUSE_RIGHT);
  }

  // ------------------- Touch Scrolling -------------------
  if (valScrollUp < thresholdScrollUp) {
    bleMouse.move(0, 0, 1);
    Serial.println("Scrolling Up");
  }

  if (valScrollDown < thresholdScrollDown) {
    bleMouse.move(0, 0, -1);
    Serial.println("Scrolling Down");
  }

  delay(10);
}
