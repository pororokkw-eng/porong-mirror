# Project Charter — `porong`

This charter defines the operating rules for this 5-year personal CS laboratory monorepo. Its purpose is to turn undergraduate coursework into durable, source-grounded systems knowledge and reproducible experiments.

## 1. Core Principles

1. **Primary Sources Only (No LLMs, No Translations)**
   - Read original English textbooks, RFCs, POSIX specifications, ISA manuals, and official documentation directly.
   - Do not use LLMs or translated summaries to draft notes, explain specifications, or generate code.
   - When stuck on a passage, quote the exact original sentence, record your current hypothesis, and resolve it later by cross-referencing another section or specification.

2. **Claims Require Sources; Code Requires Experiments**
   - Every note in `notes/` and `spec-reading/` must cite exact chapter, section, page, or RFC/POSIX clause numbers.
   - Every experiment in `src/` must link back to the note or specification section it verifies.

3. **Separate Reading from Writing**
   - On reading days, collect only definitions, assumptions, edge cases, and open questions.
   - Draft notes from memory at least one day later, then audit against the primary text.

## 2. Scope and Coursework Priority

Not all courses carry equal weight. Keep depth proportional to the long-term focus on **operating systems, algorithms, and security**:

- **Tier 1 (Full notes + `src/` implementation):** Data Structures, OOP (C++), Computer Architecture, Operating Systems, Computer Networks, Network Security.
- **Tier 2 (Principles and system boundaries):** Digital Logic, Software Design, Programming Languages, Algorithms, Database Design.
- **Tier 3 (Concise boundary memos only):** AI Intro, Machine Learning, Deep Learning, Image Processing (focus on computational complexity, memory layout, and system constraints).

## 3. Repository Discipline

- **Commit Pairing:** Any non-trivial commit under `src/` should reference the corresponding path in `notes/` or `spec-reading/` in its commit message.
- **Minimal Tooling Churn:** Refactor `build/` and `scripts/` at most once per quarter. Spend time reading and implementing, not tuning infrastructure.
- **Build Hygiene:** Keep all compiler outputs and disk images under `out/` (git-ignored).
- **Security Isolation:** Conduct all protocol parsing, fault injection, and security experiments strictly in local isolated environments (VMs, emulators, synthetic fixtures). Never target external systems.

## 4. Naming Conventions

- Course directories under `notes/` follow `<year>-<semester>_<kebab-case-topic>` (e.g., `2-1_logic-circuit`). Do not use colons or spaces.
- Specification notes under `spec-reading/` are organized by standard family (e.g., `posix/`, `rfc/`, `isa/`).
