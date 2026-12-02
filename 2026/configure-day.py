import subprocess
import sys
from pathlib import Path

def configure_cmake(day_number: str) -> int:
  day_dir = Path(f"Day{day_number}")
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

if __name__ == "__main__":
  if len(sys.argv) != 2:
    print("usage: python setup_day.py <day number>")
    sys.exit(1)
  sys.exit(main(sys.argv[1]))