# Two Pass Assembler

A modular assembler written in ANSI C for an educational 10-bit instruction set. It translates assembly source into machine code, including macro expansion, symbol resolution, operand validation and external references.

Developed collaboratively for the System Programming Laboratory course at the Open University of Israel. Project grade: 95/100 (reported by the student).

## Features

- Macro preprocessing (`mcro` / `mcroend`)
- Two assembly passes for symbol collection, address resolution and instruction encoding
- 16 instruction definitions and immediate, direct, matrix and register addressing modes
- Data, string and matrix directives; entry and external symbols
- Custom base-4 object output using the alphabet `a`, `b`, `c`, `d`
- Diagnostics for invalid syntax, duplicate definitions and unresolved symbols

## Architecture

```mermaid
flowchart LR
    A[Assembly source .as] --> B[Macro preprocessor]
    B --> C[Expanded source .am]
    C --> D[First pass]
    D --> E[Second pass]
    D --> S[Symbol table]
    S --> E
    E --> F[Object .ob]
    E --> G[Entries .ent]
    E --> H[Externals .ext]
```

| Module | Responsibility |
| --- | --- |
| `main.c`, `assembler.c` | Command-line entry point and orchestration |
| `preassembler.c` | Macro collection and expansion |
| `first_pass.c` | Instruction validation, symbol collection and memory sizing |
| `second_pass.c` | Symbol resolution, encoding and output generation |
| `parser.c` | Parsing and string utilities |
| `symbol_table.c` | Symbol storage, lookup and relocation |

## Build and run

Requirements: GCC, GNU Make, and Python 3 for tests. The build was tested on Linux; Windows users can use WSL with these tools installed.

```sh
make
./assembler examples/valid/correct1
```

Pass filenames **without** the `.as` suffix. The assembler reads `<name>.as` and writes output alongside the input. `.am` is the expanded assembly source, `.ob` the machine code, `.ent` the entry list (when applicable), and `.ext` the external reference list (when applicable).

## Testing

```sh
make test
```

The regression suite assembles the five original valid examples in their original batch order and checks generated object, entry and external files against the original submitted reference artifacts. Three invalid examples must be rejected without generating final output. Temporary directories prevent test artifacts from polluting the repository. GitHub Actions is configured to run the build and regression suite on pushes and pull requests.

## Repository layout

```text
src/                 C implementation
include/             Header files
examples/valid/       Five valid input programs
examples/invalid/     Three invalid input programs
tests/expected/       Original reference outputs
tests/run_tests.py    Batch regression suite
Makefile             Build and test commands
.github/workflows/   Continuous integration configuration
```

## Known limitations

This repository preserves the original academic implementation. It is not a production assembler.

- Object outputs for `correct2`, `correct4` and `correct5` differ between individual and batch invocation. The original second-pass image buffers retain state across files; the regression suite verifies the original batch behavior, not independent correctness of the instruction encoding.
- The original CLI returns exit status 1 after processing arguments, even when assembly succeeds. Tests therefore inspect diagnostic messages and output files instead of assuming conventional shell exit codes.
- The sample suite is not exhaustive.

## Project attribution

Portfolio maintained by Eran Sherman. The original coursework was developed collaboratively; the collaborator’s name is omitted for privacy.

The original C implementation was retained, with personal identification numbers removed. Repository organization, build configuration, documentation and regression tests were added during portfolio preparation. No open-source license is asserted without the contributors' authorization.
