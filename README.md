![Kinetic Truck logo: dark metal plaque with a knobby tire, a hand-tilt glyph, and the wordmark KINETIC TRUCK](media/diagrams/kinetic-truck-logo.jpg)

# Arduino Kinetic Truck

**Hand-motion 4WD monster truck** — tilt a glove, haul **at least 5 lb (2.27 kg)** on a lifted four-wheel chassis.

This is the beefy version of the classic [hand-motion robotic vehicle](https://nevonprojects.com/hand-motion-controlled-robotic-vehicle/) idea (accelerometer glove → radio → motor driver). The Nevon write-up uses an 8051, an ATmega, ASK RF, and a small robotic chassis. **Arduino Kinetic Truck** keeps the gesture loop and replaces the drivetrain: **four 12 V metal-gear motors**, **dual 43 A BTS7960** H-bridges, a **12.8 V 10 Ah LiFePO4** pack, and an aluminum ladder frame with monster-truck wheels and a strap-down cargo deck.

**Firmware:** [`firmware/glove_tx`](firmware/glove_tx/glove_tx.ino) + [`firmware/truck_rx`](firmware/truck_rx/truck_rx.ino) — v1.0.0  
**License:** [MIT](LICENSE) — Copyright © 2026 Brandon Stevens ([btstevens1984az](https://github.com/btstevens1984az))

Live mix in the browser (same `left = T+S`, `right = T−S` as the Uno): **[GitHub Pages simulator](https://btstevens1984az.github.io/arduino-kinetic-truck/)** · local [`web/index.html`](web/index.html)

---

![Assembled 4WD Kinetic Truck on a workshop floor, 5 lb plates on the cargo deck](hardware/photos/00-hero-assembled.jpg)

*Photoreal render of the published v1 layout (not a factory photograph). Overwrite with a photo of your build using the same filename.*

---

## Real-time motion

These GIFs are on this README so you can see the truck **move** before you order aluminum. The haul clip is interpolated from a four-frame drive-by of the published body with a 5 lb deck load. The overhead clip is the **exact firmware mixer** drawn on a dirt yard. When you film a garage unit, overwrite the same files ([docs/photo-video-checklist.md](docs/photo-video-checklist.md)).

![Truck hauling 5 lb across a dirt yard](media/gifs/01-realtime-haul.gif)

*5 lb payload, 4WD, packed dirt — drive-by.*

![Skid-steer turn in dirt](media/gifs/02-skid-turn.gif)

*Tank mix: roll the glove and the left/right pairs fight → pivot.*

![Glove tilt on the left, truck rolling on the right](media/gifs/03-glove-to-truck.gif)

*Glove pitch/roll → nRF24 packets → truck. LED on the Nano goes solid when the Uno ACKs.*

![Ramp climb with 5 lb on deck](media/gifs/04-ramp-climb.gif)

*First payload test after polarity is proven on stands.*

![Overhead kinematic mix matching truck_rx.ino](media/gifs/05-overhead-mix.gif)

*Firmware mix at 50 Hz: forward, skid, reverse, level/failsafe.*

![Truck coming toward camera](media/gifs/06-coming-at-camera.gif)

---

## Gesture map

| Glove (palm down) | Truck |
| --- | --- |
| Pitch fingers down / palm forward | Both pairs **forward** |
| Pitch fingers up | Both pairs **reverse** |
| Roll right | Skid **right** (left pair faster) |
| Roll left | Skid **left** |
| Hold level (inside 8° deadband) | **Stop** |
| Radio quiet &gt; 200 ms or E-STOP open | **PWM 0** |

Same idea as the Nevon accelerometer glove, without buttons for direction.

---

## Important disclaimers

**Read this before you fuse a 10 Ah pack to four gear motors.**

- Educational **DIY robot**, **not** street-legal, **not** a certified vehicle, **not** a ride-on. **5 lb is cargo**, not a child or a pet.
- **Private property only.** First motion with a spotter holding the **NC E-STOP**.
- **12.8 V / 30 A** will burn skin and tools. Fuse pack+ first. Arduino never sees traction voltage except the A0 divider.
- **nRF24L01+ VCC is 3.3 V.** 5 V kills the module.
- **L298N + yellow TT motors are not this project.** They will not haul 5 lb on 125 mm tires.
- Builders **assume zero liability**. Software is MIT **AS IS**.

Full text: [docs/safety.md](docs/safety.md).

---

## How it works

```
Glove Nano + MPU-6050  --nRF24 2.4 GHz-->  Uno + dual BTS7960  -->  4× 12 V 37 mm motors
       tilt → throttle/steer packet              tank mix + failsafe         left pair / right pair
```

1. GY-521 accelerometer on the glove reports pitch and roll (`atan2` on accel, 8° deadband, 35° = full stick).
2. Nano sends a 9-byte packet 50 times a second (`magic 0x4B`, CRC, auto-ack).
3. Uno mixes **left = throttle + steer**, **right = throttle − steer**, ramps PWM, and **zeros motors** if packets stop, CRC fails, pack sags under 11.0 V, or D10 (NC E-STOP) opens.
4. Each BTS7960 drives **two** paralleled motors (one side of the truck).

Original Nevon stack (8051 + ASK RF + small chassis) is documented on [their project page](https://nevonprojects.com/hand-motion-controlled-robotic-vehicle/). This repo does not copy their files; it is a new Arduino 4WD design for a 5 lb deck.

---

## Documentation map

| Doc | Contents |
| --- | --- |
| [docs/BOM.md](docs/BOM.md) | Full parts, 2026 prices, substitutions, torque math |
| [docs/assembly.md](docs/assembly.md) | Phase 0–7 with photo slots |
| [docs/wiring.md](docs/wiring.md) | Glove + truck pinout, divider, E-STOP |
| [docs/power.md](docs/power.md) | 4S LiFePO4, drivers, mix |
| [docs/firmware.md](docs/firmware.md) | IDE, packet, calibration |
| [docs/safety.md](docs/safety.md) | Non-negotiables |
| [docs/photo-video-checklist.md](docs/photo-video-checklist.md) | Filenames for stills and GIFs |
| [CONTRIBUTING.md](CONTRIBUTING.md) · [SUPPORT.md](SUPPORT.md) · [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) | Community |

---

## BOM summary

Approximate **USD, August 2026**. Full table: [docs/BOM.md](docs/BOM.md). Street total **~$250–420**.

| Item | Published v1 | Do not use |
| --- | --- | --- |
| Truck MCU | Arduino **Uno R3** | — |
| Glove MCU | Arduino **Nano** | — |
| IMU | MPU-6050 GY-521 | — |
| Radio | **nRF24L01+ PA/LNA** + 3.3 V adapter (pair) | 5 V on VCC |
| Drivers | **2× BTS7960 43 A (IBT-2)** | L298N / L293D |
| Motors | **4× 12 V 37 mm, 60 RPM, ≥ 15 kg·cm stall** | Yellow TT / BO |
| Wheels | **125–135 mm** knobby | 65 mm robot wheels |
| Pack | **12.8 V (4S) LiFePO4 10 Ah, ≥ 30 A BMS** | 9 V alkaline, toy AA pack |
| Frame | **3 mm 6061** ladder ~300×200 mm | 2WD acrylic kit |

Curb **~10 lb**, payload **5 lb**, GVW **~15 lb**. Four motors in the 15 kg·cm stall class cover a 20° dirt ramp with margin (`python scripts/mass_budget.py`).

---

## What it looks like

![Front of the lifted 4WD truck](hardware/photos/01-front-assembled.jpg)

*Front — LED bar, knobby track, antenna.*

![Side profile showing lift and cargo deck](hardware/photos/02-side-profile.jpg)

*Side — belly clearance and 5 lb sandbag on the deck.*

![Overhead electronics layout](hardware/photos/03-overhead.jpg)

*Plan — pack center, drivers, Uno, four motors.*

![Glove transmitter](hardware/photos/04-glove-controller.jpg)

*Glove — Nano, MPU-6050, nRF24, 1S cell on the back of the hand.*

![Chassis and four gear motors](hardware/photos/05-chassis-motors.jpg)

*Drivetrain — 37 mm metal-gear motors on the ladder.*

![12.8 V LiFePO4 pack clamped in the chassis](hardware/photos/06-battery-pack.jpg)

*Traction pack — 4S LFP, fused, XT60.*

![Wiring bay with Uno and dual BTS7960](hardware/photos/08-wiring-bay.jpg)

*Logic bay — 43 A drivers, not an L298N.*

---

## Step-by-step: assemble

Long form with photos: [docs/assembly.md](docs/assembly.md). Wiring detail: [docs/wiring.md](docs/wiring.md).

### Phase 0 — charge and software

1. Read [docs/safety.md](docs/safety.md).
2. Charge the **4S LiFePO4** on a **14.6 V LiFePO4** charger. Rest voltage should sit near **13.2–13.6 V**.
3. Charge the **glove 1S LiPo** on a TP4056 **in a fire bag**, attended.
4. Install **Arduino IDE 2.x**. Boards: Uno + Nano. Library Manager: **RF24** by TMRh20.

### Phase 1 — ladder frame

1. Cut two **300 mm** rails and three **~190 mm** crossmembers from **3 mm 6061** (or 25×25×3 mm C-channel).
2. Square a rectangle whose **track** (tire centerline) will be about **220–260 mm**.
3. Drill motor-mount holes **before** paint. Optional printable mount: [`hardware/3d-models/motor-mount-37mm.scad`](hardware/3d-models/motor-mount-37mm.scad) — **measure your motor’s face holes** first.
4. Add a belly pan under the pack bay. Deburr everything.

![Frame and motors on the bench](hardware/photos/09-frame-on-bench.jpg)

### Phase 2 — four motors, wheels, shocks

1. Bolt four **12 V 37 mm 60 RPM** gearmotors, shafts outboard, axles **parallel** (skid-steer 4WD that toes in fights itself and trips the fuse).
2. Fit **125–135 mm** knobby wheels. Target **40–60 mm** belly clearance.
3. Fit four 90–110 mm shocks. v1 does not require CNC A-arms; it does require the axles to stay parallel under a 5 lb deck.
4. Spin each wheel by hand. No scrape.

### Phase 3 — pack and 5 V

1. Strap the **10 Ah LFP** in the **center** of the ladder on rubber.
2. **Pack+ → 30 A blade fuse →** BTS7960 B+ **and** buck IN+.
3. Pack− is the common ground for drivers, buck, and Uno.
4. Buck **5.0–5.2 V** into the Uno **5V pin** (not VIN). Measure **before** the board is on the bus.
5. Voltage divider: **10 kΩ** pack+ to A0, **2.2 kΩ** A0 to GND.

### Phase 4 — drivers, radio, E-STOP

**Truck Uno**

| Pin | Function |
| --- | --- |
| D7 / D8 | nRF24 CE / CSN |
| D11 D12 D13 | SPI (do not PWM D11) |
| D5 / D6 / D4 | Left BTS7960 RPWM / LPWM / EN |
| D3 / D9 / D2 | Right BTS7960 RPWM / LPWM / EN |
| D10 | E-STOP **NC to GND** |
| A0 / A1 | Pack divider / status LED |
| 3V3 | nRF24 VCC **only** |

1. Left front + left rear motors **in parallel** on the left IBT-2. Right pair on the right IBT-2. **16 AWG**.
2. nRF24 on a **3.3 V adapter**, antenna vertical, 30 mm from motor leads.
3. E-STOP is **normally closed**. An open wire must stop the truck.

**Glove Nano**

| Pin | Function |
| --- | --- |
| A4 / A5 | MPU-6050 SDA / SCL |
| D9 / D10 | nRF24 CE / CSN |
| D11 D12 D13 | SPI |
| D2 | CAL button to GND |
| D3 | Status LED |
| 3V3 | nRF24 VCC |

IMU **flat** on the back of the hand, X toward the fingers.

### Phase 5 — deck and hoop

1. Cargo deck on the rear third with **four strap slots**. 5 lb must not slide into the hoop.
2. Simple 6 mm hoop = lift handle and wire guard, not a racing cage.
3. Optional headlights on 5 V with 220 Ω, not on motor PWM.

### Phase 6 — glove build

1. Velcro Nano + GY-521 + nRF24 adapter + 1S pack on the glove back.
2. CAL where the other hand can press it. Hold **level**, press once after boot.
3. Do not fold the PA/LNA antenna against a steel watch.

---

## Step-by-step: program

### 1. Motor polarity (no radio)

1. Truck on **stands**, wheels free. E-STOP closed to GND.
2. **Disconnect USB** from the Uno if the 5 V buck is already feeding the 5V pin — one 5 V source only.
3. Open [`firmware/motor_bench/motor_bench.ino`](firmware/motor_bench/motor_bench.ino). Board **Arduino Uno**. Upload.
4. Serial Monitor **115200**. Type `f` then Enter. All four wheels must run **forward**. Swap **that motor’s two leads** if one fights.
5. `l` / `r` should pivot. `s` stops.

### 2. Truck receiver

1. Open [`firmware/truck_rx/truck_rx.ino`](firmware/truck_rx/truck_rx.ino). Same Uno. Upload.
2. Serial should print `CSV: ms,Lcmd,Rcmd,Lout,Rout,vbat,estop,failsafe`. With no glove, `failsafe=1` and PWM stays 0. That is success.

### 3. Glove transmitter

1. Open [`firmware/glove_tx/glove_tx.ino`](firmware/glove_tx/glove_tx.ino). Board **Arduino Nano**. If upload fails, set Processor to **ATmega328P (Old Bootloader)**.
2. Library **RF24** must already be installed.
3. Upload. Serial CSV: `ms,pitch_deg,roll_deg,throttle,steer,ok`.
4. If you see `FATAL: MPU-6050`, check A4/A5 and 5 V on the GY-521. If `FATAL: nRF24`, you almost certainly fed **5 V** to VCC or skipped the adapter.

### 4. Link

1. Power the truck pack (fused). Glove on battery or USB.
2. Hold the glove **level**, press **CAL**.
3. Glove LED **solid** = Uno **ACKed**. Blinking = no radio.
4. Tilt a few degrees — Serial on the Uno should leave failsafe and show non-zero L/R.

### 5. First floor inch, then 5 lb

1. Spotter on the mushroom E-STOP. Empty deck. Palm-down **slight** pitch. It should creep, not launch (`RAMP_STEP` in `truck_rx` is 8 counts / 20 ms).
2. Strap a **5 lb** plate **on the deck, over/near the rear axle**, not hanging off a hitch.
3. Flat concrete or packed dirt. Then a short wood ramp ([photo](hardware/photos/15-ramp-climb.jpg)).

If forward is reverse after all four wheels agreed in `motor_bench`, invert throttle in `glove_tx.ino` (`throttle = -mapStick(...)`) and leave the high-current leads alone.

---

## Pin map (quick)

Full text copy: [`hardware/schematics/pin-map.txt`](hardware/schematics/pin-map.txt)

Radio: address **`KTRK1`**, channel **76**, **250 kbps**, packet magic **`0x4B`**.

---

## First-drive checklist

- [ ] Fuse in pack+, meter on 5 V buck **before** Uno 5V pin
- [ ] nRF24 on **3.3 V adapters** both ends
- [ ] E-STOP NC actually opens D10
- [ ] `motor_bench` forward = all four the same way
- [ ] Glove ACK LED solid at 2 m
- [ ] Failsafe: power-cycle the glove — truck must **coast/stop** within a blink
- [ ] Empty deck creep, then **5 lb strapped**

---

## Repository layout

```
firmware/glove_tx     Nano + MPU-6050 + nRF24
firmware/truck_rx     Uno + dual BTS7960 + failsafe
firmware/motor_bench  USB stick, no radio
docs/                 BOM, wiring, assembly, safety
hardware/photos/      README stills
media/gifs/           motion clips on this page
web/index.html        live mixer (browser)
scripts/              mass budget + GIF rebuild
```

Rebuild GIFs after you replace stills:

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install pillow
python scripts/prepare_photos.py
python scripts/render_gifs.py
python scripts/mass_budget.py
```

---

Inspired by the public **hand-motion controlled robotic vehicle** concept (accelerometer glove + RF + motor driver). Implementation, 4WD monster-truck frame, LFP pack, firmware, and docs in this repository are original work for **Arduino Kinetic Truck**.
