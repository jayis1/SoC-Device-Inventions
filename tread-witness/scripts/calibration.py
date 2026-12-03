#!/usr/bin/env python3
"""Compute and print linear two-point calibration coefficients for Tread Witness."""
import argparse


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("raw0", type=int, help="ADC count at first known depth")
    parser.add_argument("mm0", type=float, help="first known depth in mm")
    parser.add_argument("raw1", type=int, help="ADC count at second known depth")
    parser.add_argument("mm1", type=float, help="second known depth in mm")
    args = parser.parse_args()
    if not (0 <= args.raw0 <= 4095 and 0 <= args.raw1 <= 4095):
        parser.error("ADC counts must be in [0, 4095]")
    if not (0 <= args.mm0 <= 10 and 0 <= args.mm1 <= 10):
        parser.error("depths must be in [0, 10] mm")
    if args.raw0 == args.raw1 or args.mm0 == args.mm1:
        parser.error("both ADC and depth calibration endpoints must differ")
    slope = (args.mm1 - args.mm0) / (args.raw1 - args.raw0)
    intercept = args.mm0 - slope * args.raw0
    print(f"depth_mm = {slope:.9f} * raw_adc + {intercept:.9f}")
    print("Calibration is comparative; validate against an independent gauge.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
