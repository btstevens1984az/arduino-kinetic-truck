# Arduino Kinetic Truck — agent notes

Educational DIY **hand-motion 4WD monster truck**. 12.8 V LiFePO4, four geared motors, dual BTS7960, nRF24L01+ glove.

## Non-negotiables

- 4WD tank mix. No 2WD TT-motor toy chassis as v1.
- Traction pack is **4S LiFePO4** in published docs. Arduino never sees pack voltage except via the A0 divider.
- nRF24 VCC is **3.3 V only**.
- Lost radio / bad CRC / open NC E-STOP → PWM 0. No latched stick.
- Payload story is **≥ 5 lb cargo**, not a child.
- Do not credit assistants in README, CONTRIBUTING, or git trailers.

## Docs to update together

Pins change → firmware headers, `docs/wiring.md`, `hardware/schematics/pin-map.txt`, README pin table.

Pack Ah / motor kg·cm / GVW change → `docs/BOM.md`, `docs/power.md`, `scripts/mass_budget.py`.
