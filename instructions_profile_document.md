# Profile Document — IMPLEMENTATION

This file is the `profile-document` for the IMPLEMENTATION: the software that is the
expected output object of the flow. It tells phase 01 what requirements the specification
must express and what constraints the result must meet, and tells phase 03 how the
IMPLEMENTATION must be built, packed and delivered. It is copied to phases 01, 02, 03 and
04 as a read-only process input: it is not part of the specification package and it carries
no original code, identifiers, data or materials.

This is one of the two project-documents; its counterpart is the `quarantine-document`.
The portable process text — the four phase files, the coordinator instructions and the
progress protocol — carries no project-specific detail, no owner choice and no in-flight
decision. Everything of that kind lives here and in the `quarantine-document`, and nowhere
else. The owner keeps this file current and verifies it; rounds read the copy their manifest
lists and never edit it.

## Object description

This demonstration project's object is a small command-line dice roller. The REFERENCE
is the C99 program described by the `quarantine-document`; the IMPLEMENTATION is the
standalone software that phase 03 produces from the specification. The specification defines the
exact observable behavior and formats; the notes below tell phase 01 what must be
covered and phase 03 what the result must satisfy.

- **Object**: a standalone command-line program that accepts one dice expression as its
  single command-line argument, rolls the indicated dice, applies an optional integer
  modifier, and prints the resulting total followed by a newline. One invocation does one
  parse, validation, seeding, roll, print and exit. It has no interactive mode, no network
  access, no persistent state and no files.
- **Required behavior, interfaces and formats**: the accepted expression grammar covers
  `NdM` and `dM` with an optional `+K` or `-K` modifier, including the whitespace and
  letter-case handling the specification defines; argument count, malformed input,
  out-of-range counts, sides and modifiers, and every error path have specified stdout,
  stderr and exit status. The program implements a pseudo-random generator from scratch,
  without the C standard library `rand()`, with the state, seeding, mixing, output function
  and unbiased die-range mapping the specification defines. With the environment variable
  `DIEROLL_SEED` set to a valid integer seed, a run is deterministic and matches the
  specified sequence for that seed; with it unset or empty, the default seed is
  nondeterministic and combines the current time, clock ticks since process start and a
  stack address. The specification must define `DIEROLL_SEED` parsing, invalid-seed
  handling and the default-seed sources, and must state the observable output format.
- **Required non-code materials and data**: none. The program has no authored materials,
  fixtures, datasets, configuration files or substitutable external resource/data pack;
  the specification states that substitution is not applicable and the IMPLEMENTATION
  needs no pack or loader.
- **Language, toolchain and compatibility constraints**: C99 using only the standard C
  library, built with a C99 compiler and a simple Makefile-like build, warning-clean under
  `-std=c99 -Wall -Wextra -Wpedantic`. The single command-line entry point and an
  automated non-interactive path must exist, and the core logic must not depend on files
  or external services. The implementation chooses its own source layout, filenames and
  artifact name and records them in the IMPLEMENTATION's README.
- **Delivery constraints**: the clean-room deliverable is the generated source code of the
  IMPLEMENTATION only. Build files, automated tests, the implementation README, reports and
  logs are development artifacts and are not part of the deliverable; the tests are
  disposable and are not kept in the persistent store. There is no resource pack to produce,
  list or carry.
- **Analyst focus**: specify every observable behavior and format: expression grammar
  and whitespace/case rules; numeric limits and overflow/rejection behavior; optional and
  invalid arguments; stdout formatting; stderr messages; exit statuses; the exact
  pseudo-random generator (state size and width, seeding/mixing constants and steps, output
  extraction, state update, unbiased mapping to `1..M`), described functionally as prose,
  tables or pseudocode; `DIEROLL_SEED` syntax, precedence and invalid-value behavior; and
  the default-seed sources and their combination. State that non-code materials and
  substitution are not applicable. Do not copy original code, identifiers, comments or
  file layout into the package.
- **Implementer focus**: build a standalone C99 IMPLEMENTATION from the published
  specification alone, with its own code for parsing, validation and the from-scratch
  pseudo-random generator. It must reproduce the specified seeded sequence and all
  observable behavior, error handling and exit statuses, and provide the required
  command-line entry point and automatable tests covering the grammar, limits, errors,
  determinism under fixed seeds and the range/distribution properties of unseeded rolls.
  Author no materials and no resource pack. Document layout, build, run and test commands
  in the IMPLEMENTATION's README.
- **Anything else project-specific**: the REFERENCE source does not use a named generator
  in its code; the specification must describe the generator's behavior functionally
  without importing any original identifier or expression. Unseeded runs are not expected
  to produce identical values on two sides or across runs; seeded runs with the same
  `DIEROLL_SEED` are the deterministic comparison point.

## Owner decisions

Standing rules of the owner of the process, recorded in the project-documents and not in
the portable core files. A decision that a later one supersedes stays here with that note.
Rounds read these entries as process input and never copy them into a deliverable.

- **O-05** (2026-12-07) — **The specification may define an optional external data/resource pack.**
  When the system has substitutable non-code data or materials, the IMPLEMENTATION may read an
  optional external pack at a defined lifecycle point, before the affected operation, and use it
  instead of its compiled or bundled data. The specification states the behavior: the pack is
  optional and a missing, unreadable or incomplete pack is not an error; when present it replaces
  the named items and leaves the others as built in; it is read at the defined point. The format
  must be **self-describing**: a header with a magic number and a version; an index of entries,
  each `{identifier, offset, length}`, with identifiers exactly the ones the specification
  declares; offsets counted from the start of the pack; an unknown identifier ignored, an absent
  entry leaving the built-in item in place, and no fatal error for a truncated or partial pack.
  Order, alignment, compression and the rest of the layout are the IMPLEMENTATION's
  choice, as long as the written format suffices to produce a pack without reading the code.
  When the system has no substitutable data, the specification states that the pack is not
  applicable.
- **O-07** (2026-12-07) — **The specification names no file of the IMPLEMENTATION.** How the code
  is split into files, what they are called and what the produced artifact is called are internal
  choices of phase 03 (implementer). The specification describes formats and behavior: where a
  behavior needs an input, it describes the input's format, never the name of the file that
  carries it.
- **O-08** (2026-12-07) — **IMPLEMENTATION layout and names are internal.** No fixed source
  filenames, artifact names or module split are imposed by the process or the specification;
  phase 03 (implementer) chooses and records them in the IMPLEMENTATION's README. Documents and logs refer to
  roles, entry points and interfaces, never to names taken from the REFERENCE sources.
- **O-09** (2026-12-07) — **Where a resource pack is defined, its reader is isolated.** In
  phase 03 (implementer), one component owns loading the optional external data/resource pack,
  at the lifecycle point the specification defines. It returns without error if the pack is
  absent, unreadable or incomplete, replaces only the named items, leaves the others as built in,
  and contains no core rule. Where the specification declares substitution not applicable, no
  loader is required.
- **O-10** (2026-12-07) — **Reading external data is allowed when the specification defines it.**
  In phase 03 (implementer), no blanket constraint that the software reads no external file
  appears in the code, comments or documentation: an external pack or configuration is part of
  the design where specified, and its reader is documented with the data it serves.
- **O-11** (2026-12-07) — **The substitution document describes the pack's layout**, id by id, in
  enough detail that a pack can be produced without reading the IMPLEMENTATION's code, or states
  that substitution is not applicable. In phase 03 (implementer), it contains no original
  content, only structure.
- **O-13** (2026-12-07) — **In every phase, the inputs are exactly what its round folder
  lists**, and an owner choice reaches a phase only through the project-documents its manifest
  lists. Anything else the owner wants to say is written in the project-documents first, and
  only then delivered.
- **O-15** (2026-12-08) — **Readability and usability are conformance, not a matter of taste.**
  A material whose content cannot be read or used as what its brief calls it is wrong, however
  simple it is; and a brief that does not say enough to produce its element readably or usably
  is not well defined. phase 03 (implementer) corrects the first and routes the second; it
  never invents what the brief leaves open. A phase-03 round closes `PROCEED` only when its
  tests check that the result can be read or used as specified, not merely that elements are
  present.
