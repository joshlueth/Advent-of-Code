import argparse
import shutil
import subprocess
import sys
from pathlib import Path
import re

def copyPreviousDay(day: int) -> int:
  src = Path(f"Day0")
  dst = Path(f"Day{day}")
  if not src.is_dir():
    print(f"{src} not found")
    return 1

  # (source name, destination name, rename "DayN" inside the file?)
  files = [
    ("CMakeLists.txt", "CMakeLists.txt", False),
    (f"Day0.cpp", f"Day{day}.cpp", True),
    (f"Day0.hpp", f"Day{day}.hpp", True),
  ]

  # Matches Day2 / DAY2 / day2, but not Day20 or Day12
  pattern = re.compile(rf"(?<![A-Za-z0-9])(day|Day|DAY)0(?![0-9])")

  dst.mkdir(exist_ok=True)
  for src_name, dst_name, rename_contents in files:
    src_file = src / src_name
    dst_file = dst / dst_name
    if not src_file.exists():
      print(f"{src_file} not found, skipping")
      continue
    if dst_file.exists():
      print(f"skipping {dst_file} (already exists)")
      continue

    if rename_contents:
      text = src_file.read_text()
      text = pattern.sub(lambda m: f"{m.group(1)}{day}", text)
      dst_file.write_text(text)
    else:
      shutil.copy2(src_file, dst_file)
    print(f"copied {src_file} -> {dst_file}")

  # create sample.txt
  open(dst / "sample.txt", "w").close()
  return 0


def configure_cmake(day: int) -> int:
  day_dir = Path(f"Day{day}")
  if not (day_dir / "CMakeLists.txt").exists():
    print(f"{day_dir / 'CMakeLists.txt'} not found")
    return 1

  cmd = [
    "cmake",
    "-G", "MinGW Makefiles",
    "-DCMAKE_MAKE_PROGRAM=make",
    "-S", str(day_dir),
    "-B", str(day_dir / "build"),
  ]
  return subprocess.run(cmd).returncode


def parseArguments(argv: list[str]) -> argparse.Namespace:
  parser = argparse.ArgumentParser(description="Set up an Advent of Code day")
  parser.add_argument("day", type=int, help="day number, e.g. 3")
  parser.add_argument("actions", nargs="+", choices=["copy", "cmake"],
            help="what to do: copy (from previous day), cmake (configure)")
  args = parser.parse_args(argv)
  if not 1 <= args.day <= 25:
    parser.error("day must be between 1 and 25")
  return args


if __name__ == "__main__":
  args = parseArguments(sys.argv[1:])
  if "copy" in args.actions:
    if copyPreviousDay(args.day) != 0:
      sys.exit(1)
  if "cmake" in args.actions:
    sys.exit(configure_cmake(args.day))