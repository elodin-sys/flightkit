#!/usr/bin/env python3
"""Verify that the latest SITL run detumbled successfully."""

from __future__ import annotations

import csv
import sys
from pathlib import Path

import matplotlib.pyplot as plt


REPO_ROOT = Path(__file__).resolve().parent.parent
CSV_PATH = REPO_ROOT / "detumble_run.csv"
PLOT_PATH = REPO_ROOT / "rate_vs_time.png"


def main() -> int:
    if not CSV_PATH.exists():
        print(f"Missing {CSV_PATH}. Run the SITL simulation first.", file=sys.stderr)
        return 1

    with CSV_PATH.open(newline="") as handle:
        rows = list(csv.DictReader(handle))

    if len(rows) < 2:
        print(f"Not enough rows in {CSV_PATH}", file=sys.stderr)
        return 1

    times = [float(row["t"]) for row in rows]
    rates = [float(row["rate_dps"]) for row in rows]
    tail_count = max(1, int(len(rates) * 0.05))
    final_mean = sum(rates[-tail_count:]) / tail_count
    initial = rates[0]
    minimum = min(rates)

    plt.figure(figsize=(8, 4))
    plt.plot(times, rates)
    plt.xlabel("Time (s)")
    plt.ylabel("Body rate norm (deg/s)")
    plt.title("Flightkit x Elodin CubeSat Detumble")
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(PLOT_PATH)

    print(f"Rows: {len(rows)}")
    print(f"Initial body rate: {initial:.3f} deg/s")
    print(f"Minimum body rate: {minimum:.3f} deg/s")
    print(f"Final 5% mean body rate: {final_mean:.3f} deg/s")
    print(f"Plot: {PLOT_PATH}")

    if final_mean < 1.0:
        print("PASS: CubeSat detumbled below 1 deg/s.")
        return 0

    print("FAIL: CubeSat did not detumble below 1 deg/s.", file=sys.stderr)
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
