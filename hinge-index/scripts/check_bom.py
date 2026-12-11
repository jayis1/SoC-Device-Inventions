#!/usr/bin/env python3
import csv
from pathlib import Path
p = Path(__file__).resolve().parents[1] / "hardware" / "BOM.csv"
with p.open(newline="", encoding="utf-8") as f:
    rows = list(csv.DictReader(f))
expected = {"Reference", "Manufacturer", "Part", "Qty", "Package / notes"}
if not rows or set(rows[0]) != expected:
    raise SystemExit("BOM header or rows invalid")
for i, row in enumerate(rows, 2):
    if not all(row.values()) or not row["Qty"].isdigit():
        raise SystemExit(f"invalid BOM row {i}")
print(f"BOM OK: {len(rows)} populated rows")
