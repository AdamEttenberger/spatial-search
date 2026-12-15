#!/usr/bin/env python3
"""Download a file from this repo's GitHub Pages site, if it exists.

Exit codes:
  0  file downloaded or doesn't exist yet (HTTP 404 -> first run)
  1  anything else (network error, 5xx, invalid JSON, ...)

Environment:
  GITHUB_REPOSITORY  set automatically by GitHub Actions ("owner/repo")
"""


import argparse
import json
import os
import sys
import time
import urllib.error
import urllib.request
from collections.abc import Mapping, Sequence
from pathlib import Path
from urllib.parse import quote, urlencode


def build_safe_url(base_url: str, path_segments: Sequence[str] = (), query: Mapping[str, object] | None = None) -> str:
  if any(s in ("", ".", "..") or "\\" in s for s in path_segments):
    raise ValueError("Invalid URL path segments")
  path = "/".join(quote(str(s), safe="") for s in path_segments)
  url = f"{base_url.rstrip('/')}/{path}" if path else base_url
  return f"{url}?{urlencode(query)}" if query else url


def pages_base_url():
  if url := os.environ.get("GITHUB_PAGES_URL"):
    return url.rstrip("/")
  repository = os.environ["GITHUB_REPOSITORY"].split("/")
  if len(repository) != 2 or not all(repository):
    raise ValueError("Invalid GITHUB_REPOSITORY")
  owner, repo = repository
  return f"https://{owner.lower()}.github.io/{repo}"


def fetch(filename, output):
  """Download `filename` from Pages to `output`. Returns True if saved."""
  # Cache-buster + no-cache header: Pages sits behind a CDN that can serve a
  # stale copy for several minutes after a deploy.
  url = build_safe_url(pages_base_url(), filename.strip("/").split("/"), {"cb": int(time.time())})
  request = urllib.request.Request(url, headers={"Cache-Control": "no-cache"})

  try:
    with urllib.request.urlopen(request, timeout=30) as response:
      data = response.read()
  except urllib.error.HTTPError as err:
    if err.code == 404:
      print(f"No existing {filename} on Pages (HTTP 404); starting fresh")
      return False
    raise

  json.loads(data)  # sanity check: must be valid JSON

  path = Path(output)
  path.parent.mkdir(parents=True, exist_ok=True)
  path.write_bytes(data)
  print(f"Fetched {url} -> {path}")
  return True


def main():
  parser = argparse.ArgumentParser(description=__doc__,
                                   formatter_class=argparse.RawDescriptionHelpFormatter)
  parser.add_argument("--benchmark-file", required=True, help="File name on the Pages site, e.g. benchmarks.json")
  parser.add_argument("--output", required=True, help="Where to save the downloaded file")
  args = parser.parse_args()

  try:
    fetch(args.benchmark_file, args.output)
  except Exception as exc:
    print(f"ERROR: could not fetch {args.benchmark_file} from Pages: {exc}", file=sys.stderr)
    sys.exit(1)


if __name__ == "__main__":
  main()
