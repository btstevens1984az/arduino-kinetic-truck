/*
 * Arduino Kinetic Truck — glove transmitter
 * Version: 1.0.0
 *
 * Hand-tilt controller: MPU-6050 accelerometer → nRF24L01+ packet radio.
 * Wear the glove, tilt to drive a 4WD monster truck (see truck_rx.ino).
 *
 * Copyright (c) 2026 Brandon Stevens
 * SPDX-License-Identifier: MIT
 *
 * Educational DIY robot. Not a toy for unsupervised children. Not a
 * certified vehicle. Lost radio → the truck MUST stop (handled in truck_rx).
 *
 * ---------------------------------------------------------------------------
 * Pinout (Arduino Nano / Nano Every, 5 V logic)
 * ---------------------------------------------------------------------------
 *   A4  SDA  MPU-6050
 *   A5  SCL  MPU-6050
 *   D9  CE   nRF24L01+
 *   D10 CSN  nRF24L01+
 *   D11 MOSI nRF24L01+  (hardware SPI)
 *   D12 MISO nRF24L01+
 *   D13 SCK  nRF24L01+
 *   D2  CAL  momentary button to GND (hold level, press to zero)
 *   D3  LED  status (220 Ω to GND)
 *   3V3 nRF24 VCC   NEVER 5 V
 *   5V  MPU-6050 VCC (most GY-521 boards are 5 V tolerant)
 *   GND common
 *
 * Library: TMRh20 RF24 (Sketch → Include Library → Manage Libraries → "RF24")
 * MPU-6050 is talked to with Wire.h only — no extra IMU library.
 *
 * Board: Arduino Nano (ATmega328P) · Processor: ATmega328P (Old Bootloader)
 *        if your clone uses the 2018 bootloader; otherwise "ATmega328P".
 * Serial Monitor: 115200.
 */

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <RF24.h>

#define FIRMWARE_VERSION "1.0.0"

/* Radio */
static const uint8_t PIN_CE = 9;
static const uint8_t PIN_CSN = 10;
static const uint8_t PIN_CAL = 2;
static const uint8_t PIN_LED = 3;

RF24 radio(PIN_CE, PIN_CSN);
static const uint8_t RADIO_ADDR[6] = "KTRK1";

/* MPU-6050 */
static const uint8_t MPU_ADDR = 0x68;
static const uint8_t MPU_PWR_MGMT_1 = 0x6B;
static const uint8_t MPU_ACCEL_XOUT_H = 0x3B;
static const uint8_t MPU_WHO_AM_I = 0x75;

/* Gesture map — degrees of tilt to full stick. */
static const float PITCH_FULL_DEG = 35.0f;
static const float ROLL_FULL_DEG = 35.0f;
static const float DEADBAND_DEG = 8.0f;
static const uint8_t PACKET_HZ = 50;

#define MAGIC 0x4B
#define PKT_VERSION 1
#define FLAG_ENABLE 0x01
#define FLAG_CALIBRATED 0x02

struct GesturePacket {
  uint8_t magic;
  uint8_t version;
  int16_t throttle; /* -255..255  pitch (palm down = forward) */
  int16_t steer;    /* -255..255  roll  (tilt right = right) */
  uint8_t flags;
  uint8_t seq;
  uint8_t crc;
};

static float pitchOffset = 0.0f;
static float rollOffset = 0.0f;
static bool calibrated = false;
static uint8_t seq = 0;
static uint32_t lastSendMs = 0;
static uint32_t lastLedMs = 0;
static bool ledOn = false;

static uint8_t xorCrc(const GesturePacket &p) {
  const uint8_t *b = reinterpret_cast<const uint8_t *>(&p);
  uint8_t c = 0;
  for (uint8_t i = 0; i < sizeof(GesturePacket) - 1; i++) {
    c ^= b[i];
  }
  return c;
}

static int16_t read16(uint8_t hi, uint8_t lo) {
  return (int16_t)((hi << 8) | lo);
}

static bool mpuBegin() {
  Wire.begin();
  Wire.setClock(400000);

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(MPU_WHO_AM_I);
  if (Wire.endTransmission(false) != 0) {
    return false;
  }
  if (Wire.requestFrom(MPU_ADDR, (uint8_t)1) != 1) {
    return false;
  }
  const uint8_t who = Wire.read();
  if (who != 0x68 && who != 0x72) {
    /* 0x68 = MPU-6050, 0x72 = some MPU-6050 clones / MPU-9250 in 6050 mode */
    Serial.print(F("MPU WHO_AM_I unexpected: 0x"));
    Serial.println(who, HEX);
  }

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(MPU_PWR_MGMT_1);
  Wire.write(0x00); /* wake, internal 8 MHz, no sleep */
  return Wire.endTransmission() == 0;
}

static bool mpuReadAccel(float &ax, float &ay, float &az) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(MPU_ACCEL_XOUT_H);
  if (Wire.endTransmission(false) != 0) {
    return false;
  }
  if (Wire.requestFrom(MPU_ADDR, (uint8_t)6) != 6) {
    return false;
  }
  const int16_t rx = read16(Wire.read(), Wire.read());
  const int16_t ry = read16(Wire.read(), Wire.read());
  const int16_t rz = read16(Wire.read(), Wire.read());
  /* ±2 g default → 16384 LSB/g */
  ax = rx / 16384.0f;
  ay = ry / 16384.0f;
  az = rz / 16384.0f;
  return true;
}

static void accelToTilt(float ax, float ay, float az, float &pitchDeg, float &rollDeg) {
  pitchDeg = atan2f(-ax, sqrtf(ay * ay + az * az)) * 57.2957795f;
  rollDeg = atan2f(ay, az) * 57.2957795f;
}

static int16_t mapStick(float deg, float fullDeg) {
  if (deg > -DEADBAND_DEG && deg < DEADBAND_DEG) {
    return 0;
  }
  const float sign = deg < 0 ? -1.0f : 1.0f;
  float mag = fabsf(deg) - DEADBAND_DEG;
  const float span = fullDeg - DEADBAND_DEG;
  if (mag > span) {
    mag = span;
  }
  return (int16_t)constrain((int)(sign * (mag / span) * 255.0f), -255, 255);
}

static bool radioBegin() {
  if (!radio.begin()) {
    return false;
  }
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(76);
  radio.setRetries(3, 15);
  radio.setAutoAck(true);
  radio.setCRCLength(RF24_CRC_16);
  radio.setPayloadSize(sizeof(GesturePacket));
  radio.openWritingPipe(RADIO_ADDR);
  radio.stopListening();
  return true;
}

static void blinkLed(uint16_t periodMs) {
  const uint32_t now = millis();
  if (now - lastLedMs >= periodMs) {
    lastLedMs = now;
    ledOn = !ledOn;
    digitalWrite(PIN_LED, ledOn ? HIGH : LOW);
  }
}

void setup() {
  pinMode(PIN_CAL, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, HIGH);

  Serial.begin(115200);
  delay(200);
  Serial.println(F("Arduino Kinetic Truck  glove_tx  v" FIRMWARE_VERSION));

  if (!mpuBegin()) {
    Serial.println(F("FATAL: MPU-6050 not found on 0x68. Check A4/A5 and 5V."));
    while (true) {
      digitalWrite(PIN_LED, HIGH);
      delay(120);
      digitalWrite(PIN_LED, LOW);
      delay(120);
    }
  }

  if (!radioBegin()) {
    Serial.println(F("FATAL: nRF24L01+ not found. Check 3.3 V (not 5 V), CE=D9, CSN=D10."));
    while (true) {
      digitalWrite(PIN_LED, HIGH);
      delay(400);
      digitalWrite(PIN_LED, LOW);
      delay(120);
    }
  }

  Serial.println(F("Hold the glove LEVEL and press CAL (D2) to zero."));
  Serial.println(F("CSV: ms,pitch_deg,roll_deg,throttle,steer,ok"));
}

void loop() {
  float ax, ay, az;
  if (!mpuReadAccel(ax, ay, az)) {
    blinkLed(80);
    return;
  }

  float pitch, roll;
  accelToTilt(ax, ay, az, pitch, roll);

  if (digitalRead(PIN_CAL) == LOW) {
    delay(40);
    if (digitalRead(PIN_CAL) == LOW) {
      pitchOffset = pitch;
      rollOffset = roll;
      calibrated = true;
      Serial.println(F("Calibrated at current level."));
      digitalWrite(PIN_LED, HIGH);
      delay(250);
    }
  }

  const float pitchCmd = pitch - pitchOffset;
  const float rollCmd = roll - rollOffset;
  const int16_t throttle = mapStick(pitchCmd, PITCH_FULL_DEG);
  const int16_t steer = mapStick(rollCmd, ROLL_FULL_DEG);

  GesturePacket pkt;
  pkt.magic = MAGIC;
  pkt.version = PKT_VERSION;
  pkt.throttle = throttle;
  pkt.steer = steer;
  pkt.flags = FLAG_ENABLE | (calibrated ? FLAG_CALIBRATED : 0);
  pkt.seq = seq++;
  pkt.crc = 0;
  pkt.crc = xorCrc(pkt);

  const uint32_t now = millis();
  if (now - lastSendMs >= (1000UL / PACKET_HZ)) {
    lastSendMs = now;
    const bool ok = radio.write(&pkt, sizeof(pkt));
    if (ok) {
      digitalWrite(PIN_LED, HIGH); /* solid = truck ACKed */
    } else {
      blinkLed(200); /* no ACK — truck off / out of range */
    }
    Serial.print(now);
    Serial.print(',');
    Serial.print(pitchCmd, 1);
    Serial.print(',');
    Serial.print(rollCmd, 1);
    Serial.print(',');
    Serial.print(throttle);
    Serial.print(',');
    Serial.print(steer);
    Serial.print(',');
    Serial.println(ok ? 1 : 0);
  }
}
