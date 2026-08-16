/*
 * Arduino Kinetic Truck — motor bench (no radio)
 * Version: 1.0.0
 *
 * Drives the dual BTS7960 pair with a USB Serial stick so you can verify
 * 4WD, polarity, and current before flashing truck_rx.ino.
 *
 * Copyright (c) 2026 Brandon Stevens
 * SPDX-License-Identifier: MIT
 *
 * Serial 115200. Commands (then Enter):
 *   f     both pairs forward  40 %
 *   b     both pairs reverse  40 %
 *   l     left forward / right reverse  (pivot left)
 *   r     pivot right
 *   s     stop
 *   +     raise PWM 10 %
 *   -     lower PWM 10 %
 *   1..9  set PWM to 10 % .. 90 %
 *
 * Pins match truck_rx.ino. E-STOP on D10 still wins.
 */

#include <Arduino.h>

#define FIRMWARE_VERSION "1.0.0"

static const uint8_t PIN_L_RPWM = 5;
static const uint8_t PIN_L_LPWM = 6;
static const uint8_t PIN_L_EN = 4;
static const uint8_t PIN_R_RPWM = 3;
static const uint8_t PIN_R_LPWM = 9;
static const uint8_t PIN_R_EN = 2;
static const uint8_t PIN_ESTOP = 10;

static int pwm = 102; /* 40 % of 255 */
static int left = 0;
static int right = 0;

static void driveChannel(uint8_t rpwm, uint8_t lpwm, uint8_t en, int speed) {
  if (speed == 0) {
    analogWrite(rpwm, 0);
    analogWrite(lpwm, 0);
    digitalWrite(en, LOW);
    return;
  }
  digitalWrite(en, HIGH);
  if (speed > 0) {
    analogWrite(rpwm, speed);
    analogWrite(lpwm, 0);
  } else {
    analogWrite(rpwm, 0);
    analogWrite(lpwm, -speed);
  }
}

static void apply() {
  if (digitalRead(PIN_ESTOP) == HIGH) {
    driveChannel(PIN_L_RPWM, PIN_L_LPWM, PIN_L_EN, 0);
    driveChannel(PIN_R_RPWM, PIN_R_LPWM, PIN_R_EN, 0);
    Serial.println(F("E-STOP open — motors off"));
    return;
  }
  driveChannel(PIN_L_RPWM, PIN_L_LPWM, PIN_L_EN, left);
  driveChannel(PIN_R_RPWM, PIN_R_LPWM, PIN_R_EN, right);
}

void setup() {
  pinMode(PIN_L_RPWM, OUTPUT);
  pinMode(PIN_L_LPWM, OUTPUT);
  pinMode(PIN_L_EN, OUTPUT);
  pinMode(PIN_R_RPWM, OUTPUT);
  pinMode(PIN_R_LPWM, OUTPUT);
  pinMode(PIN_R_EN, OUTPUT);
  pinMode(PIN_ESTOP, INPUT_PULLUP);
  driveChannel(PIN_L_RPWM, PIN_L_LPWM, PIN_L_EN, 0);
  driveChannel(PIN_R_RPWM, PIN_R_LPWM, PIN_R_EN, 0);

  Serial.begin(115200);
  delay(200);
  Serial.println(F("Arduino Kinetic Truck  motor_bench  v" FIRMWARE_VERSION));
  Serial.println(F("f/b/l/r/s  +/-  1-9   E-STOP D10 NC to GND"));
}

void loop() {
  if (Serial.available()) {
    const char c = Serial.read();
    if (c == 'f') {
      left = pwm;
      right = pwm;
    } else if (c == 'b') {
      left = -pwm;
      right = -pwm;
    } else if (c == 'l') {
      left = -pwm;
      right = pwm;
    } else if (c == 'r') {
      left = pwm;
      right = -pwm;
    } else if (c == 's' || c == ' ') {
      left = 0;
      right = 0;
    } else if (c == '+') {
      pwm = min(255, pwm + 25);
    } else if (c == '-') {
      pwm = max(25, pwm - 25);
    } else if (c >= '1' && c <= '9') {
      pwm = (c - '0') * 25;
    }
    Serial.print(F("L="));
    Serial.print(left);
    Serial.print(F(" R="));
    Serial.print(right);
    Serial.print(F(" pwm="));
    Serial.println(pwm);
    apply();
  }
  if (digitalRead(PIN_ESTOP) == HIGH) {
    driveChannel(PIN_L_RPWM, PIN_L_LPWM, PIN_L_EN, 0);
    driveChannel(PIN_R_RPWM, PIN_R_LPWM, PIN_R_EN, 0);
  }
}
