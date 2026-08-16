# Wiring

Two separate 5 V brains. One 12.8 V traction pack. **Common ground** between pack negative, buck negative, Uno GND, and both BTS7960 GND pads.

## Glove (Nano)

```
MPU-6050 GY-521
  VCC → Nano 5V
  GND → Nano GND
  SDA → Nano A4
  SCL → Nano A5
  INT  unused

nRF24L01+ on a 3.3 V adapter board
  VCC → Nano 3V3     (NOT 5V)
  GND → Nano GND
  CE  → D9
  CSN → D10
  MOSI → D11
  MISO → D12
  SCK  → D13
  IRQ  unused

CAL button  between D2 and GND  (INPUT_PULLUP)
Status LED  D3 → 220 Ω → GND

Glove power: 1S LiPo → TP4056 → 5 V boost → Nano 5V pin
             (USB is fine on the bench; unplug USB before boosting 5 V in)
```

## Truck (Uno)

```
nRF24L01+ on a 3.3 V adapter
  VCC → Uno 3V3
  GND → Uno GND
  CE  → D7
  CSN → D8
  MOSI → D11
  MISO → D12
  SCK  → D13

Left BTS7960 (IBT-2)  — left front + left rear motors in parallel
  RPWM → D5
  LPWM → D6
  R_EN + L_EN → D4
  VCC  → 5 V buck
  GND  → common GND
  B+ / B− → pack + / pack −  (after 30 A fuse)
  M+ / M− → left motor pair

Right BTS7960
  RPWM → D3
  LPWM → D9
  R_EN + L_EN → D2
  B+ / B− → pack
  M+ / M− → right motor pair

E-STOP  NC  between D10 and GND
Status LED  A1 → 220 Ω → GND

Pack voltage divider
  pack+ ── 10 kΩ ── A0 ── 2.2 kΩ ── GND
  (14.6 V full → ~2.63 V at A0, under 5 V)

5 V buck
  IN+  → fused pack+
  IN−  → pack−
  OUT+ → Uno 5V pin  (do not also plug USB while the buck is feeding 5V)
  OUT− → GND
```

## Motor pairing

Both left motors must spin the **same way** for forward. If a wheel fights, swap **that motor’s** two leads. Right pair the same. Then, if the whole truck runs backward for “palm down,” swap the throttle sign in `glove_tx.ino` (`throttle = -mapStick(...)`) **or** swap left RPWM/LPWM with LPWM/RPWM as a pair — pick one method and document it on the lid.

## Radio rules

- Both modules: **channel 76**, **250 kbps**, address `KTRK1`, payload `sizeof(GesturePacket)`.
- PA/LNA modules need a **stiff 3.3 V**. The adapter board exists because the Uno 3V3 pin is weak. If ACK fails at one meter, that is the first suspect.
- Keep the truck antenna vertical and 30 mm from the motor wires.

## E-STOP

`INPUT_PULLUP` on D10. The published loop is **normally closed to GND**. Button mashed **or** a broken wire **opens** the pin → HIGH → firmware zeros PWM. Do not wire this as NO “press to stop” unless you also change the sketch — a broken wire would then fail **silent**.
