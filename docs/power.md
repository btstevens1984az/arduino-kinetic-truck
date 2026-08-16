# Power and drivetrain

v1 traction chemistry is **LiFePO4 only**. One **12.8 V nominal (4S LFP)** module, **10 Ah**, BMS **≥ 30 A** continuous.

Arduino **never** sees 12 V. A buck makes 5 V. nRF24 **never** sees 5 V.

## Pack

| | |
| --- | --- |
| Chemistry | LiFePO4 |
| Series | 4S |
| Nominal | 12.8 V |
| Full | 14.6 V |
| Empty / firmware cut | 10.0 V / **11.0 V** under load |
| Capacity | 10 Ah |
| BMS | 30 A cont, 60 A pulse class |
| Connector | XT60 or Anderson 45 A |
| Fuse | 30 A blade, pack+ to everything |
| Mass | 1.1–1.6 kg |

Hobby 3S LiPo will spin the motors. It is **not** the published v1 pack. If you already live in LiPo fire bags, 3S 5000 mAh 30C works electrically (11.1 V nom) — you must retune `VBAT_CUTOFF` and you accept the chemistry. The README still tells builders to buy LFP.

## Drivers

Each **BTS7960** half-bridge pair is rated **43 A**. Left wheels share one module, right wheels the other. Peak dirt/pivot current is the reason this is not an L298N.

PWM is Arduino `analogWrite` on pins 3, 5, 6, 9 (Timers 0 and 2 / Timer 1). SPI for the radio uses 11/12/13 — do not move RPWM onto D11.

## Mix

Identical to [`web/index.html`](../web/index.html) and `truck_rx.ino`:

```
left  = throttle + steer
right = throttle - steer
then scale so max(|L|,|R|) ≤ 255
```

Palm pitch forward → both pairs forward. Roll right → left pair faster / right pair slower or reverse → **skid steer**. There is no steering servo.

## 5 lb haul

Keep the payload **on the deck, over the rear axle or slightly forward of it**, strapped. A 5 lb plate hanging off a rear hitch is a wheelie, not a spec. First haul on **flat packed dirt or garage concrete**, not grass, at **≤ 40 % PWM** (`motor_bench` keys `4`).
