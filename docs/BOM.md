# Bill of materials — Arduino Kinetic Truck v1.0.0

Approximate **USD, August 2026**, hobby-vendor street prices. Buy **one** of each unless a qty is listed. Substitutions are listed; **do not** drop back to an L298N toy chassis and call it this truck.

Payload target: **≥ 5 lb (2.27 kg)** on the cargo deck plus the rolling chassis (~9 lb curb). Design GVW **~14 lb (6.4 kg)**.

## Buy list

| Qty | Item | Spec | Why this class | Approx. |
| --- | --- | --- | --- | --- |
| 1 | Truck MCU | Arduino **Uno R3** (ATmega328P) | Enough PWM + SPI; 5 V logic matches BTS7960 | $15–28 genuine; $5–10 clone |
| 1 | Glove MCU | Arduino **Nano** (ATmega328P) | Fits a glove back | $5–12 |
| 1 | IMU | **MPU-6050 / GY-521** | 3-axis accel for pitch/roll. Same job as the Nevon accelerometer | $2–6 |
| 2 | Radio | **nRF24L01+ PA/LNA** + **3.3 V adapter** | Replaces 434 MHz ASK Tx/Rx. Adapter is mandatory — modules die on 5 V | $8–14 / pair |
| 2 | Motor driver | **BTS7960 43 A (IBT-2)** | Left pair + right pair. **L298N / L293D are too small** | $12–22 / pair |
| 4 | Drive motor | **12 V 37 mm 555-class metal-gear**, **60 RPM**, stall **≥ 15 kg·cm** each | 4WD. See torque note below | $40–70 / set of 4 |
| 4 | Wheel | **125–135 mm** knobby rubber monster-truck tire + hex hub for 37 mm D-shaft | Ground clearance + traction with 5 lb | $20–40 / set |
| 4 | Shock | **90–110 mm** oil or spring damper, M4 ends | Look + keep the deck level on ruts | $12–20 |
| 1 | Chassis stock | **3 mm 6061 aluminum** sheet or **25×25×3 mm** C-channel, ~300×200 mm ladder | Beef. 3 mm plywood is a prototype-only stand-in | $20–40 |
| 1 | Deck / cage | 3 mm aluminum or HDPE cargo deck + 6 mm aluminum roll-hoop stock | 5 lb strap-down surface | $15–25 |
| 1 | Traction pack | **12.8 V (4S) LiFePO4 10 Ah**, **≥ 30 A** BMS, **XT60** or Anderson Powerpole 45 A | Beefy + chemistry that does not belong in a fire bag the way a 3S LiPo does | $45–90 |
| 1 | Charger | Matching **14.6 V LiFePO4** CC/CV, 2–5 A | Do not use a LiPo charger profile | $15–30 |
| 1 | Buck | **12 V → 5 V 3 A** (LM2596-class or better) | Arduino + radio. Never VIN from raw 12 V as the only plan | $3–8 |
| 1 | Fuse | **30 A** blade + holder on pack + | Faults happen | $3 |
| 1 | E-stop | **NC** 12 mm mushroom or panel button | Hardware stop. Firmware failsafe is the second layer | $6–12 |
| 1 | Glove | Mechanic glove, medium/large | Host for Nano + IMU | $8 |
| 1 | Glove cell | **1S 3.7 V 400–800 mAh** LiPo + **TP4056** USB charger + **5 V boost** (or a 9 V eliminated — do not) | Hours of tilt TX | $8–12 |
| 1 | Cal button | 6 mm tactile, glove-strap mount | Zero IMU | $1 |
| misc | Wire | **16 AWG** silicone motor, **22 AWG** signal, XT60, DuPont | | $15 |
| misc | Hardware | M3/M4 bolts, locknuts, rubber battery strap, 220 Ω LED, 10 kΩ + 2.2 kΩ divider | | $10 |
| 1 | Payload for test | **5 lb** plate, sandbag, or dumbbell | Honest haul test | already owned |

**Street total (one truck + one glove): about $250–420** depending on genuine vs clone Uno and whether you already have aluminum stock.

Search terms:

```text
12V 60RPM 37mm 555 metal gear motor 15kgcm
BTS7960 43A IBT-2 motor driver
nRF24L01+ PA LNA 3.3V adapter
12.8V 10Ah LiFePO4 30A BMS XT60
MPU-6050 GY-521
125mm robot monster truck wheel 6mm hex
```

## Torque (why four 15 kg·cm motors)

| | |
| --- | --- |
| Curb (chassis + motors + pack + wheels) | **~4.1 kg / 9.0 lb** |
| Payload | **2.27 kg / 5.0 lb** |
| Design GVW | **~6.4 kg / 14 lb** |
| Wheel radius | **65 mm** |
| 20° dirt ramp + rolling | **~1.9 N·m** at the axles (~19 kg·cm) |
| Four motors, 50 % derate for dirt | **~30 kg·cm available** stall class |

L298N two-wheel toy kits stall around **0.8–1.5 kg·cm** per yellow TT motor. They will not haul 5 lb up a ramp. Do not substitute them.

## Power budget (honest)

| State | Pack current (12.8 V) | Notes |
| --- | --- | --- |
| Idle, radio up | 0.15–0.25 A | Uno + nRF24 + LED |
| Flat dirt, 5 lb, cruise | 4–8 A | Four geared motors, not stall |
| Ramp / grass / pivot | 12–20 A | Why the 30 A fuse and 43 A drivers |
| Four-motor stall (do not) | 40 A+ | Fuse should open. Do not sit stalled against a wall |

Runtime at mixed yard use **~45–90 minutes** on 10 Ah. Not a 4-hour brochure.

## Forbidden substitutions

- **L298N, L293D, MX1508, DRV8833** as traction drivers
- Two yellow **TT** / BO motors and a 2WD acrylic “robot chassis”
- **9 V** alkaline as the truck pack
- Feeding **nRF24L01+ with 5 V VCC**
- Hobby **3S LiPo** as v1 traction if you are not already LiPo-competent (LiFePO4 is the published pack)
- Steering-only **hobby servo** + 2WD — this design is **4WD tank mix**

## Acceptable substitutions

- **Uno → Mega 2560**: extra pins, same sketches (pins unchanged)
- **Nano → Nano Every**: glove TX still builds; select the Every board
- Motors: **12 V 30–80 RPM** 37 mm with **≥ 15 kg·cm stall**. Faster 200 RPM motors need a current rethink
- Drivers: **Cytron MDD10A** or **Sabertooth 2x32** (rewire enables; keep failsafe)
- Pack: **12.8 V 6 Ah** LFP (≥ 20 A BMS) for a lighter truck; shorten runtime
- Radio: **nRF24L01+** without PA/LNA for indoor bench only (~10 m)

## Tools

Soldering iron, 2.5–4 mm hex, drill + step bit, 3 mm aluminum-capable blade or a fab shop, multimeter, 30 A DC clamp if you have one, fire-safe charge area for the small glove LiPo.
