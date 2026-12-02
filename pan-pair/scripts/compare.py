import argparse
import csv
import math

p = argparse.ArgumentParser(description='Summarize Pan Pair CSV captures')
p.add_argument('csv_file')
a = p.parse_args()
values = [[], []]
with open(a.csv_file, newline='', encoding='utf-8') as f:
    for row in csv.DictReader(f):
        for i, key in enumerate(('probe_a_c', 'probe_b_c')):
            try:
                value = float(row[key])
                if math.isfinite(value):
                    values[i].append(value)
            except (KeyError, ValueError):
                pass
for label, xs in zip(('A', 'B'), values):
    if xs:
        print(f'{label}: n={len(xs)} min={min(xs):.2f} C max={max(xs):.2f} C')
    else:
        print(f'{label}: no valid samples')
