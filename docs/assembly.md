# Assembly

Numbered physical build. Photos on the README use these filenames. When you have a real garage unit, overwrite the same names.

## Phase 0 — bench, not dirt

1. Read [safety.md](safety.md) and [BOM.md](BOM.md).
2. Charge the **4S LiFePO4** with the matching 14.6 V charger. Confirm rest voltage **~13.2–13.6 V** after a full charge and rest.
3. Charge the **glove 1S LiPo** on a TP4056, fire bag, attended.
4. Install **Arduino IDE 2.x**, board support for Uno + Nano, library **RF24** by TMRh20.

## Phase 1 — ladder frame

1. Cut two **300 mm** rails and three **180–200 mm** crossmembers from 3 mm 6061 or 25 mm C-channel.
2. Square the rectangle. The **inside** width must clear two 37 mm motors + wheel offset so the **track** is ~220–260 mm.
3. Drill motor-mount holes **before** you paint. Four motors, shaft outboard.
4. Add a **skid / belly pan** under the pack bay so a rock cannot punch a cell.
5. File every edge. Aluminum burrs cut glove wiring later.

Photo slot: `hardware/photos/09-frame-on-bench.jpg`

## Phase 2 — motors, wheels, shocks

1. Bolt each 37 mm motor to a mount. Shafts must be **parallel**. A 1° toe-in on a skid-steer 4WD fights itself and eats current.
2. Press or screw the hex hubs. Tires on. The truck should sit **level** on a table with ~40–60 mm belly clearance.
3. Fit four shocks between rail and a simple A-arm or a solid axle plate. v1 does **not** require independent CNC arms — a solid mount plus shocks that look right is honest if the axles stay parallel.
4. Spin each wheel by hand. No scrape.

Photo slot: `hardware/photos/05-chassis-motors.jpg`

## Phase 3 — traction pack and 5 V

1. Mount the LiFePO4 in the **center** of the ladder, rubber pad, strap. CG low.
2. Pack+ → **30 A fuse** → a bus for both BTS7960 B+ and the buck IN+.
3. Pack− → common ground bus.
4. Buck **OUT 5 V** → Uno **5V pin** (not VIN). Confirm 5.0–5.2 V **before** plugging the Uno.
5. Divider 10 kΩ / 2.2 kΩ to A0.

Photo slot: `hardware/photos/06-battery-pack.jpg`

## Phase 4 — drivers and radio

1. Bolt both IBT-2 boards on standoffs, heat-sinks up, airflow.
2. 16 AWG: each driver M+/M− to **one side’s two motors in parallel**.
3. Logic pins per [wiring.md](wiring.md).
4. nRF24 on the **3.3 V adapter**, antenna vertical, away from motor leads.
5. E-STOP NC on D10. Status LED on A1.

Photo slot: `hardware/photos/08-wiring-bay.jpg`

## Phase 5 — cargo deck and cage

1. Deck sits on the rear third. **Four strap slots.** A 5 lb plate must not slide into the roll hoop.
2. Bend a simple hoop from 6 mm aluminum rod or tube. It is a **wire protector and lift handle**, not a FIA cage.
3. Headlight LEDs optional, on the 5 V rail with 220 Ω, independent of PWM.

Photo slot: `hardware/photos/00-hero-assembled.jpg`

## Phase 6 — glove

1. Sew or Velcro a **Nano + GY-521 + nRF24 adapter + 1S pack** onto the **back of the hand**, IMU **flat**, X axis pointing toward the fingers (see firmware `atan2(-ax, ...)`).
2. CAL button where the other hand can mash it.
3. Antenna not folded against a metal watch.

Photo slot: `hardware/photos/04-glove-controller.jpg`

## Phase 7 — polarity and first motion

1. Flash [`firmware/motor_bench/motor_bench.ino`](../firmware/motor_bench/motor_bench.ino). Wheels **off the ground**.
2. E-STOP closed. Serial `f` — all four wheels **forward**. Fix swapped leads now.
3. `s` to stop. Unplug USB. Flash [`firmware/truck_rx/truck_rx.ino`](../firmware/truck_rx/truck_rx.ino).
4. Flash [`firmware/glove_tx/glove_tx.ino`](../firmware/glove_tx/glove_tx.ino). Hold level, press CAL. LED on the glove goes solid when the truck **ACKs**.
5. First floor run: empty deck, spotter on E-STOP, then strap **5 lb** and repeat on flat ground.

Photo slots: `hardware/photos/07-hauling-5lb.jpg`, motion GIFs under `media/gifs/`.
