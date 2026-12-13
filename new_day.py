# Vibe coded this script as I got tired of adding the files manually

import argparse
from contextlib import ExitStack
from pathlib import Path


def insert_before(content: bytes, marker: str, entry: str) -> bytes:
    lines = content.splitlines(keepends=True)
    marker_bytes = marker.encode("utf-8")
    matches = [i for i, line in enumerate(lines) if line.rstrip(b"\r\n") == marker_bytes]
    if len(matches) != 1:
        raise ValueError(f"Expected exactly one insertion marker: {marker.strip()}")

    first_line = entry.splitlines()[0].strip().encode("utf-8")
    if any(line.strip() == first_line for line in lines):
        raise ValueError(f"Day is already registered: {entry.splitlines()[0].strip()}")

    index = matches[0]
    newline = b"\r\n" if lines[index].endswith(b"\r\n") else b"\n"
    entry_bytes = entry.encode("utf-8").replace(b"\n", newline)
    lines.insert(index, entry_bytes + newline)
    return b"".join(lines)


def create_day(root: Path, day: int) -> None:
    name = f"day{day:02d}"
    solver_class = f"Day{day:02d}Solver"
    day_dir = root / "src" / name
    input_path = root / "inputs" / f"{name}.txt"
    test_path = root / "tests" / f"{name}_tests.cpp"
    for path in (day_dir, input_path, test_path):
        if path.exists():
            raise FileExistsError(f"Already exists: {path.relative_to(root)}")

    guard = f"AOC2026_CPP_{name.upper()}_SOLVE_H"
    new_files = {
        day_dir / "solve.h": f"""\
#ifndef {guard}
#define {guard}

#include <string_view>

#include "common/solver.h"

namespace {name}
{{
    class {solver_class} : public Solver
    {{
    public:
        Solution part1(std::string_view input) override;
        Solution part2(std::string_view input) override;
    }};
}} // {name}

#endif // {guard}
""",
        day_dir / "solve.cpp": f"""\
#include "solve.h"

namespace {name}
{{
    Solver::Solution {solver_class}::part1(std::string_view input)
    {{
        return 0;
    }}

    Solver::Solution {solver_class}::part2(std::string_view input)
    {{
        return 0;
    }}
}}
""",
        input_path: "",
        test_path: f"""\
#include <gtest/gtest.h>
#include "{name}/solve.h"

TEST(Day{day:02d}, Part1Example)
{{
    // {name}::{solver_class} solver;
    // EXPECT_EQ(solver.part1(input), Solver::Solution{{expected}});
    GTEST_SKIP() << "Add the Part 1 example input and expected answer.";
}}

TEST(Day{day:02d}, Part2Example)
{{
    // {name}::{solver_class} solver;
    // EXPECT_EQ(solver.part2(input), Solver::Solution{{expected}});
    GTEST_SKIP() << "Add the Part 2 example input and expected answer.";
}}
""",
    }
    edits = {
        root / "CMakeLists.txt": [
            ("        # <<Add new day solvers above this line>>", f"        src/{name}/solve.cpp"),
            ("        # <<Add new day tests above this line>>", f"        tests/{name}_tests.cpp"),
        ],
        root / "src" / "main.cpp": [
            ("// <<Add new day includes above this line>>", f'#include "{name}/solve.h"'),
            ("    // <<Add new day solvers above this line>>", f"    solvers[{day}] = std::make_unique<{name}::{solver_class}>();"),
        ],
    }
    updates = {}
    for path, entries in edits.items():
        original = updated = path.read_bytes()
        for marker, entry in entries:
            updated = insert_before(updated, marker, entry)
        updates[path] = (original, updated)

    with ExitStack() as rollback:
        day_dir.mkdir()
        rollback.callback(day_dir.rmdir)
        for path, content in new_files.items():
            with path.open("x", encoding="utf-8") as file:
                rollback.callback(path.unlink)
                file.write(content)
        for path, (original, updated) in updates.items():
            with path.open("r+b") as file:
                rollback.callback(path.write_bytes, original)
                file.write(updated)
                file.truncate()
        rollback.pop_all()


def main() -> None:
    parser = argparse.ArgumentParser(description="Create and register a new Advent of Code day.")
    parser.add_argument("day", type=int, help="puzzle day number (1 to 99)")
    day = parser.parse_args().day
    if not 1 <= day <= 99:
        parser.error("day must be between 1 and 99")

    root = Path(__file__).resolve().parent
    # Serialize generators so they all read the latest registrations before editing.
    lock_path = root / ".new_day.lock"
    try:
        lock_path.touch(exist_ok=False)
        try:
            create_day(root, day)
        finally:
            lock_path.unlink()
    except (OSError, ValueError) as error:
        parser.exit(1, f"{parser.prog}: {error}\n")
    print(f"Created day {day:02d} and registered it with CMake and the executable.")


if __name__ == "__main__":
    main()
