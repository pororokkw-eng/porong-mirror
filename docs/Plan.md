# Syllabus: Winter Break Systems & Meta-Lab Intensive (MIT OCW-Centered)

* **Course / Lab Code:** META-CS-W27 (9-Week Intensive)
* **Term:** Winter Break, 2026–2027 (2026-12-28 to 2027-02-26)
* **Primary Medium:** MIT OpenCourseWare / MIT YouTube Public Lectures
* **Secondary References:** *C Programming: A Modern Approach* (K. N. King), *Modern C* (Jens Gustedt), *CS:APP* (Bryant & O'Hallaron), POSIX `man` pages (Sections 2 & 3)
* **Host Environment:** Galaxy Book6 Ultra, Ubuntu 26.04 LTS, `gnome-terminal`, `vim` (existing config + 8-space C tabs), `ASan`/`UBSan` default + milestone `Valgrind` cross-checks
* **Long-Term Meta Scope:** Algorithms, Security, and Operating Systems (QEMU-first substrate with eventual bare-metal/isolation milestones)

---

## Course Overview & Learning Outcomes

This syllabus structures a 9-week, no-LLM winter intensive anchored by MIT public lectures. Each week maps lecture concepts onto pure C11 implementations, ownership-explicit data structures, system-call observation, assembly/memory verification, and disciplined source reading.

By the end of the term, students will be able to:

1. Build, inspect, and debug C11/POSIX programs using `gcc`, `Makefile` sanitizer targets, `gdb` memory/watchpoint commands, and `Valgrind`.
2. Implement core containers (`Vec`, singly/doubly linked lists, hash tables, BSTs) with explicit pointer ownership and zero leaks.
3. Construct a minimal POSIX shell (`mysh`) supporting execution, redirection, pipelines, and signal handling while inspecting syscalls via `strace`.
4. Read unfamiliar C codebases with `ctags` and correlate source constructs with x86-64 disassembly and stack frames.
5. Prepare a documented repository (`v1.0-winter-2027`) feeding Year 2 coursework and the multi-year Algorithms/Security/OS meta-project.

---

## Weekly Schedule & Session Titles

### Session 1 (Week 1: 2026-12-28 ~ 2027-01-01) — MIT Missing Semester of Your CS Education (Books: Modern C: Ch. 1–2; King: Ch. 2, 4, 15)

* **Focus:** Toolchain restoration, kernel-style C formatting (8-space tabs), compilation pipeline (`-E`, `-S`, `-c`, link), and `gdb` state tracking (`x/16gx`, `watch`, `rwatch`, `bt full`).
* **Deliverables:** Initialized `winter-cs/` repo, shared `Makefile` (`asan`, `debug`, `valgrind`), `.vimrc` C filetype rule, and `notes/reading.md` Week 1 log. *(Adjusted around New Year's Day.)*

### Session 2 (Week 2: 2027-01-04 ~ 2027-01-08) — MIT 6.172 Performance Engineering of Software Systems (Books: King: Ch. 11–13, 16–17, 20; Modern C: Ch. 5–7)

* **Focus:** Pointer arithmetic, `const` qualifiers, struct padding/alignment (`sizeof`, `offsetof`), `uint32_t` bitwise operations, and UB-aware string routines (`my_strlen`, `my_strcmp`, `my_strdup`).
* **Deliverables:** Bit-manipulation utilities and `my_*` string suite passing both `make asan` and `make valgrind`.

### Session 3 (Week 3: 2027-01-11 ~ 2027-01-15) — MIT 6.006 Introduction to Algorithms (Books: King: Ch. 17; Modern C: Ch. 6–8)

* **Focus:** Dynamic arrays (`Vec` with safe `realloc` growth), singly/doubly linked lists, list reversal, and explicit ownership/lifetime contracts in headers.
* **Deliverables:** `tests/test_ds1.c` passing `ASan`/`UBSan` and `Valgrind` with 0 leaks.

### Session 4 (Week 4: 2027-01-18 ~ 2027-01-22) — MIT 6.006 Introduction to Algorithms (Books: King: Ch. 17, 22; Modern C: Ch. 8–9)

* **Focus:** FNV-1a chained hash tables with load-factor resizing, binary search trees (insert, search, inorder traversal, 0/1/2-child delete, post-order teardown).
* **Deliverables:** 10,000-operation stress test passing `make valgrind` (0 errors, 0 bytes lost).

### Session 5 (Week 5: 2027-01-25 ~ 2027-01-29) — MIT 6.S081 / 6.828 Operating System Engineering (Books: POSIX man 2/3: fork, execvp, waitpid, getline; King: Ch. 13, 18)

* **Focus:** Minimal shell (`mysh`) Phase 1: REPL, EOF handling, tokenization, built-ins (`cd`, `exit`, `pwd`), edge-case hardening, and `strace -f` syscall inspection.
* **Deliverables:** Working `mysh` baseline with no zombie processes or `ASan`/`UBSan` faults.

### Session 6 (Week 6: 2027-02-01 ~ 2027-02-05) — MIT 6.858 Computer Systems Security (Books: POSIX man 2: open, dup2, close, sigaction; Modern C: Ch. 10–12)

* **Focus:** Minimal shell (`mysh`) Phase 2: `<`, `>`, `>>` redirection, single and multi-stage pipelines, closing unused file descriptors, `SIGINT` handling, and boundary/security hygiene.
* **Deliverables:** Pipeline-capable `mysh`, `Valgrind` verification, and `mysh/README.md`.

### Session 7 (Week 7: 2027-02-08 ~ 2027-02-12) — MIT 6.S081 Operating System Engineering (Books: xv6 / kilo / GNU Coreutils Source; King: Ch. 15, 19)

* **Focus:** Source reading with `ctags -R .` and `vim` navigation (`Ctrl-]`, `Ctrl-t`), extracting error-handling and cleanup idioms, and refactoring Weeks 3–6 code.
* **Deliverables:** Code-reading notes and refactored modules committed. *(Flexibly paced around Lunar New Year.)*

### Session 8 (Week 8: 2027-02-15 ~ 2027-02-19) — MIT 6.172 Performance Engineering of Software Systems (Books: CS:APP: Ch. 1–3)

* **Focus:** Number representations, two's complement, IEEE 754 overview, x86-64 registers, calling conventions, stack frames, and correlating `gcc -O1 -S` / `objdump -d` with `gdb` (`layout asm`, `info registers`, `stepi`).
* **Deliverables:** Annotated assembly/stack comparison notes for representative C functions.

### Session 9 (Week 9: 2027-02-22 ~ 2027-02-26) — MIT Missing Semester of Your CS Education (Books: Modern C: Ch. 13–15; Meta Lab Docs)

* **Focus:** Zero-warning audit (`-Wall -Wextra -Werror`), top-5 bug postmortems (cause, trace, fix), repository `README.md`, C `Vec` to C++ (RAII, references, `std::vector`) bridge notes, and Year 2 / Meta-lab handoff.
* **Deliverables:** Final repository state tagged `v1.0-winter-2027`.

---

## Policies, Cadence & Assessment

* **Daily Rhythm (Weekdays, ~3.5–4h):** 45m lecture/reading notes -> 2h 15m `vim` implementation & `make asan` -> 30–45m `gdb` tracing, Git commit, and `notes/reading.md` entry. Weekends serve as buffer days.
* **No-LLM & Source Rules:** Primary lookup via `man` pages; secondary lookup via official specs and primary Q&A threads; minimum 30-minute direct inspection (`gdb`, `strace`, `printf`) before escalating.
* **Grading / Completion Criteria:**
  * *Toolchain & Hygiene (20%):* Reproducible `Makefile`, zero `-Werror` warnings, consistent 8-space C tabs.
  * *Containers & Memory Safety (30%):* `Vec`, lists, hash table, and BST passing `ASan`/`UBSan` and `Valgrind`.
  * *Systems & Security (`mysh` + `strace`) (25%):* Process lifecycle, descriptors, signals, and edge-case checks.
  * *Reading, Assembly & Postmortems (25%):* Code-reading log, *CSAPP* Ch. 1–3 disassembly notes, 5 bug write-ups, and `v1.0-winter-2027` tag.
