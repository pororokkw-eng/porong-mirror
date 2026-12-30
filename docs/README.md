# Project Porong

A 5-year personal CS laboratory monorepo centered on **kernels, system calls, algorithms, and security**.

`porong` serves simultaneously as:
1. A **coursework notebook** grounded in original English textbooks and primary specifications (`notes/`, `spec-reading/`).
2. A **reproducible lab** where the repository root acts as the build and test entry point for a computer security test bed (`src/`, `Makefile`).

## Design Rules

- **No LLMs, no translated summaries.** All notes and implementations are written from primary English sources.
- See [`docs/CHARTER.md`](docs/CHARTER.md) for full operating rules, coursework priorities, and security boundaries.

## Repository Layout

```text
./
├── Makefile            # Root entry point (includes build/linux.mk).
├── build/              # Per-platform build definitions.
│   ├── linux.mk        # Makefile for Linux.
│   └── msvc.mk         # Makefile for MSVC.
├── boot/               # VM files.
├── docs/               # Charter, README, syllabus map, and templates.
│   ├── CHARTER.md
│   ├── README.md
│   ├── syllabus-map.md
│   └── templates/      # Template markdown files. (for notes, etc..)
├── files/              # Data files.
├── include/            # Shared C/C++ headers.
├── notes/              # Coursework notes (<year>-<term>_<topic>).
├── scripts/            # Helper scripts for builds, checks, and logs.
│   └── envsetuo.sh     # Initialize shell environment for the project.
├── spec-reading/       # Primary spec reading logs (POSIX, RFC, ISA).
└── src/
    ├── assignments/    # Assignments for regular semesters.
    ├── linux/          # Linux source code. Excluded from Git.
    ├── tests/          # Unit and integration tests.
    └── tools/          # Tools. (Refer to `src/tools/README.md` for details.)
```

Build artifacts are placed in `out/<os>-<arch>/` and excluded from version control.

## Quick Start

```bash
make all        # Prepare build output directory and compile targets.
make tests      # Build and run test suites.
make tools      # Build tool suites.
make clean      # Clean all outputs.
```

## Course Mapping

See `docs/syllabus-map.md` for the mapping between university courses and directories in `notes/`, `spec-reading/`, and `src/`.

