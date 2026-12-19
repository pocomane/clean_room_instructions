# Quarantine Document — REFERENCE

This file is the `quarantine-document` for the REFERENCE: the source software that is the
input object of the flow. It tells phase 01 what it is studying and must specify, and
phase 04 what it is building, running and comparing. It is copied to phases 01, 02 and 04
as a read-only process input: it is not part of the specification package, it does not
travel to phase 03, and it carries no original code, identifiers, data or materials.

This is one of the two project-documents; its counterpart is the `profile-document`. The
portable process text — the four phase files, the coordinator instructions and the progress
protocol — carries no project-specific detail, no owner choice and no in-flight decision.
Everything of that kind lives here and in the `profile-document`, and nowhere else. The
owner keeps this file current and verifies it; rounds read the copy their manifest lists and
never edit it.

## Object description

This demonstration project's REFERENCE is a small C99 command-line dice roller. Its source
tree is the `quarantine-files` object; a round receives the tree in its REFERENCE material
as its manifest states. It is a single-translation-unit program with
all logic in `main`, and it has no external data or materials.

- **Object**: `dieroll`, a standalone command-line program that parses one dice
  expression (of the forms `1d20`, `d20`, `2d6+3`, `2d6-2`, with case and whitespace
  variations), rolls the indicated dice and prints the resulting total followed by a
  newline. It is the input object to study and compare against, not the deliverable.
- **Sources, materials and build tooling**: the `quarantine-files` tree holds one C99
  source file and one Makefile; no data files, media, fixtures or external materials. The
  Makefile builds with a C99 compiler and flags equivalent to
  `-std=c99 -O2 -Wall -Wextra -Wpedantic`. The build output is transient and is regenerated,
  never treated as source material.
- **Build and run**: from the reference source tree run `make` to produce the `dieroll`
  executable, then invoke it as `./dieroll <expression>`. For a deterministic run set
  `DIEROLL_SEED=<integer>` before the command; the same seed must reproduce the same
  output on repeated runs. With `DIEROLL_SEED` unset or empty, the seed combines current
  time, clock ticks since process start and a stack address, so unseeded values are not
  expected to repeat across runs or sides. Invalid expressions and invalid seed values are
  rejected through stderr and a nonzero exit status.
- **Observable outputs**: standard output (the decimal total and newline for a valid roll),
  standard error (usage and error diagnostics), process exit status (success or error),
  argument parsing and `DIEROLL_SEED` handling, deterministic seeded sequences, and the
  range/format of results from unseeded runs. There are no files, network interfaces or
  persistent outputs to observe.
- **Analyst focus**: study the source and specify all observable behavior and formats:
  expression grammar, whitespace and case handling, allowed counts/sides/modifiers and
  their bounds, overflow and validation behavior, usage and error messages, stdout format
  and exit statuses; the exact from-scratch pseudo-random generator (state width and
  layout, seeding/mixing constants and steps, output extraction, state update, unbiased
  range mapping) expressed functionally as prose, tables or pseudocode; the default seed's
  runtime entropy sources; and the syntax, precedence and invalid-value handling of
  `DIEROLL_SEED`. State that no non-code materials or substitutable data exist and that
  substitution is not applicable. Do not transcribe original code, identifiers, comments
  or file layout into the package.
- **Verifier focus**: build the REFERENCE reproducibly from its source tree and run it
  under scenarios covering valid expressions, modifiers, whitespace/case, bounds, invalid
  arguments, invalid expressions and invalid `DIEROLL_SEED`. Compare observable stdout,
  stderr and exit status against the comparable IMPLEMENTATION side using the same
  `DIEROLL_SEED` values for deterministic seeded tests; for unseeded runs compare only
  value-independent properties (format, range, exit status and variability), never exact
  random values. State in the substitution report that no substitutable data/materials
  apply, use the same scenarios and inputs on both sides, and never modify the delivered
  IMPLEMENTATION.
- **Access, isolation and quarantine constraints**: the REFERENCE source tree is
  quarantined REFERENCE material: it travels only as the manifest allows, never enters
  the specification package or the IMPLEMENTATION deliverable, and is never given to
  phase 03. No original source, identifier, comment or expression may appear in a
  deliverable or in a report addressed to another phase; evidence and locations stay in
  quarantine.
- **Anything else project-specific**: the reference generator is intentionally written
  from scratch without using the standard library random function and without naming any
  known algorithm in its source; the specification must describe its behavior
  functionally so an independent team can reproduce the seeded sequence, while unseeded
  runs need only equivalent observable entropy behavior. This toy exists to exercise the
  clean-room flow, including phase 03's independent implementation and phase 04's
  seeded/unseeded comparison discipline.

- **Auditor quarantine access policy**: for the auditor, quarantine access is closed for
  this project. The auditor must not open, list or consult `quarantine-files` or any
  REFERENCE source, material, build output, analysis output, extraction tooling or other
  quarantine object; the audit is based on the delivered package text and the
  project-documents alone. No recognizability check or other quarantine-based audit check
  is authorized for the auditor.

## Owner decisions

Standing rules of the owner of the process, recorded in the project-documents and not in
the portable core files. A decision that a later one supersedes stays here with that note.
Rounds read these entries as process input and never copy them into a deliverable.

- **O-01** (2026-12-07) — **The IMPLEMENTATION is sacred.** phase 04 (verifier) does not
  modify the delivered source code, build files, configuration, materials or data: not to fix a
  defect, not to make an output match, not to add an instrument. The delivered files are what is
  measured; if something is missing or wrong in them, that is a note for phase 01 and the round
  closes with the note. Phase 04's only products are verification evidence and, where
  applicable, a substituted data/resource pack, and they stay in the round. Integrity is checked
  mechanically: the hashes of the delivered files are identical at the opening and at the close
  of the round, and the working copy built for measurement is byte-identical to the delivered one
  except for the pack beside it.
- **O-02** (2026-12-07) — **One pack for the whole round.** In phase 04 (verifier), where
  substitution applies, every differential test of the round uses one resource pack. If a test
  forces a change to the pack, every earlier test is run again with the new pack. If no single
  pack makes them all pass, pick one, keep it, and write a note for every deviation that pack
  still produces. A pack that changes from test to test measures nothing. Where substitution
  does not apply, the phase-04 report says so and the same scenarios and inputs are used on both
  sides.
- **O-03** (2026-12-07) — **Every transformation the pack applies is declared in the log with its
  reason** — a reordering, a swapped field, a rewritten value. In phase 04 (verifier), an
  undeclared transformation is indistinguishable from an extraction error.
- **O-04** (2026-12-07) — **The pack may carry substitutable data or materials**, since otherwise
  the two sides run on different data and nothing can be compared. In phase 04 (verifier),
  the single-pack rule of O-02 is what keeps this honest.
- **O-06** (2026-12-07) — **The pack may carry the data needed for a comparable run.** Data that
  would otherwise differ between the REFERENCE and the IMPLEMENTATION is substitutable when the
  specification defines it, because otherwise the two sides operate on different inputs and
  nothing can be compared. What must not happen is a pack that differs between one measurement
  and the next; that is phase 04's business. The specification states the substitutability, not
  the practice.
- **O-12** (2026-12-07) — **The IMPLEMENTATION is sacred to phase 04.** No phase modifies the
  delivered code of a previous phase in order to make its own job easier. Phase 04 measures the
  code as delivered and produces only verification artifacts and, where applicable, a resource
  pack; a defect it finds is a note, and a round that would need to edit the code is a round that
  closes with the note. This is the rule that makes the verification meaningful: what is measured
  is what is delivered.
- **O-14** (2026-12-07) — **The similarity review of the delivered expression is suspended** until
  the delivered code and materials are stable enough to be worth reviewing. It is not part of
  phase 04 (verifier) while this decision stands: a phase-04 round measures behaviour on the
  packed build and nothing else. It was suspended after `R022-P4` reported a resemblance that
  came from a resource pack being present in the working directory of a delivered run — the
  review accused the IMPLEMENTATION of copying what the measurement itself had supplied. When it
  is reactivated, a phase-04 delivery-side run must be started in a directory with no pack, and
  the rule says so.
