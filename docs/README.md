# Project Porong

A 5-year personal CS laboratory monorepo centered on **kernels, system calls, algorithms, and security**.

`porong` serves simultaneously as:
1. A **coursework notebook** grounded in original English textbooks and primary specifications (`notes/`, `spec-reading/`).
2. A **reproducible lab** where the repository root acts as the build and test entry point for a custom mini-OS and system utilities (`src/`, `Makefile`).

## Design Rules

- **No LLMs, no translated summaries.** All notes and implementations are written from primary English sources.
- See [`docs/CHARTER.md`](docs/CHARTER.md) for full operating rules, coursework priorities, and security boundaries.

## Repository Layout

```text
.
├── Makefile            # Root entry point (includes build/linux.mk)
├── build/              # Platform build definitions (e.g., linux.mk)
├── docs/               # Charter, README, syllabus map, and templates
├── include/            # Shared C/C++ headers
├── notes/              # Coursework notes (<year>-<term>_<topic>)
├── scripts/            # Helper scripts for builds, checks, and logs
├── spec-reading/       # Primary spec reading logs (POSIX, RFC, ISA)
└── src/
    ├── kernel/         # Mini-OS kernel components (boot, mm, sched, syscall, fs, net)
    ├── modules/        # Standalone coursework labs (allocators, simulators, parsers)
    ├── tests/          # Unit and integration tests
    └── user/           # Minimal userspace library, shell, and utilities
```

Build artifacts are placed in `out/<os>-<arch>/` and excluded from version control.

## Quick Start

```bash
make all        # Prepare build output directory and compile targets
make tests      # Build and run test suites
make clean      # Clean all outputs
```

## Course Mapping

See `docs/syllabus-map.md` for the mapping between university courses and directories in `notes/`, `spec-reading/`, and `src/`.
