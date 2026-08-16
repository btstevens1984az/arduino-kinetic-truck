#!/usr/bin/env python3
"""Mass / energy sanity check for Arduino Kinetic Truck v1."""

CURB_G = {
    "aluminum_ladder_3mm": 720,
    "four_37mm_motors": 720,
    "four_130mm_wheels": 800,
    "four_shocks": 240,
    "lfp_12v8_10ah": 1400,
    "dual_bts7960": 180,
    "uno_radio_buck_wire": 280,
    "deck_cage_hardware": 360,
}

PAYLOAD_G = 2268  # 5.00 lb
WHEEL_R_M = 0.065
G = 9.81


def main() -> None:
    curb = sum(CURB_G.values())
    gvw = curb + PAYLOAD_G
    print("Arduino Kinetic Truck  mass budget  v1.0.0")
    for k, v in CURB_G.items():
        print(f"  {k:24s}  {v:5d} g")
    print(f"  {'CURB':24s}  {curb:5d} g  ({curb / 453.592:.2f} lb)")
    print(f"  {'payload_5lb':24s}  {PAYLOAD_G:5d} g")
    print(f"  {'GVW':24s}  {gvw:5d} g  ({gvw / 453.592:.2f} lb)")
    force_20deg = gvw / 1000.0 * G * (0.342 + 0.08)  # sin20 + mu
    t_nm = force_20deg * WHEEL_R_M
    print(f"  axle torque @ 20deg+roll  {t_nm:.2f} N·m  ({t_nm * 10.197:.1f} kg·cm)")
    print("  four motors @ 15 kg·cm stall each → 60 kg·cm class (use ≤50% in dirt)")
    print("  12.8 V 10 Ah → 128 Wh. Mixed yard 80 W ≈ 1.6 h theoretical; 45–90 min honest.")


if __name__ == "__main__":
    main()
