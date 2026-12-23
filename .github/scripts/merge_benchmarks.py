#!/usr/bin/env python3
"""Merge the benchmark JSON currently on GitHub Pages with this run's results."""

import argparse
import json
from pathlib import Path
from typing import Final

MAX_HISTORY: Final[int] = 32

# "benchmark-${{ matrix.preset }}": {
#   "${{ AlgorithmName }}/${{ BenchmarkName }}/${{ TotalPoints }}": [
#     {
#       "date": "2026-12-15T03:15:06+00:00",
#       "num_cpus": 2,
#       "mhz_per_cpu": 3694,
#       "real_time": 1.0659948659762384e+05,
#       "cpu_time": 1.0652207630216268e+05,
#       "time_unit": "ns",
#       "items_per_second": 9.3877253872087495e+03
#     },
#     "...": { ... }
#   ]
# }
_result = None


def TEMP_normalize_benchmark_name(name: str) -> str:
  """Remove the trailing 'Algorithm' suffix from benchmark names."""
  return name.replace("Algorithm/", "/", 1).removesuffix("Algorithm")


def TEMP_normalize_cached_benchmark_names():
  global _result
  for platform in _result.values():
    for name in list(platform):
      normalized = TEMP_normalize_benchmark_name(name)
      if normalized != name:
        platform.setdefault(normalized, []).extend(platform.pop(name))


def read_benchmark_file(filename):
  """Load the file previously published to GitHub Pages (it may not exist)."""
  global _result
  path = Path(filename)
  if not path.is_file():
    print(f"No existing Pages file at {path}; starting fresh")
    _result = {}
    return
  with path.open(encoding="utf-8") as f:
    _result = json.load(f)
  TEMP_normalize_cached_benchmark_names()
  print(f"Loaded existing Pages file: {path}")


def read_artifacts(directory):
  """Load every benchmark-*.json under `directory` (artifacts are in sub-directories)."""
  global _result
  root = Path(directory)
  for path in sorted(root.rglob("benchmark-*.json")):
    if not path.is_file():
      continue
    with path.open(encoding="utf-8") as f:
      platform = _result.setdefault(Path(path).stem, {})
      parse_google_benchmark(platform, json.load(f))


def parse_google_benchmark(platform: dict[str, list[dict]], data):
  if data["context"].get("cpu_scaling_enabled"):
    return
  for item in data["benchmarks"]:
    item["name"] = TEMP_normalize_benchmark_name(item["name"])
    history: dict[str, list[dict]] = platform.setdefault(item["name"], [])
    context = data.get("context")
    if context is None or not all(k in context for k in ("date", "num_cpus", "mhz_per_cpu")):
       print("Error: missing required context key", file=sys.stderr)
       continue
    if not all(k in item for k in ("real_time", "cpu_time", "time_unit")):
       print("Error: missing required benchmark key", file=sys.stderr)
       continue
    history.append({
      "date": context["date"],
      "num_cpus": context["num_cpus"],
      "mhz_per_cpu": context["mhz_per_cpu"],
      "real_time": item["real_time"],
      "cpu_time": item["cpu_time"],
      "time_unit": item["time_unit"],
      "items_per_second": item.get("items_per_second"), # Not all tests export this
    })
    del history[:max(0, len(history) - MAX_HISTORY)]


def write_output(filename):
  """Write the processed result to `filename`."""
  path = Path(filename)
  path.parent.mkdir(parents=True, exist_ok=True)
  with path.open("w", encoding="utf-8") as f:
      json.dump(_result, f, indent=2)
  print(f"Wrote {path}")


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--benchmark-file", required=True,
                      help="Local copy of the JSON hosted on GitHub Pages (may not exist)")
  parser.add_argument("--artifacts-dir", required=True,
                      help="Directory containing downloaded workflow artifacts")
  parser.add_argument("--output", required=True,
                      help="Path of the JSON file to publish")
  args = parser.parse_args()
  read_benchmark_file(args.benchmark_file)
  read_artifacts(args.artifacts_dir)
  write_output(args.output)


if __name__ == "__main__":
    main()
