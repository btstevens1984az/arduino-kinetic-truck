/*
 * Arduino Kinetic Truck — vehicle receiver / 4WD mixer
 * Version: 1.0.0
 *
 * nRF24L01+ gesture packets → dual BTS7960 (IBT-2) H-bridges → four 12 V
 * metal-gear motors (left pair / right pair tank mix).
 *
 * Copyright (c) 2026 Brandon Stevens
 * SPDX-License-Identifier: MIT
 *
 * Educational DIY robot. Private property only. Lost radio, bad CRC, or
 * E-STOP MUST command zero PWM. Arduino PWM here is OK because traction
 * is 12 V brushed DC through 43 A drivers — not a 72 V vehicle inverter.
 *
 * ---------------------------------------------------------------------------
 * Pinout (Arduino Uno R3, 5 V logic)
 * ---------------------------------------------------------------------------
 *   D7   CE    nRF24L01+
 *   D8   CSN   nRF24L01+
 *   D11  MOSI  nRF24L01+  (hardware SPI — do not PWM this pin)
 *   D12  MISO  nRF24L01+
 *   D13  SCK   nRF24L01+
 *   D5   LEFT  BTS7960 RPWM   (forward)
 *   D6   LEFT  BTS7960 LPWM   (reverse)
 *   D4   LEFT  BTS7960 R_EN + L_EN
 *   D3   RIGHT BTS7960 RPWM
 *   D9   RIGHT BTS7960 LPWM
 *   D2   RIGHT BTS7960 R_EN + L_EN
 *   D10  E-STOP  NC button to GND (INPUT_PULLUP). Open = STOP.
 *   A0   pack voltage divider (see docs/wiring.md)
 *   A1   status LED (220 Ω)
 *   3V3  nRF24 VCC   NEVER 5 V
 *   VIN  do NOT feed 12 V into VIN if a 5 V buck already powers the barrel
 *        — pick ONE 5 V source (recommended: 12 V → 5 V 3 A buck → 5 V pin).
 *
 * Library: TMRh20 RF24
 * Board: Arduino Uno. Serial Monitor: 115200.
 */

#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>

#define FIRMWARE_VERSION "1.0.0"

static const uint8_t PIN_CE = 7;
static const uint8_t PIN_CSN = 8;
static const uint8_t PIN_L_RPWM = 5;
static const uint8_t PIN_L_LPWM = 6;
static const uint8_t PIN_L_EN = 4;
static const uint8_t PIN_R_RPWM = 3;
static const uint8_t PIN_R_LPWM = 9;
static const uint8_t PIN_R_EN = 2;
static const uint8_t PIN_ESTOP = 10;
static const uint8_t PIN_LED = A1;
static const uint8_t PIN_VBAT = A0;

RF24 radio(PIN_CE, PIN_CSN);
static const uint8_t RADIO_ADDR[6] = "KTRK1";

#define MAGIC 0x4B
#define PKT_VERSION 1
#define FLAG_ENABLE 0x01

struct GesturePacket {
  uint8_t magic;
  uint8_t version;
  int16_t throttle;
  int16_t steer;
  uint8_t flags;
  uint8_t seq;
  uint8_t crc;
};

static const uint16_t FAILSAFE_MS = 200;
static const uint8_t RAMP_STEP = 8;     /* PWM counts per 20 ms loop */
static const int PWM_MAX = 255;
/* Divider 10 kΩ pack+ → A0, 2.2 kΩ A0 → GND. AREF = 5 V. */
static const float VBAT_SCALE = 5.0f * (10.0f + 2.2f) / 2.2f / 1023.0f;
static const float VBAT_CUTOFF = 11.0f; /* 4S LiFePO4 under load. Empty ~10.0 V. */

static int leftCmd = 0;
static int rightCmd = 0;
static int leftOut = 0;
static int rightOut = 0;
static uint32_t lastPktMs = 0;
static uint32_t lastMixMs = 0;
static bool radioOk = false;

static uint8_t xorCrc(const GesturePacket &p) {
  const uint8_t *b = reinterpret_cast<const uint8_t *>(&p);
  uint8_t c = 0;
  for (uint8_t i = 0; i < sizeof(GesturePacket) - 1; i++) {
    c ^= b[i];
  }
  return c;
}

static int clamp255(int v) {
  if (v > PWM_MAX) {
    return PWM_MAX;
  }
  if (v < -PWM_MAX) {
    return -PWM_MAX;
  }
  return v;
}

static int slew(int current, int target) {
  if (target > current + RAMP_STEP) {
    return current + RAMP_STEP;
  }
  if (target < current - RAMP_STEP) {
    return current - RAMP_STEP;
  }
  return target;
}

static void driveChannel(uint8_t rpwm, uint8_t lpwm, uint8_t en, int speed) {
  if (speed == 0) {
    analogWrite(rpwm, 0);
    analogWrite(lpwm, 0);
    digitalWrite(en, LOW); /* coast when idle — cooler drivers */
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

static void allStop() {
  leftCmd = rightCmd = leftOut = rightOut = 0;
  driveChannel(PIN_L_RPWM, PIN_L_LPWM, PIN_L_EN, 0);
  driveChannel(PIN_R_RPWM, PIN_R_LPWM, PIN_R_EN, 0);
}

static void tankMix(int16_t throttle, int16_t steer) {
  /* Same mix the live sim uses: left = T+S, right = T-S, then saturate. */
  int left = (int)throttle + (int)steer;
  int right = (int)throttle - (int)steer;
  const int peak = max(abs(left), abs(right));
  if (peak > PWM_MAX) {
    left = left * PWM_MAX / peak;
    right = right * PWM_MAX / peak;
  }
  leftCmd = clamp255(left);
  rightCmd = clamp255(right);
}

static bool radioBegin() {
  if (!radio.begin()) {
    return false;
  }
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(76);
  radio.setAutoAck(true);
  radio.setCRCLength(RF24_CRC_16);
  radio.setPayloadSize(sizeof(GesturePacket));
  radio.openReadingPipe(1, RADIO_ADDR);
  radio.startListening();
  return true;
}

static float readPackVolts() {
  long acc = 0;
  for (uint8_t i = 0; i < 8; i++) {
    acc += analogRead(PIN_VBAT);
  }
  return (acc / 8.0f) * VBAT_SCALE;
}

void setup() {
  pinMode(PIN_L_RPWM, OUTPUT);
  pinMode(PIN_L_LPWM, OUTPUT);
  pinMode(PIN_L_EN, OUTPUT);
  pinMode(PIN_R_RPWM, OUTPUT);
  pinMode(PIN_R_LPWM, OUTPUT);
  pinMode(PIN_R_EN, OUTPUT);
  pinMode(PIN_ESTOP, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  allStop();

  Serial.begin(115200);
  delay(200);
  Serial.println(F("Arduino Kinetic Truck  truck_rx  v" FIRMWARE_VERSION));
  Serial.println(F("E-STOP D10 must be held closed to GND (NC loop)."));

  if (!radioBegin()) {
    Serial.println(F("FATAL: nRF24L01+ not found. 3.3 V only. CE=D7 CSN=D8."));
    while (true) {
      digitalWrite(PIN_LED, HIGH);
      delay(80);
      digitalWrite(PIN_LED, LOW);
      delay(80);
      allStop();
    }
  }

  lastPktMs = millis();
  Serial.println(F("CSV: ms,Lcmd,Rcmd,Lout,Rout,vbat,estop,failsafe"));
}

void loop() {
  GesturePacket pkt;
  if (radio.available()) {
    radio.read(&pkt, sizeof(pkt));
    const uint8_t gotCrc = pkt.crc;
    pkt.crc = 0;
    if (pkt.magic == MAGIC && pkt.version == PKT_VERSION && xorCrc(pkt) == gotCrc) {
      lastPktMs = millis();
      radioOk = true;
      if (pkt.flags & FLAG_ENABLE) {
        tankMix(pkt.throttle, pkt.steer);
      } else {
        leftCmd = rightCmd = 0;
      }
    }
  }

  const uint32_t now = millis();
  const bool estop = digitalRead(PIN_ESTOP) == HIGH; /* NC open = stop */
  const bool failsafe = (now - lastPktMs) > FAILSAFE_MS;
  const float vbat = readPackVolts();
  const bool undervolt = vbat > 6.0f && vbat < VBAT_CUTOFF; /* ignore if divider unwired (reads ~0) */

  if (estop || failsafe || undervolt) {
    leftCmd = rightCmd = 0;
    radioOk = false;
  }

  if (now - lastMixMs >= 20) {
    lastMixMs = now;
    leftOut = slew(leftOut, leftCmd);
    rightOut = slew(rightOut, rightCmd);
    driveChannel(PIN_L_RPWM, PIN_L_LPWM, PIN_L_EN, leftOut);
    driveChannel(PIN_R_RPWM, PIN_R_LPWM, PIN_R_EN, rightOut);

    digitalWrite(PIN_LED, (!estop && !failsafe) ? HIGH : ((now / 150) % 2));

    static uint32_t lastPrint = 0;
    if (now - lastPrint >= 100) {
      lastPrint = now;
      Serial.print(now);
      Serial.print(',');
      Serial.print(leftCmd);
      Serial.print(',');
      Serial.print(rightCmd);
      Serial.print(',');
      Serial.print(leftOut);
      Serial.print(',');
      Serial.print(rightOut);
      Serial.print(',');
      Serial.print(vbat, 2);
      Serial.print(',');
      Serial.print(estop ? 1 : 0);
      Serial.print(',');
      Serial.println(failsafe ? 1 : 0);
    }
  }
}
