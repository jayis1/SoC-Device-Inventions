#!/usr/bin/env python3
"""Summarize Seal Sweep CSV (tick,adc_raw,millivolts); no leak diagnosis."""
import argparse
import csv

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('csv_file')
a = p.parse_args()
values = []
with open(a.csv_file, newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream):
        raw = int(row['adc_raw'])
        if not 0 <= raw <= 4095:
            raise SystemExit('adc_raw outside 0..4095')
        values.append(raw)
if not values:
    raise SystemExit('no samples')
print(f'samples={len(values)} min={min(values)} max={max(values)} span={max(values)-min(values)}')
