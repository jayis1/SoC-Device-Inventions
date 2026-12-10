#!/usr/bin/env python3
"""Check required columns and unique BOM references without external packages."""
import csv
from pathlib import Path

path = Path(__file__).resolve().parents[1] / "hardware" / "BOM.csv"
with path.open(newline="", encoding="utf-8") as source:
    rows = list(csv.DictReader(source))
required = {"Reference", "Qty", "Description", "Package / notes"}
if not rows or set(rows[0]) != required:
    raise SystemExit("BOM headers or content invalid")
refs = [row["Reference"] for row in rows]
if len(refs) != len(set(refs)) or any(not row["Qty"].isdigit() or int(row["Qty"]) < 1 for row in rows):
    raise SystemExit("duplicate reference or invalid quantity")
print(f"BOM OK: {len(rows)} unique line items")
