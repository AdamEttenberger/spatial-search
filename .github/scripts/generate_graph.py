#!/usr/bin/env python3
"""Generates an SVG graph image."""

import argparse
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
  dates = sorted({item["date"] for history in algorithms.values() for item in history})
  if not dates:
    return
  by_date = {name: {item["date"]: item for item in history} for name, history in algorithms.items()}
  panels = [
    ("Time", "Time (ns, lower is better)", "real_time"),
    ("CPU", "CPU (ns, lower is better)", "cpu_time"),
  ]
  if any(item.get("items_per_second") for history in algorithms.values() for item in history):
    panels.append(("Throughput", "Query/s (higher is better)", "items_per_second"))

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
  fig.suptitle(title, fontsize=14)
  for ax, (panel_title, ylabel, key) in zip(axs[:, 0], panels):
    ax.set_title(panel_title)
    ax.set_xlabel("CI Run")
    ax.set_ylabel(ylabel)
    for algorithm_name in algorithms:
      ax.plot([by_date[algorithm_name].get(date, {}).get(key, np.nan) for date in dates], label=algorithm_name)
    ax.grid(True)
    ax.legend()
    ax.xaxis.get_major_locator().set_params(integer=True)
    ax.ticklabel_format(style="plain", axis="y")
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
