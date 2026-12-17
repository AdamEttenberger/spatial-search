#!/usr/bin/env python3
"""Generates an SVG graph image."""

import argparse
import json
from pathlib import Path

import matplotlib
# Must be set before importing pyplot, render image in memory.
matplotlib.use('Agg')
import matplotlib.pyplot as plt

def read_benchmark(filename):
  root = None
  with open(Path(filename), "r", encoding="utf-8") as f:
    root = json.load(f)
  return root

def make_graph(benchmark_fullname, benchmark_history, output):
  if not benchmark_history:
    return
  include_ips = benchmark_history[0].get("items_per_second")
  real_time = []
  cpu_time = []
  items_per_second = []
  for item in benchmark_history:
    real_time.append(item["real_time"])
    cpu_time.append(item["cpu_time"])
    if include_ips:
      items_per_second.append(item["items_per_second"])

  padding = 1.0
  rows = 1 if not items_per_second else 2
  fig, axs = plt.subplots(
    nrows=rows,
    ncols=1,
    figsize=(10, (5 * rows) + padding),
    layout="constrained",
    # fontsize=14,
    squeeze=False
  )
  fig.suptitle(benchmark_fullname, fontsize=14)
  axs[0, 0].set_title("Time & CPU")
  axs[0, 0].set_xlabel("CI Run")
  axs[0, 0].set_ylabel("Time (ns, lower is better)")
  axs[0, 0].plot(real_time, label="Time")
  axs[0, 0].plot(cpu_time, label="CPU")
  axs[0, 0].grid(True)
  axs[0, 0].legend()
  axs[0, 0].xaxis.get_major_locator().set_params(integer=True)
  axs[0, 0].ticklabel_format(style="plain", axis="y")
  if items_per_second:
    axs[1, 0].set_title("Throughput")
    axs[1, 0].set_xlabel("CI Run")
    axs[1, 0].set_ylabel("Query/s (higher is better)")
    axs[1, 0].plot(items_per_second, label="Items/s")
    axs[1, 0].grid(True)
    axs[1, 0].legend()
    axs[1, 0].xaxis.get_major_locator().set_params(integer=True)
    axs[1, 0].ticklabel_format(style="plain", axis="y")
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
    for benchmark_fullname, benchmark_history in platform_data.items():
      Path(base_path).mkdir(parents=True, exist_ok=True)
      algorithm_name, benchmark_name, total_points = benchmark_fullname.split("/")
      make_graph(benchmark_fullname, benchmark_history, Path(base_path, f"{algorithm_name}-{benchmark_name}-{total_points}.{args.format}"))


if __name__ == "__main__":
    main()
