from __future__ import annotations

import subprocess
from pathlib import Path


REPO_ROOT = Path(__file__).resolve().parent


def discover_python_commands(root: Path) -> list[list[str]]:
    benchmark = root / "python" / "benchmark.py"
    return [["python3", str(benchmark)]] if benchmark.exists() else []


def discover_node_commands(root: Path) -> list[list[str]]:
    js_dir = root / "javascript"
    benchmark = js_dir / "benchmark.js"
    return [["node", str(benchmark)]] if benchmark.exists() else []


def discover_c_command(root: Path) -> list[str] | None:
    candidate = root / "c" / "main"
    if candidate.exists() and candidate.is_file():
        return [str(candidate)]
    return None


def discover_cpp_command(root: Path) -> list[str] | None:
    candidate = root / "cpp" / "main"
    if candidate.exists() and candidate.is_file():
        return [str(candidate)]
    return None


def discover_java_command(root: Path) -> list[str] | None:
    main_class = root / "java" / "SortingBenchmark.class"
    if main_class.exists() and main_class.is_file():
        return ["java", "-cp", str(main_class.parent), "SortingBenchmark"]
    return None


def run_command(cmd: list[str]) -> int:
    print(f"=== Running: {' '.join(cmd)} ===")
    result = subprocess.run(cmd, check=False, cwd=REPO_ROOT)
    return result.returncode


def main() -> int:
    exit_codes: list[int] = []

    for cmd in discover_python_commands(REPO_ROOT):
        exit_codes.append(run_command(cmd))

    for cmd in discover_node_commands(REPO_ROOT):
        exit_codes.append(run_command(cmd))

    c_cmd = discover_c_command(REPO_ROOT)
    if c_cmd is None:
        print("=== skipped: c/main not compiled ===")
    else:
        exit_codes.append(run_command(c_cmd))

    cpp_cmd = discover_cpp_command(REPO_ROOT)
    if cpp_cmd is None:
        print("=== skipped: cpp/main not compiled ===")
    else:
        exit_codes.append(run_command(cpp_cmd))

    java_cmd = discover_java_command(REPO_ROOT)
    if java_cmd is None:
        print("=== skipped: java/SortingBenchmark.class not compiled ===")
    else:
        exit_codes.append(run_command(java_cmd))

    return 1 if any(code != 0 for code in exit_codes) else 0


if __name__ == "__main__":
    raise SystemExit(main())
