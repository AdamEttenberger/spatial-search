#!/usr/bin/env python3
"""Generates an SVG graph image."""

import argparse
from datetime import datetime
import json
from collections import defaultdict
from pathlib import Path

import matplotlib
# Must be set before importing pyplot, render image in memory.
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np

def read_benchmark(filename):
  root = None
  with open(Path(filename), "r", encoding="utf-8") as f:
    root = json.load(f)
  return root

def make_graph(title, algorithms, output):
  dates = sorted({
    item["date"]
    for history in algorithms.values()
    for item in history
  })
  if not dates:
    return
  max_date = dates[-1]
  by_date = {
    name: {item["date"]: item for item in history}
    for name, history in algorithms.items()
  }
  panels = [
    ("Time (ns, lower is better) x CI Runs ", "real_time"),
    ("CPU (ns, lower is better) x CI Runs", "cpu_time"),
  ]
  if any(item.get("items_per_second") for history in algorithms.values() for item in history):
    panels.append(("Throughput (query/s, higher is better) x CI Runs", "items_per_second"))

  padding = 1.0
  rows = len(panels)
  fig, axs = plt.subplots(
    nrows=rows,
    ncols=1,
    figsize=(10, (5 * rows) + padding),
    layout="constrained",
    # fontsize=14,
    squeeze=False
  )
  fig.suptitle(title, fontsize=14, y=0.99)
  fig.text(0.98, 0.99, datetime.fromisoformat(max_date).strftime("%Y-%m-%d %H:%M:%S UTC"), ha="right", va="top")
  fig.subplots_adjust(top=0.86)
  for ax, (panel_title, key) in zip(axs[:, 0], panels):
    ax.set_title(panel_title)
    for algorithm_name, history in by_date.items():
      ax.plot([history.get(date, {}).get(key, np.nan) for date in dates], label=algorithm_name)
    ax.grid(True)
    ax.legend()
    ax.xaxis.get_major_locator().set_params(integer=True)
    ax.set_yscale("log")
  plt.tight_layout()
  plt.savefig(output, dpi=150, bbox_inches="tight")


def main():
  parser = argparse.ArgumentParser(description=__doc__,
                                    formatter_class=argparse.RawDescriptionHelpFormatter)
  parser.add_argument("--benchmark-file", help="File name on the Pages site, e.g. benchmarks.json")
  parser.add_argument("--output-dir", required=True, help="Where to save the image file(s)")
  parser.add_argument("--format", choices=["png", "svg"], default="png", help="Output format (default: %(default)s)")
  args = parser.parse_args()
  platforms = read_benchmark(args.benchmark_file)
  for platform_name, platform_data in platforms.items():
    base_path = Path(args.output_dir, platform_name)
    Path(base_path).mkdir(parents=True, exist_ok=True)
    groups = defaultdict(dict)
    for benchmark_fullname, benchmark_history in platform_data.items():
      algorithm_name, benchmark_name, total_points = benchmark_fullname.split("/")
      groups[(benchmark_name, total_points)][algorithm_name] = benchmark_history
    for (benchmark_name, total_points), algorithms in groups.items():
      make_graph(f"{benchmark_name}/{total_points}", algorithms, Path(base_path, f"{benchmark_name}-{total_points}.{args.format}"))


if __name__ == "__main__":
    main()
