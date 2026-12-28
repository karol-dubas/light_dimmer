"""Render WireViz YAML schematics using the local .venv portable Graphviz."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
DEFAULT_SRC_DIR = REPO_ROOT / "docs" / "wiring" / "src"
DEFAULT_OUT_DIR = REPO_ROOT / "docs" / "wiring" / "rendered"
LOCAL_GRAPHVIZ_BIN = REPO_ROOT / ".venv" / "graphviz" / "bin"


def build_env() -> dict[str, str]:
    env = os.environ.copy()
    if LOCAL_GRAPHVIZ_BIN.is_dir():
        env["PATH"] = f"{LOCAL_GRAPHVIZ_BIN}{os.pathsep}{env.get('PATH', '')}"
    return env


def find_wireviz_exe() -> Path:
    scripts_dir = Path(sys.executable).resolve().parent
    exe_name = "wireviz.exe" if os.name == "nt" else "wireviz"
    candidate = scripts_dir / exe_name
    if not candidate.is_file():
        raise FileNotFoundError(
            f"wireviz executable not found at {candidate}. Run 'uv sync' first."
        )
    return candidate


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Render WireViz YAML files to SVG/PNG/BOM using the local .venv and portable Graphviz."
    )
    parser.add_argument(
        "inputs",
        nargs="*",
        type=Path,
        default=None,
        help="Paths to WireViz YAML input files (default: all docs/wiring/src/*.yml sorted).",
    )
    parser.add_argument(
        "-f",
        "--format",
        default="pt",
        help="WireViz output format characters: g (GV), h (HTML), p (PNG), s (SVG), t (TSV). Default: pt.",
    )
    parser.add_argument(
        "-o",
        "--output-dir",
        type=Path,
        default=DEFAULT_OUT_DIR,
        help="Output directory (default: docs/wiring/rendered).",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="Validate YAML parsing and rendering into the requested output directory without skipping Graphviz.",
    )
    return parser.parse_args()


def main() -> int:
    args = parse_args()
    inputs = args.inputs if args.inputs else sorted(DEFAULT_SRC_DIR.glob("*.yml"))
    if not inputs:
        print(f"Error: no *.yml files found in {DEFAULT_SRC_DIR}", file=sys.stderr)
        return 1

    if not LOCAL_GRAPHVIZ_BIN.is_dir():
        print(
            f"Warning: local Graphviz not found at {LOCAL_GRAPHVIZ_BIN}; falling back to system PATH.",
            file=sys.stderr,
        )

    output_dir = args.output_dir.resolve()
    output_dir.mkdir(parents=True, exist_ok=True)

    wireviz_exe = find_wireviz_exe()
    exit_code = 0
    for raw_path in inputs:
        input_path = raw_path.resolve()
        if not input_path.is_file():
            print(f"Error: input file not found: {input_path}", file=sys.stderr)
            exit_code = 1
            continue

        cmd = [str(wireviz_exe), "-f", args.format, "-o", str(output_dir), str(input_path)]
        result = subprocess.run(cmd, env=build_env(), check=False)
        if result.returncode != 0:
            exit_code = result.returncode

    return exit_code


if __name__ == "__main__":
    raise SystemExit(main())
