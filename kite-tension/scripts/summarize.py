#!/usr/bin/env python3
"""Summarize Kite Tension newline-delimited JSON records from stdin."""
import json
import sys

for line_number, line in enumerate(sys.stdin, 1):
    try:
        record = json.loads(line)
        force = float(record["force_n"])
        peak = float(record["peak_n"])
        state = record["state"]
        if not (0 <= force <= 10000 and 0 <= peak <= 10000):
            raise ValueError("force outside documented sanity range")
        print(f"{line_number}: {state} live={force:.2f} N peak={peak:.2f} N")
    except (ValueError, KeyError, TypeError, json.JSONDecodeError) as exc:
        print(f"{line_number}: invalid record ({exc})", file=sys.stderr)
        sys.exit(2)
