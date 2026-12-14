#!/usr/bin/env python3
"""Plot CSV columns against the thread count, e.g. a `hpnc stream --threads` sweep.

    build/omp/hpnc stream --threads 1,2,4,8 > stream.csv
    python3 scripts/plot_scaling.py stream.csv -o stream.png

Each input file needs a `threads` column with positive, strictly increasing
counts; --y picks the columns to plot (default copy_gbs,triad_gbs). Several
files (e.g. two machines) go on one figure, labelled by file name. --ideal adds
the perfect strong-scaling line through each series' first point (value times
threads / first threads), for speedup or bandwidth that should grow linearly.
Needs Python 3 with matplotlib.
"""
import argparse
import csv
import os
import sys

import matplotlib

matplotlib.use("Agg")  # write files only, no display needed
import matplotlib.pyplot as plt  # noqa: E402


def read_series(path, columns):
    """Returns (threads, {column: values}) from one CSV file; exits on bad input."""
    with open(path, newline="") as f:
        rows = list(csv.DictReader(f))
    if not rows:
        sys.exit(f"{path}: no data rows")
    missing = [c for c in ["threads"] + columns if c not in rows[0]]
    if missing:
        sys.exit(f"{path}: missing column(s) {', '.join(missing)}; have {', '.join(rows[0])}")
    try:
        threads = [int(r["threads"]) for r in rows]
        values = {c: [float(r[c]) for r in rows] for c in columns}
    except ValueError as e:
        sys.exit(f"{path}: {e}")
    if threads[0] < 1 or any(b <= a for a, b in zip(threads, threads[1:])):
        sys.exit(f"{path}: threads must be positive and strictly increasing, got {threads}")
    return threads, values


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("files", nargs="+", help="CSV files with a threads column")
    p.add_argument("-o", "--output", required=True, help="output image (.png, .pdf, .svg)")
    p.add_argument("--y", default="copy_gbs,triad_gbs", help="comma-separated columns to plot")
    p.add_argument("--ylabel", default="bandwidth (GB/s)")
    p.add_argument("--title", default=None)
    p.add_argument("--ideal", action="store_true", help="add perfect-scaling reference lines")
    args = p.parse_args(argv)
    columns = [c for c in args.y.split(",") if c]
    if not columns:
        sys.exit("--y: no columns given")

    fig, ax = plt.subplots(figsize=(6, 4))
    all_threads = set()
    for path in args.files:
        threads, values = read_series(path, columns)
        all_threads.update(threads)
        stem = os.path.splitext(os.path.basename(path))[0]
        for c in columns:
            label = c if len(args.files) == 1 else f"{stem}: {c}"
            (line,) = ax.plot(threads, values[c], marker="o", label=label)
            if args.ideal:
                ideal = [values[c][0] * t / threads[0] for t in threads]
                ax.plot(threads, ideal, linestyle="--", color=line.get_color(), alpha=0.5)
    ax.set_xscale("log", base=2)
    ticks = sorted(all_threads)
    ax.set_xticks(ticks)
    ax.set_xticklabels([str(t) for t in ticks])
    ax.set_xlabel("threads")
    ax.set_ylabel(args.ylabel)
    ax.set_ylim(bottom=0)
    if args.title:
        ax.set_title(args.title)
    if args.ideal:
        ax.plot([], [], linestyle="--", color="gray", label="perfect scaling")
    ax.grid(True, alpha=0.3)
    ax.legend()
    fig.tight_layout()
    fig.savefig(args.output, dpi=150)
    print(f"wrote {args.output}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
