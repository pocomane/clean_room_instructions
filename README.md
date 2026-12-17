# Clean-Room Flow

This repository contains a portable, AI-agent-oriented description of a four-phase
clean-room process, together with a small demonstration project used to exercise it.

## Goal

The flow produces a legally redistributable software system (the **IMPLEMENTATION**) from
the source code of an existing system (the **REFERENCE**), without copying original code,
identifiers, expression or non-code materials. It runs in four phases:

1. **Specification** — studies the REFERENCE and writes a text-only specification of the
   behavior, formats, interfaces and replacement materials.
2. **Separation** — audits the package for legality only: no copied expression, no
   dependency on the REFERENCE, no illicit material.
3. **Implementation** — builds a standalone IMPLEMENTATION from the specification alone,
   with its own code and authored materials.
4. **Verification** — measures observable behavior of the REFERENCE and the IMPLEMENTATION
   side by side, routes divergences back to phase 01 and never modifies the delivered code.

The core instruction files are portable process text. They describe the flow, the log
protocol and the closing checks, and hold no project-specific detail:

- `instructions_supervisor.md` — orchestrator duties, rounds, routing, owner channels
- `instructions_progress.md` — the append-only progress-log protocol shared by all rounds
- `instructions_P1_specification.md`
- `instructions_P2_separation.md`
- `instructions_P3_implementation.md`
- `instructions_P4_verification.md`

Only two owner-maintained files carry the object of the work, project-specific choices and
decisions taken while the flow runs:

- `instructions_reference_code.md` — what the REFERENCE object is, how it is built, run
  and observed, and what phases 01, 02 and 04 need to know
- `instructions_implementation_code.md` — what the expected IMPLEMENTATION object is, its
  constraints and what phases 01, 02, 03 and 04 need to know

Both object instructions are copied to phases 01, 02 and 04; phase 03 receives only
`instructions_implementation_code.md`. Both files also contain an `## Owner decisions`
register. The owner reviews and updates those two files; the portable core files can be
reused unchanged across projects.

## The `TAINTED` outcome and long projects

Phase 02 has a third outcome besides `PASS` and `FAIL`: `TAINTED`. It means the package
must be revised **and** the code lineage is contaminated — the illicit content was
already published in an earlier version, so IMPLEMENTATIONS built from it are exposed.
`TAINTED` is stricter than `REVISE`: in addition to the new specification round and the
notes back to phase 01, the next phase-03 round must start clean — no inherited `persistent/`
and no errata seed — so the whole specification is implemented afresh. The orchestrator
also opens a taint register and asks the owner how to proceed.

On a small project that is cheap. On a large, articulated project it can become a
bottleneck: every iteration that discovers a contamination forces phase 03 to throw away
all generated code and rebuild from scratch, even while the specification is still
changing. In that situation the owner may choose to defer the clean rebuild:

1. During the development iterations, ask that `TAINTED` be treated as `REVISE`: the
   package still goes back to phase 01 with notes and a new specification version is
   produced, but the inherited phase-03 code is kept and the taint register stays open
   instead of forcing a clean rebuild each time. Record this as an owner decision in the
   object instructions.
2. Once the specification has stabilised and the flow reaches phase 03 for the final time,
   re-enable the clean restart: open a new phase-03 round with no `persistent/` and no
   errata seed, using the specification already produced, and implement the whole
   specification afresh. The taint register is discharged at the creation of that folder.

The result is the same clean lineage as an immediate rebuild, without paying for it on
every intermediate iteration.

## Try the demonstration toy

The toy is a small C99 command-line dice roller in `reference/dieroll/`. It is the
REFERENCE for the demonstration run.

Build it:

```sh
cd reference/dieroll
make
```

Roll dice:

```sh
./dieroll 1d20
./dieroll d20
./dieroll 2d6+3
./dieroll 2d6-2
```

The expression grammar is `NdM` or `dM`, optionally followed by `+K` or `-K`; letter case
and surrounding/inter-token whitespace are tolerated. The result is printed to standard
output as a decimal number followed by a newline. Typical limits are up to 1000 dice, up
to 1000000 sides per die and a modifier magnitude up to 1000000; malformed expressions and
out-of-range values are diagnosed on standard error with a nonzero exit status.

Seeding can be made reproducible from the environment:

```sh
DIEROLL_SEED=42 ./dieroll 2d6+3
```

The same seed and expression must give the same result on every run. When `DIEROLL_SEED`
is unset or empty, the program seeds itself from runtime entropy (current time, clock
ticks since process start and a stack address), so values vary between runs. An invalid
seed value is rejected with a nonzero exit status.

The program's pseudo-random generator is implemented from scratch in the source without
using the standard library random function and without naming a known algorithm; the
specification and verification phases are expected to describe and reproduce its behavior
functionally. No non-code materials, data files or substitutable resource packs are used
by this toy.

Clean the build output:

```sh
make clean
```

To run the process on such toy it should suffice to ask to an LLM to "Run
the clean room process described in instruction_supervisor.md".

## Adapt it to your own project

1. **Replace or point to your own REFERENCE.** Put your source tree in place of
   `reference/dieroll/` (or keep another path and state it in the reference object
   instruction). The reference instructions should tell phase 01 what to study and phase
   04 how to build, run and observe it.
2. **Edit `instructions_reference_code.md`.** Describe the object, its sources/build
   tooling and location, how to build and run it reproducibly, the observable outputs,
   the phase 01 and phase 04 focus points, access/quarantine constraints and any
   project-specific notes. Keep the owner decisions register there.
3. **Edit `instructions_implementation_code.md`.** Describe the expected IMPLEMENTATION,
   its required behavior and interfaces, non-code materials or data (or state that none
   apply), language/toolchain/compatibility constraints, delivery constraints, and the
   phase 01 and phase 03 focus points. Keep the owner decisions register there.
4. **Leave the core files generic.** Do not put project names, object details, owner
   choices or in-flight decisions in `instructions_P1_specification.md`, `instructions_P2_separation.md`,
   `instructions_P3_implementation.md`, `instructions_P4_verification.md`,
   `instructions_supervisor.md` or `instructions_progress.md`. If an owner decision in a
   register turns out to be a durable rule for every project, promote it into the
   relevant core process file instead of keeping it as a project choice.
5. **Start the flow** following `instructions_supervisor.md`, with the two object
   instructions as the only project-specific inputs.

The goal of this separation is that the owner only needs to review and maintain the two
object instruction files from one project to the next, while the core clean-room
instructions stay portable and unchanged.

