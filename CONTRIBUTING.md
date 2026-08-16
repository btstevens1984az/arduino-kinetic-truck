# Contributing

Thanks for helping improve **Arduino Kinetic Truck**, an open-source **educational** 4WD hand-motion monster truck.

Maintainers: [btstevens1984az](https://github.com/btstevens1984az) and whoever they add.

## Ground rules

1. **No vehicle or toy-safety claims.** Do not describe this as street-legal, FMVSS, CE toy, or a ride-on for children.
2. **Keep the failsafe.** Lost radio, bad CRC, or open E-STOP must command zero PWM. Do not latch the last stick.
3. **Do not shrink the drivetrain** to L298N + TT motors in a PR that still says “5 lb haul.”
4. **nRF24 stays on 3.3 V.** Examples that feed 5 V VCC will be rejected.
5. Be kind. This is a workshop robot, not a product launch.

## How to work

1. Open an Issue first for pin changes or anything safety-related (`SAFETY:` prefix).
2. Fork and branch (`fix/failsafe-ms`, `docs/xt60-polarity`).
3. Match sketch style: constants at the top, Serial 115200 CSV.
4. Update `firmware/CHANGELOG.md` and pin tables if hardware meaning changes.
5. Open a Pull Request against `main` with **why** and **how you tested** (even if only `motor_bench` on stands).

## Firmware style

- Arduino C++ for Uno + Nano in Arduino IDE 2.x.
- Extra library allowed: **RF24 (TMRh20)** only for v1.
- Keep `FIRMWARE_VERSION` in sync with the changelog and git tags.

## Hardware / media

Photos and GIFs use filenames in [docs/photo-video-checklist.md](docs/photo-video-checklist.md). Caption honestly if a still is a design render vs a garage photo.

## Licensing

Contributions under the MIT License. Do not drop in GPL motor stacks without a discussion.
