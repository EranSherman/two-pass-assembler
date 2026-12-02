"""Check the original batch examples against the submitted reference outputs."""
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
EXPECTED = ROOT / "tests" / "expected"


def main():
    failures = []
    sources = sorted((ROOT / "examples" / "valid").glob("*.as")) + sorted(
        (ROOT / "examples" / "invalid").glob("*.as")
    )
    with tempfile.TemporaryDirectory(prefix="assembler-tests-") as directory:
        work = Path(directory)
        for source in sources:
            shutil.copyfile(source, work / source.name)
        result = subprocess.run(
            [str(ROOT / "assembler"), *(source.stem for source in sources)],
            cwd=work, capture_output=True, text=True, timeout=10,
        )
        # The original CLI returns 1 after processing its arguments. Check
        # its diagnostic messages and generated files as well as this status.
        if result.returncode != 1:
            print(f"Unexpected exit status: {result.returncode}")
            return 1
        for source in sources:
            problems = []
            if source.parent.name == "valid":
                if f"Assembly completed successfully for '{source.name}'" not in result.stdout:
                    problems.append("Missing success message")
                for suffix in (".ob", ".ent", ".ext"):
                    name = source.stem + suffix
                    actual, expected = work / name, EXPECTED / name
                    if actual.exists() != expected.exists():
                        problems.append(f"Unexpected presence or absence of {name}")
                    elif expected.exists() and actual.read_bytes() != expected.read_bytes():
                        problems.append(f"Reference output differs: {name}")
            else:
                if f"Assembly FAILED for '{source.name}'" not in result.stdout:
                    problems.append("Missing failure message")
                for suffix in (".ob", ".ent", ".ext"):
                    if (work / (source.stem + suffix)).exists():
                        problems.append(f"Invalid input generated {suffix} output")
            if problems:
                failures.append(source.name)
                print(f"FAIL {source.name}: {'; '.join(problems)}")
            else:
                print(f"PASS {source.name}")
    print(f"\n{len(sources) - len(failures)}/{len(sources)} cases passed.")
    return bool(failures)


if __name__ == "__main__":
    raise SystemExit(main())
