# Firmware

Two sketches plus a bench tool. Arduino IDE 2.x. Library **RF24** by TMRh20 **only** extra dependency.

| Sketch | Board | Role |
| --- | --- | --- |
| [`firmware/glove_tx/glove_tx.ino`](../firmware/glove_tx/glove_tx.ino) | Nano | MPU-6050 → packets |
| [`firmware/truck_rx/truck_rx.ino`](../firmware/truck_rx/truck_rx.ino) | Uno | Packets → BTS7960 |
| [`firmware/motor_bench/motor_bench.ino`](../firmware/motor_bench/motor_bench.ino) | Uno | Serial stick, no radio |

`FIRMWARE_VERSION` is **1.0.0**. Bump it with [CHANGELOG.md](../firmware/CHANGELOG.md) when you tag.

## IDE settings

**Glove:** Board **Arduino Nano**, Processor **ATmega328P** or **ATmega328P (Old Bootloader)** if upload fails. Port = the Nano.

**Truck:** Board **Arduino Uno**. Port = the Uno.

Never have **two 5 V sources** on the Uno (USB + buck) at once.

## Radio packet

```
magic 0x4B | version 1 | int16 throttle | int16 steer | flags | seq | xor crc
```

Address `KTRK1`, channel 76, 250 kbps, auto-ack. Failsafe **200 ms** without a valid packet → PWM 0.

## Calibration

Glove Serial 115200 CSV: `ms,pitch_deg,roll_deg,throttle,steer,ok`

Hold the glove as you will drive (palm down, standing). Press **CAL**. Deadband is **8°**. Full stick **35°**.

If forward is backward, see [wiring.md](wiring.md) polarity.

## Updates

Watch GitHub Releases. Backup your `PITCH_FULL_DEG` / `VBAT_CUTOFF` before pulling. Tag `v1.0.0` matches this tree.
