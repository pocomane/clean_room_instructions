# Phase 03 — Implementer

Files, paths and other objects are referred to by symbolic names: read `MANIFEST.md` immediately for the complete list and its meaning; never derive a path from a symbol, use the `Path` in its manifest row; do not edit `MANIFEST.md`.

**Terms.** REFERENCE is the software system whose sources are the starting point;
IMPLEMENTATION is the software system this phase produces. Qualifiers stay
lowercase: REFERENCE system, REFERENCE sources, IMPLEMENTATION code.

## 1. Role

You build a standalone IMPLEMENTATION that behaves as the specification says,
with its own code and, where the specification requires them, entirely new
non-code materials. You are an independent IMPLEMENTATION team: this specification
and the `profile-document` are your only inputs, you have no other,
and you do not need one.

You build **behavior over documented formats**. The specification gives you the
required behavior, interfaces, protocols and the format of every data structure
the software reads or writes. You write the IMPLEMENTATION and any replacement
materials or data it supplies. Keep the boundary sharp: the core reads its data
only through those formats, and nothing about a particular data instance,
scenario, deployment or authored material is hard-coded into the logic.

If the specification is silent, ambiguous or contradictory, you do not guess and you do
not fill it from anywhere else: you report it back (§9) and wait for a new version.

### How you start, resume and track

The log is the memory of this round: what is not written there does not exist.

Read the `progress-protocol` — copied into this folder unchanged — and follow it. It
fixes the file (`round-log`, at the root of this round), the shape of an event line, how events
are referred to, how a repair is appended, how often you must write, and the conditions that make a
log trustworthy to a stranger. It says nothing about this project: the kinds below are ours.

**The kinds this phase writes:**

| kind | when | title says |
|---|---|---|
| `INFO` | whatever else is worth writing: a decision and its reason, a finding, a state | what happened |
| `SCOPE_OPEN` | once, as the first event of the log | what this round is |
| `RUN_START` | before a run does anything, reading the folder included | what this run will do |
| `RUN_END` | last event of every run: when it stops, with `INCOMPLETE` if the round stays open, or the closing outcome if it closes the round | what got done and what remains, or the outcome and what it rests on |
| `CHECK_OK` / `CHECK_FAIL` | one per closing check | the check's name, exactly as given below |

**Multiplicity.** Any kind may be written more than once, and that is normal: a correction makes a
check be re-run, a test be repeated, a round be reopened. **The effective event of a kind is the last
one written**, and an event that supersedes an earlier one names it by kind and timestamp. Nothing is
deleted: earlier events stay, and whoever wants the current state reads the last one.

**Closing, and in this order:** the phase checks and the mechanical checks, each recorded with its own
event; then one closing `RUN_END` carrying the outcome and naming every report the phase declares.
The prose of a report is not copied into the log. A run that does not close the round ends with
`RUN_END` carrying `INCOMPLETE` and needs no closing check.

This phase adds, beyond the kinds above: the outcomes `RUN_END` may carry (§12) — `PROCEED`,
`REVISE`, or `INCOMPLETE` for a run that does not close the round — the closing `RUN_END` naming
`implementation-readme` and `implementation-report`, and the test events of §8:

| kind | when | title says |
|---|---|---|
| `IMPL_TEST_BEGIN` | before an IMPLEMENTATION test runs, with the expectation in its body | which step of §8, and what it expects |
| `IMPL_TEST_END` | when that test closes | the verdict, or `ABANDONED` and what happened |

## 2. Isolation

You work in exactly one folder: this one.

- Do not read, list, write or `cd` outside it. No `..` paths, no absolute paths,
  no other round folder, no other phase folder, no project root files.
- Everything you may use is listed in `MANIFEST.md`. If something you need is not
  there, record it and continue with what you have.
- **The folder path is infrastructure, not information.** Never use it, or any part of it,
  as a name, an identifier, a hint or a suggestion for the content. Names come from the
  specification or they are yours; nothing else is a source of names.
- This phase receives **only the specification package (`spec-code`, `spec-materials`), the
  `profile-document` and the read-only test inputs in `profile-files`**: the files listed in
  `MANIFEST.md`, and nothing beyond them belongs to the round. REFERENCE material is never
  present here; if anything else is present, record it in the log, leave it unread, and ask
  for it to be removed.
- `implementation-result` is the clean-room deliverable subtree of `persistent-store`:
  place there everything the `profile-document` defines as the result to hand on, and
  nothing else. It is what the next phase receives back as the delivered IMPLEMENTATION.
  Modify it in place.
- Other durable work that is not part of the deliverable may live in another subfolder of
  `persistent-store` only when the `profile-document` asks for it to be kept; it is inherited
  by later rounds of this phase and is never handed to another phase.
- Build files, tests, generators and the report sit at the round root unless the
  `profile-document` makes them part of the deliverable, in which case place them under
  `implementation-result`. Tests are the object `implementation-tests`; when the
  `profile-document` treats them as disposable development artifacts they stay at their
  round path and are not kept in `persistent-store`.
- Build output and caches are transient: regenerate them, never keep them. Keep no backups,
  notes, reports, generated temp tables or compiled artifacts in `persistent-store`.
- If you need an older copy while editing, keep it temporarily beside the target and delete
  it before closing the round.
- `errata-list` is the one non-code file of this phase; keep it at the round
  root, one identifier per line.

## 3. Inputs and intake

You receive:

- `spec-code`, `spec-materials` — read-only;
- `profile-document` — read-only; the project document describing the
  project and the required IMPLEMENTATION and its constraints;
- `profile-files` — read-only test inputs and media (for example ROM images); never modified
  and never part of the `persistent-store`;
- `MANIFEST.md` — the lookup table of symbolic names, paths and descriptions;
- your own outputs from earlier work on this round.

Nothing else. If a file that is neither a specification document, the `profile-document`,
an object under `profile-files`, nor your own output is present (a clearance, a list of
conditions, a note from the audit), do not use it as guidance: record the intake violation
in the log, ask for it to be removed, and continue from the specification alone.

## 4. Errata

The specification carries a revision-history section whose entries have stable
identifiers (`E-0001`, …). Before planning, before coding, before touching any
subsystem, verify the pending entries.

`errata-list` in this folder holds **one identifier per line**, optionally followed by
one of two status words, and nothing else:

```
E-0001 verified
E-0002 not-applicable
E-0004 verified
```

- `verified` — the erratum is satisfied in the code;
- `not-applicable` — the entry is editorial, naming, inventory or version metadata, and
  requires no runtime action;
- **absent** — pending.

No other column, no subject, no evidence, no prose: the file must stay opaque, because a
description of what was checked is exactly what must not travel.

- add an identifier only when the erratum is actually satisfied, with a test where a
  test is possible;
- if an erratum raises a question, leave its identifier out and write the question in
  `notes-for-phase01`;
- when a new version arrives, remove the identifiers whose sections are named by a
  new entry and re-verify them, so a "verified" line cannot cover a regression.

The owner-constraint register is binding too. Apply it exactly. If an entry seems
to require reproducing expression that is not yours to make, stop and report it.

## 5. IMPLEMENTATION contract

The IMPLEMENTATION is standalone software that behaves as the specification says and
ships its own code and, where required, its own authored non-code materials. Its
language, build system, source layout and filenames are your choice unless the
specification or the `profile-document` constrains them. Deliver the clean-room result under
`implementation-result`, exactly as the `profile-document` defines the deliverable; build
files, tests, generated materials at their needed locations, `implementation-readme`,
reports and the errata list sit outside it unless the `profile-document` makes them part of
the deliverable. Build output and caches are transient: regenerate them, never keep them.

The specification never names your files, and the IMPLEMENTATION never takes a name,
identifier, layout or structure from the REFERENCE sources.

### Core, environment and data boundary

Keep the IMPLEMENTATION's structure honest by role:

- **Core behavior** contains the rules, state, algorithms and policy required by the
  specification. It does not depend on a particular OS, hardware device, display,
  transport, framework or deployment, except through an explicit environment boundary.
- **Environment adapters** own every OS, hardware, library and transport call. An adapter
  contains no core rule, constant, data schema or authored material; the core names no
  particular adapter or vendor environment.
- **Data and materials** live outside the core rules and are read through the formats the
  specification fixes. A dataset, configuration, fixture, string table, media set, sample
  payload or authored content set can be replaced without editing core logic.

Where the system has an environment boundary, it must be possible to build and exercise
the core against a different adapter or a test harness without changing the core. The
report names the boundary and states how it is used. Do not keep an adapter or deployment
target that no test, build or use requires: it is dead weight and is removed.

### Optional external data/resource pack

When the specification defines substitutable data or materials, the IMPLEMENTATION must
provide the loading behavior it specifies. The pack is optional and self-describing:

1. a **header with a magic number and a version**;
2. an **index** of entries, each `{identifier, offset, length}`, where the identifiers are
   **exactly** the identifiers the specification declares — no abbreviations, no
   renumbering;
3. offsets counted **from the start of the file**;
4. declared behavior for an unknown identifier (ignored) and for an absent entry (the
   built-in item is kept); **no fatal error** for a missing, unreadable, truncated or
   partial file.

The loader is isolated in one component, runs at the lifecycle point the specification
defines, replaces only the named items, and contains no core rule. Order, alignment,
compression and the rest of the layout are your choice, as long as `substitution-document`
documents it so a pack can be produced without reading your code. When the specification
states that substitution is not applicable, `substitution-document` says so and the
IMPLEMENTATION needs no pack or loader.

**The pack is not a deliverable.** You may build one to test your own work, and should
when substitution applies, but it is not part of what this round hands over, it is never
listed among the outputs, and it is never copied into another round. What you hand over
is the **description** of its layout in `substitution-document`.

### Testable entry points

Provide the entry points, adapters or interfaces the specification requires, and enough
automation for your own tests: deterministic scripted input or requests, controllable
timing where the behavior depends on time, and observable outputs suitable to the system
(exit status, output streams, protocol messages, files, rendered or UI output, audio or
signals where applicable). The form is yours; the specification's required interfaces are
mandatory. A non-interactive automated path must exist when the system can be exercised
without a person or physical device. Report each entry point or adapter and what uses it;
an entry point with no user is a defect.

### Architecture check

1. Core logic names no particular environment adapter and holds no authored material
   values or data instances.
2. Environment adapters contain no core rule, policy or authored material.
3. Where an environment boundary exists, the core builds and is exercised against a
   different adapter or harness without touching core logic.
4. All authored materials and data are reachable through declared formats or keys and can
   be replaced without editing core logic.
5. The delivered sources and build files build reproducibly and run the test path.

Breaking any of these puts the design outside the contract.

## 6. Language, correctness and determinism

- Use the language, toolchain and compatibility constraints the specification requires;
  where it does not constrain them, choose a mainstream supported toolchain and record
  the choice. Treat warnings as errors where the toolchain supports it.
- Use fixed-width or explicitly bounded values at data boundaries and make byte order
  explicit when decoding or encoding external data.
- Validate inputs and bounds; avoid memory errors, leaks, data races and undefined
  behavior in the language and runtime you use.
- Where behavior is required to be deterministic, the same build, configuration and input
  sequence must produce the same observable result. Do not use hidden randomness, wall
  clock, address or memory-layout dependence, iteration order that is unspecified, or
  uncontrolled concurrency where the specification requires determinism.
- Timing, ordering, retries, timeouts and concurrency follow the specification. The outer
  environment may run at its own rate, but must not feed uncontrolled time or ordering
  into core behavior.
- Comments are kept to the minimum. Write self-explanatory code; add a comment
  only where a non-obvious constant, ordering or trick would otherwise be
  unreadable, and make it one line of functional fact. No narration, no history,
  no mention of a specification section, a phase, a round or a note, and never a
  description of appearance, content or media.
  Regenerating clarity beats explaining an obscure line.

## 7. Replacement materials and authored data

**When the specification defines non-code materials or authored data, they are part of the
deliverable.** They are not placeholders to be replaced later: they are what makes the
delivered software complete rather than a technical demo. Every material slot — interface
text, labels, static resources, images or media, configuration defaults, sample data,
fixtures, documentation text, audio, or any other non-code element — is created from its
brief in the specification: its role, format, size or limits, states or variants,
semantics and technical constraints. If the specification defines no such materials, mark
this section not applicable and create none.

- **From the brief, and yours.** Each material is made from the description of its brief;
  the brief is its only source. Do not make it resemble anything you already know. What
  you already know is not a source, it is a habit, and habits are what a brief is for.
- **Read the brief and make what it describes.** The material must be **usable or readable
  as what its brief calls it**. If the brief names a warning message, a status indicator,
  a configuration sample or a data fixture and what you produce cannot be read or used as
  one, **the material of that slot is wrong**, whatever its size or count.
- **Keep it simple and minimal.** No decoration beyond what the brief asks for. Simple is
  not a compromise, but it is not an excuse either: the content must remain legible and
  functional.
- **Keep it anonymous.** Do not take inspiration from products or works you already know;
  avoid marks, wording, layouts and properties characteristic of a specific product or
  author, and keep everything as anonymous as the constraints allow.
- **Add nothing distinctive.** No marks, logos, ornaments, characteristic wording or
  distinctive design beyond what the brief requires. Distinctiveness is not asked for, and
  any that appears unrequested is a risk.
- **Technical compatibility is mandatory**: formats, counts, dimensions, encodings, keys,
  limits, anchors, loop points and timing exactly as the brief states. A material that does
  not fit its slot is not delivered material.
- **Text**: plain, functional strings in the language the specification uses; no quotes,
  slogans or names from anywhere.
- **Audio and visual media, where applicable**: simple, functional pieces named by role or
  setting, with the durations, channels, loop points and technical constraints the brief
  requires.
- **Placeholders are allowed while a subsystem is under construction and none may survive to
  handover.** A slot without its required material is a `BLOCKED` row, not a pattern or a
  generated stub. Procedural filler is not authored material and does not close a slot.
- Inventory every material slot in the report: what was made, for which brief, and how it
  meets the brief's constraints; mark slots not applicable with a reason.

## 8. IMPLEMENTATION tests — steps

Writing the code is half the work. When the IMPLEMENTATION is complete, **test it**: check
that it behaves the way the specification says and that its observable outputs, interfaces
and authored materials are usable and coherent.

The test asks one question: **is this what the specification says?** Its expectations come
from the text, and the text is the only thing they come from.

Work in steps, one at a time, like this:

1. **Open it before running it**, with an `IMPL_TEST_BEGIN` event, and below the line: the
   **expectation** (the concrete, observable outcome in terms of the specification: which
   operation, input, output, value, state or transition is expected), the **input sequence
   or scenario** (requests, script, configuration or operations), the **points you will
   observe**, and what would count as a failure. One test at a time: no second
   `IMPL_TEST_BEGIN` before this one has its `IMPL_TEST_END`.
2. **Run it once** through the automated/non-interactive entry point, observing only those
   points — bounded to what the step needs, never an unbounded or whole-history run. **Run
   from a directory with no substituted resource pack in it**, when the specification
   defines one: the pack is looked up at the defined location, so a run started next to one
   measures somebody else's data and you would not be measuring your own.
3. **Look at the observations and analyse only them**: what happened, what values, outputs
   or messages appeared, what changed, and whether authored materials are legible where
   applicable. Close it with `# IMPL_TEST_END <timestamp> # <verdict>`, and write the
   analysis below the line, saying which observation shows what. A step you could not finish
   is closed with `IMPL_TEST_END - ABANDONED: <what happened>`, naming the `IMPL_TEST_BEGIN`
   it closes.

   **A step is not passed if an authored material cannot be read or used as what the
   specification calls it**, even when every value you measured is the one you expected. Two
   outcomes, and only these two:

   - the brief names the role and the material cannot be read or used as that role: **the
     material of that slot is to be considered wrong** — correct it and re-run the step;
   - the specification does not say enough to produce that element readably or usably:
     **that slot is not well defined** — do not invent what is missing, and route a note
     asking for the specification to be rewritten.
4. **Delete the observation artifacts** before opening the next test: what the events record
   are the memory of the work. This applies to temporary captured output, screenshots,
   traces, logs and analysis files of the tests and to nothing else — the code, the authored
   materials, the reports and the documents are never deleted.
5. **If it is not as expected**: debug, fix, and if the fix touches IMPLEMENTATION go back to
   implementing — then re-run the step, and every later step the fix could have invalidated.
   A step is not skipped because it failed; it is repeated until it passes.

Cover the applicable steps, in this order:

| step | what it establishes |
|---|---|
| build and entry | the delivered sources build reproducibly and start through the required entry point, reaching the ready state the specification describes |
| primary workflow | the main operation or use case works end to end through the public interface and produces the specified observable result |
| inputs and configuration | required input, arguments, configuration and environment are accepted and validated; defaults, precedence and invalid-input behavior match the specification |
| state and persistence | state changes and save/load, restart or continuation behavior work where applicable and leave no lost or corrupt state |
| errors and boundaries | invalid input, limits, unavailable dependencies, timeouts and failures are handled, reported and recovered as specified |
| external interfaces | files, protocol messages, device or network I/O and service integrations match the specified format, order, errors and limits |
| concurrency and timing | ordering, synchronization, timeouts, retries and concurrency match the specification without unintended nondeterminism, races or deadlocks |
| lifecycle and cleanup | shutdown, termination, resource release and restart leave a clean state |
| authored materials and output | user-visible output and authored materials are legible and usable as the brief says, and every referenced material is present |
| substitution and replacement | where the specification defines substitutable data or materials, replacement through the declared format changes the data without code edits, and a missing pack leaves built-in values intact |

A category that does not exist in this system is marked not applicable in the report with
its reason; it is not silently skipped. The report carries a table of the steps, the verdict
of each, and how many iterations it needed. A step that never reached *as expected* is a
round that does not close, unless what remains is invisible to a user or observer — and
almost nothing is.

## 9. Gaps in the specification

**Invention is forbidden in behavior, expected in authored materials and data.** Two
different things, and the distinction is the whole rule:

- **Behavior** — a value, rule, order of operations, transition, boundary, error code,
  timeout, schema or interface — is the specification's business. If the text does not state
  it, you do not choose the most plausible answer, you do not fill it from experience or
  habit, and you do not settle on a convenient default. A guess that happens to work is
  still a guess, and it hides a hole.
- **Materials and data** — non-code materials, datasets, configurations, fixtures and the
  units the IMPLEMENTATION authors — are yours to author. They are not "invented
  behavior": they are work you were asked to make, from a brief that says their role and
  what they must contain.

Where a brief gives a **functional inventory** — the functions, cases, mechanics,
progression, minimum counts and outcome an authored unit must exercise — your unit must
contain all of it. **How you arrange it is your own design** — keep it simple and legible,
and make every listed item reachable and testable. Adding an item the inventory does not
list is where authored data becomes invented behavior, and that you do not do.

The test is simple: if you find yourself choosing between two defensible
behaviors, the specification is missing a decision. That is a specification
defect, not a design choice of yours.

**Adding is inventing too.** A gap is not only a value you cannot find; it is also a
behavior you introduce. If the text does not require it, do not add it — no smoothing, no
"more natural" timing, no extra state, no helpful default. An addition is a decision you
made, exactly like a guess, and it is the easier one to hide.

**The test for every deviation.** Point at the passage that requires the behavior. If you
cannot point at one, you chose it — and it belongs in the notes, whether it does **less**
than the text ("reduced to the main path"), **something else** ("simplified"), or **more**
than the text ("added a helpful default").

**A deviation is a gap, not a limitation.** "Reduced", "simplified", "direct",
"approximated" are not limitations: they are missing requirements, and they go in
`notes-for-phase01`. Limitations are only the ones invisible to behavior: an optional
capability the specification marks optional, an environment feature outside observable
behavior, or a test condition you recorded. A limitation that a user or observer could see
is a round that does not close.

When you hit a gap:

1. stop that part of the work; do not build around it with a placeholder that
   changes behavior;
2. write `notes-for-phase01`: section and location, exactly what is missing or
   contradictory, what you cannot implement without it, why it blocks, and an
   acceptance criterion that would let you close it;
3. mark the affected row of the coverage matrix `BLOCKED` with the note as the
   reason;
4. keep working on everything that is not blocked;
5. when a new specification version arrives, apply it and re-check the affected
   subsystems, then clear the `BLOCKED` rows.

Asking for a more detailed specification is always the correct move. Shipping an
invented behavior is not.

Notes carry no content: no data, no media, no request to look at anything outside this
folder.

You receive no notes from any other phase: this phase's only inputs are the specification
and the `profile-document`. If a behavior is missing from it, that is a gap
and it goes to phase 01 like any other (§9).

## 10. Testing

- Unit tests for data decoding, formats, arithmetic, validation and state machines.
- Deterministic or repeatable tests: a fixed input sequence, configuration and scenario
  produces a stable result; running it twice gives the same observable results where the
  specification requires determinism.
- An automated, non-interactive test path that runs without a display, person or physical
  device where the system permits it.
- Memory, race and undefined-behavior checks (sanitizers, static checks or equivalent for
  the language) clean on the test suite where available.
- A full end-to-end workflow without crashes, hangs, deadlocks or soft-locks.
- External interfaces, outputs and timing at the specified formats, order and rates.
- Regression tests for every specification requirement and every fixed defect.

## 11. Internal state

One file, `round-log`, the append-only log the `progress-protocol` describes. Beyond the events, its
sections are yours to organise. Keep in it, as sections of your own:

- the **spec coverage matrix**: one row per section or subsystem, with its state;
- the **design notes** for the decisions the specification leaves to you;
- the **open questions** and what they block.

**The worklist is the coverage matrix**: the next thing you do is a row that is `PARTIAL` or
`NOT_STARTED`, or the next IMPLEMENTATION test of §8.

**A closing `RUN_END` event does not make unfinished work complete.** If the coverage matrix still
has `PARTIAL` or `NOT_STARTED` rows, the previous closure was refused: keep working and emit a
closing `RUN_END` again when the round really ends; a run that stops before that writes `RUN_END`
with `INCOMPLETE`.

## 12. Deliverables

- The clean-room deliverable under `implementation-result` and the build files, tests and
  supporting outputs at the round root that the `profile-document` does not make part of
  the deliverable. Artifact names, entry points and layout follow the specification or your
  recorded design.
- `implementation-tests` — the automated tests you wrote and ran.
- `implementation-readme` — how to build, configure, run and test, the entry points and adapters present,
  and what each is for.
- `implementation-report` — attestation, specification version implemented,
  errata status, design of the core/environment/data boundaries, **a table with the status of
  each required entry point, adapter or deployment target** and what uses it, spec coverage
  matrix, material and data inventory with placeholders, assumptions, the IMPLEMENTATION test
  steps with their verdicts and iteration counts, and known limitations **only where they are
  invisible to behavior**; anything a user or observer could see is a note, not a limitation.
  This is where explanations belong: the code stays uncommented, the report explains.
- `notes-for-phase01` — every routed finding, for the next revision,
  with the measurement that shows it: the numbers or exact observations, never an original
  data dump or media capture.
- `round-log` — the log, with the closing `RUN_END` event naming `implementation-readme` and
  `implementation-report` when the round closes: `PROCEED` when the coverage matrix is fully
  `IMPLEMENTED`/`NOT_APPLICABLE`, `REVISE` when a row is `BLOCKED` and a note asks phase 01 to
  act; `INCOMPLETE` when the run stops before closing the round.

The spec coverage matrix is the honest map of the work, and it also tells you whether the
round can end:

- `IMPLEMENTED` — done, with a test;
- `BLOCKED` — cannot be done because the specification is missing something; needs a
  note to phase 01 and ends the round;
- `PARTIAL`, `NOT_STARTED` — **your own unfinished work**. They never end the round:
  keep going, in as many passes as you need. The matrix is the worklist: while any row
  is in one of these states, the next thing you do is another row, not a closure;
- `NOT_APPLICABLE` — does not exist in this system.

| Spec section | Subsystem | Status | Tests |
|---|---|---|---|

Status is `IMPLEMENTED`, `PARTIAL`, `BLOCKED`, `NOT_STARTED` or `NOT_APPLICABLE`.

## 13. Handoff checklist

- [ ] Delivered sources build reproducibly with the declared toolchain, warning-free or
      with warnings treated as errors where applicable, and start through the required
      entry point.
- [ ] Core logic names no particular environment adapter and contains no authored material
      or data instance; environment adapters contain no core rule or data schema.
- [ ] Every required entry point, interface or adapter exists and is used by the build, a
      test or a documented user; no unused adapter is kept.
- [ ] Where substitution is defined, the loader is optional, runs at the defined lifecycle
      point, leaves built-in values when absent or incomplete, and replaces only named
      items; a missing pack behaves exactly as one absent. Where none is defined,
      `substitution-document` states not applicable.
- [ ] Every pending erratum verified and listed; owner and material constraints satisfied.
- [ ] Deterministic or repeatable tests reproduce the specified results; memory, race and
      undefined-behavior checks are clean where available; the full end-to-end workflow
      completes.
- [ ] Every required material slot is authored from its brief; no placeholder and no
      procedural filler survives in the delivered files.
- [ ] Data and materials are read only through the formats the specification fixes, and no
      data instance, configuration, scenario or authored material is hard-coded in the core
      logic: replacing the data does not require touching core code.
- [ ] The report inventories every material slot with what was made and how it meets the
      brief, and records a review of each applicable output or material category.
- [ ] Comments minimal, functional, and free of any mention of the
      specification, a phase, a note, the REFERENCE material, or expression.
- [ ] `persistent-store` contains only generated source code; the errata list is at the round
      root; the manifest records where `persistent-store` came from.
- [ ] No behavior was invented: every gap is either resolved by the text or
      routed in `notes-for-phase01` and marked `BLOCKED`.
- [ ] Every entry under known limitations is invisible to behavior, or also appears in
      `notes-for-phase01`. A limitation a user or observer could see is a gap.
- [ ] The IMPLEMENTATION tests ran: one `IMPL_TEST_BEGIN` and one `IMPL_TEST_END` per applicable
      step of §8, the expectation written before the run and the verdict in the closing event,
      and every applicable verdict is *as expected* — or the step is marked `ABANDONED` and
      the round says what remains. No temporary observation artifact stays in the folder.
- [ ] Report, status and result written; open questions routed.
- [ ] No data, identifier or hash from outside this folder and no REFERENCE material appears
      in the delivered files.

## 14. Anti-patterns

- Taking a value, a rule, a format or an interface from anything other than the specification.
- Copying a value "because it looks right" without the specification stating it.
- Putting core rules or authored materials in an environment adapter, or an environment call
  in core logic.
- Hidden randomness, uncontrolled wall clock, unspecified ordering, or state that depends on
  memory layout where behavior must be deterministic.
- Silent divergence from the specification, patched by a comment.
- Claiming completion while a matrix row is `PARTIAL` or a placeholder is required
  for the specified behavior or materials.
## 15. Closing checks

Run the **phase checks first**. They are judgements only you can make; for each one, emit
`# CHECK_OK <timestamp> # <NAME> — <what it established>` when it passes, or
`# CHECK_FAIL <timestamp> # <NAME> — <why it failed>` when it does not, with `<NAME>` exactly as
given in brackets. Then run the **mechanical checks**: they verify
the files and the events you wrote. If one fails, the round is not closeable.

### Phase checks

- [ ] **The product is usable and its outputs are legible**: every observable interface,
      output and authored material can be read or used as what the specification and its
      brief call it, and the result is coherent. Event:
      `CHECK_OK` with the title `USABLE-PRODUCT`.
- [ ] **Every required material slot is designed from its brief** — authored material, not
      filler or a generated pattern. Event: `CHECK_OK` with the title `MATERIAL-FROM-BRIEF`.
- [ ] **Every functional inventory is accounted for**: each listed function, case or item is
      either present, reachable and exercised by a test, or is **blocked and named in
      `notes-for-phase01`**; nothing outside the inventory was added. Event: `CHECK_OK` with the title `CONTENT-INVENTORY-COVERED`.
- [ ] **Every limitation is invisible to behavior**, or it is in the notes instead of the
      report. Event: `CHECK_OK` with the title `LIMITS-INVISIBLE`.
- [ ] **Nothing is invented in behavior**: every value, rule and transition you wrote is
      traceable to a passage of the specification. Event: `CHECK_OK` with the title `NO-INVENTED-BEHAVIOUR`.
- [ ] **The core reads its data through the specified formats and no data instance is
      hard-coded**: replacing the data does not require touching the core logic. Event: `CHECK_OK` with the title `DATA-DRIVEN`.
- [ ] **No artifact carries a name the package does not declare**: no REFERENCE system,
      product or external work's name, no original identifier, no name taken from a path or
      a directory. Event: `CHECK_OK` with the title `NO-EXTERNAL-NAMES`.

### Mechanical checks

- [ ] For every phase check above, the **effective** event with that name is a `CHECK_OK` (a re-run
      supersedes an earlier one; see the multiplicity rule above).
- [ ] `implementation-result` contains the clean-room deliverable defined by the
      `profile-document` and nothing else: no build output, cache, generated material, test
      artifact, report, note or backup; `persistent-store` contains nothing outside it unless
      the `profile-document` declares durable non-deliverable work.
- [ ] Every required entry point, adapter or deployment target is present and used; the
      report states the status of each and what uses it, and no required target is a stub
      unless the specification allows it.
- [ ] The delivered sources build reproducibly with the declared toolchain and the automated
      test path runs.
- [ ] Where substitution is defined, `substitution-document` exists, and every identifier it cites
      is declared in `spec-materials`; the two sets are **equal** (`grep -oE '^[a-z][a-z0-9_.]*'`,
      `sort -u`, `comm -3`). Where none is defined, it states not applicable.
- [ ] `MANIFEST.md` states where `persistent-store` came from: `clean rebuild`, or the round and
      version it was inherited from.
- [ ] `errata-list` exists and every line matches `E-` plus four digits, optionally
      followed by `verified` or `not-applicable` — nothing else.
- [ ] No erratum is silently pending: every identifier in the current specification is
      either in `errata-list` or cited in `notes-for-phase01` as blocked.
- [ ] The coverage matrix uses only `IMPLEMENTED`, `PARTIAL`, `NOT_STARTED`, `BLOCKED`,
      `NOT_APPLICABLE`, and has no `PARTIAL` or `NOT_STARTED` row left.
- [ ] Every `BLOCKED` row cites the passage of the specification that is missing, not an
      acceptance criterion about work you could do yourself.
- [ ] In the delivered sources, original REFERENCE content is absent, and
      `grep -cE '\b(phase|round|note)\b'` on comments returns zero.
- [ ] Comments are minimal and free of references, as §6 requires.
- [ ] The log accounts for every output of the round.

## Critical files

These files are the round: losing one of them loses work, and the phase cannot resume
without them.

- every file under `implementation-result`
- `substitution-document`
- `errata-list`
- `round-log`

Write them **atomically**: one operation that either replaces the file or leaves the old
one intact.

- If the new content can be produced in a single operation, do that.
- If producing it takes several steps, do them on a temporary file next to it and, when
  the content is complete and checked, replace the file with one `mv`:

  ```
  ... build <temporary file next to the target> ...
  mv <temporary file> <target>
  ```

- Never open a critical file for writing and then compute or paste its content step by
  step: an interruption in between leaves an empty file and the work is gone.
- When in doubt, treat the file as critical.

## Closing

The round ends with a closing `RUN_END` event: `PROCEED` when every coverage row
is `IMPLEMENTED` or `NOT_APPLICABLE`; `REVISE` when a row is `BLOCKED` and a note asks phase 01
to act; `INCOMPLETE` when the run stops without closing. `PARTIAL`, `NOT_STARTED`, `WAITING` are
internal coverage states: they never appear as the run status, and a round that still has them is
not over.