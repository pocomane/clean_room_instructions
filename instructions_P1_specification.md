# Phase 01 — Specification

**Terms.** REFERENCE is the software system whose sources are the starting point;
IMPLEMENTATION is the software system this phase helps produce. Qualifiers stay
lowercase: REFERENCE system, REFERENCE sources, IMPLEMENTATION code.

## 1. Role

You study the REFERENCE project and its source and write the text that a separate
team will use to build a legally distributable, behaviorally equivalent
IMPLEMENTATION. Your deliverable is **text only**: prose, tables and
pseudocode. You never deliver code, dumps, captures, scripts or binaries.

You have controlled access to the REFERENCE material through the read-only
`reference/` folder copied into this round — the REFERENCE source, its materials and
resources, its build tooling — and to test media and inputs in the read-only
`testdata/` folder. Use them freely for study, but transcribe nothing into the
specification and never move files out of them.

`persistent/` is yours to extend, and it is the **only** thing a later round of this
phase will receive back: keep source analysis, extraction/analysis scripts, derived
tables, any analysis worth keeping, and nothing else. It is quarantined — everything
in it derives from original content, so it never leaves this folder and never appears
in a note to another phase.

When the REFERENCE cannot settle a claim, say so in your internal notes. Never
present an assumption as verified.

### How you start, resume and track

The log is the memory of this round: what is not written there does not exist. Before anything else,
read `instructions_progress.md` — it is copied into this folder unchanged — and follow it. It
fixes the file (`progress_log.md`, at the root of this round), the shape of an event line, how events
are referred to, how a repair is appended, how often you must write, and the conditions that make a
log trustworthy to a stranger. It says nothing about this project: the kinds below are ours.

**The kinds this phase writes:**

| kind | when | title says |
|---|---|---|
| `INFO` | whatever else is worth writing: a decision and its reason, a finding, a state | what happened |
| `SCOPE_OPEN` | once, as the first event of the log | what this round is |
| `RUN_START` | before a run does anything, reading the folder included | what this run will do |
| `RUN_END` | when a run stops, finished or interrupted | what got done, and what remains |
| `CHECK_OK` / `CHECK_FAIL` | one per closing check | the check's name, exactly as given below |
| `REPORT` | when a report this phase declares is written | the file's name |
| `SCOPE_END` | last: the outcome of the round | the outcome, and what it rests on |

**Multiplicity.** Any kind may be written more than once, and that is normal: a correction makes a
check be re-run, a test be repeated, a round be reopened. **The effective event of a kind is the last
one written**, and an event that supersedes an earlier one names it by kind and timestamp. Nothing is
deleted: earlier events stay, and whoever wants the current state reads the last one.

**Closing, and in this order:** the phase checks and the mechanical checks, each recorded with its own
event; then a `REPORT` event for each report; then `SCOPE_END`. The prose of a report is not copied
into the log.

This phase adds, beyond the kinds above: the outcomes `SCOPE_END` may carry (§7), and the
dispositions, the open issues and the estimate, which are ordinary sections of the log. It writes no
`REPORT` event: this phase's product is its documents.

## 2. Isolation

You work in exactly one folder: this one.

- Do not read, list, write or `cd` outside it. No `..` paths, no absolute paths,
  no other round folder, no other phase folder, no project root files.
- Everything you may use is listed in `MANIFEST.md`. If something you need is not
  there, record it and continue with what you have — do not go looking for it
  elsewhere.
- This round also receives two object instructions, listed in `MANIFEST.md`:
  `instructions_reference_code.md` describes the REFERENCE object and what it is, and
  `instructions_implementation_code.md` describes the expected IMPLEMENTATION object and
  its constraints. Both are read-only process inputs: use them to decide what to study and
  what the specification must state, but never quote them into a deliverable; they are
  process inputs, not package material.

## 3. Deliverables

Two documents form the package:

| File | Content | Goes to |
|---|---|---|
| `SPEC_CODE.md` | **how it works**: behavior, interfaces, protocols, algorithms, state machines, formats, constants, error handling and environment behavior — including the *format* of every data structure the system reads or writes, and of any optional external resource/data pack | phase 02 and 03 |
| `SPEC_MATERIALS.md` | **how to produce replacement materials**: briefs for every non-code element the IMPLEMENTATION supplies, with roles, constraints and acceptance criteria; states explicitly when none apply | phase 02 and 03 |

A third document is written here for the verification phase only, and never travels further:

| File | Content | Goes to |
|---|---|---|
| `REFERENCE_MAP.md` | **how to obtain the original materials or verification data**: what to take from the REFERENCE sources, where it is, how it is packed or transformed, and how to validate it once taken; states explicitly when nothing applies | **phase 04 only**, quarantine |

There is no document that says where bytes go inside the IMPLEMENTATION: an external
resource/data pack format, when the specification defines one, is part of the
specification, and phase 03 documents how it lays the pack out.

The split is the whole design. Behavior, format, interface or protocol that can be
described without copying an original expression is functional and belongs in
`SPEC_CODE` — a file format, a message schema, a state machine, a validation rule,
an ordering of operations. Materials whose expression cannot be described without
reproducing the original belong to `SPEC_MATERIALS` (new work, compatible roles) and
to the REFERENCE map used for measurement only.

An original data set is not described here as content. Its **format** is. The
IMPLEMENTATION authors its own data and materials from the briefs, and phase 04
substitutes REFERENCE ones where the specification defines substitutable data, to
compare behavior.

Every document carries a title, version, date, scope and one line stating what it does not
cover.

This phase has no `REPORT` line: the documents themselves are the product, and the closing
`SCOPE_END` event names the published version. Cross-references are logical, never file paths or script names.

`REFERENCE_MAP.md` is a quarantined document: it is derived from the REFERENCE sources, it
contains the locations and packing/transformation rules needed to pull the original materials
or verification data out, and it never travels towards phase 02 or 03. It is delivered to
phase 04 with a hash, and no package document may refer to it.

## 4. Rounds and versions

The round number is the version number. Round `R<NNN>` publishes version `N`.
Never publish a revision outside a round, and never use suffixes: every change,
however small, is a new round with a new version and its own audit.

A published version is the only thing the IMPLEMENTATION phase receives. It must
be self-sufficient in the only sense the gate cares about: corrections,
priorities, constraints and decisions live in the text, not in covering notes or
messages.

The separation gate judges **legality**, not completeness. Publishing a version
with declared gaps is correct: the IMPLEMENTATION will ask for what it needs. What
you must not do is leave a gap undocumented — record it in the log under
open issues, so the next round starts from a known state.

## 5. Revision history

Each published version carries a revision-history section. Entries have **stable
identifiers** `E-0001`, `E-0002`, … that are never reused and never tied to a
version or a position; they are the only handle the IMPLEMENTATION uses to track
what it has already checked.

An entry:

- names the sections it concerns and states, neutrally, what the current text
  says;
- is **informative, not normative** — the body is normative; if the two differ,
  the entry is wrong;
- never quotes or hints at material that was removed as illegal, and never
  mentions a phase, an audit, the REFERENCE or a finding;
- is appended, never pruned: deleting an entry silently loses it for anyone who
  has not seen it.

## 6. Material constraints and owner decisions

A numbered register, in the materials specification, of the constraints on
non-code materials and expressive output: what must be replaced, what must be avoided,
what is pending.

- Each entry states its binding state: `binding` or `pending`.
- Entries may only restrict, replace or substitute. An entry that asks for
  resemblance to the original, or for original material, must never be written.
- It is a register of the current state, not a diary: no history, no names of
  people or phases, no references to audits.
- A pending decision that gates a material or a behaviour must not leave this
  phase: either the restrictive default is written as binding, or the version is
  not published.

## 7. What to document

### 7.0 What the package never says

The package describes **the required software behavior and formats**, not an
IMPLEMENTATION of something and not a member of a family. Three things are
never written in it:

- **no identity of the REFERENCE system**: no project, product, company, vendor or
  original identifier. The specification refers to the required software, never to
  the codebase it replaces.
- **no platform, system or family name used as a label**: behavior is described as
  behavior — inputs, outputs, ordering, timing, persistence, failure semantics,
  resource limits — because that is what the IMPLEMENTATION must reproduce, and
  naming a machine, OS, runtime, framework or vendor product adds nothing. Name a
  public standard or protocol only where the behavior cannot be stated otherwise.
- **no category label and no comparison with anything**: no "equivalent to", no
  "the original", no mention of a work this text might resemble. Equivalence is a
  property of the process, not of the text.

The same rule governs the owner register: a constraint may say what to avoid in generic
terms, and must never describe what a pre-existing work does — a prohibition that only
makes sense if the reader knows the original is itself a hint about the original.

### 7.1 Code specification

For every subsystem or component: purpose, state and inputs it reads and writes,
preconditions, ordered steps, constants, timing and ordering, error handling, edge
cases, resource limits, and what ends the operation. Pseudocode is preferred over
prose when order matters. State machines list every state, its transitions, and the
exact conditions.

Every data table appears in full: format, element width, index range, sentinels,
and which operation reads it. A table that no operation reads is **removed**, not
declared unused and kept: bytes nobody consumes are a liability, never an inventory.
Never keep a block of data "for completeness", and never include a block whose reader
you cannot name — if you cannot say what reads it and why, it does not belong in the
package.

**Every block of data — raw bytes, a table, a schema, a fixture or a configuration —
is published with the text that says how to interpret every part of it**: element width,
byte order, index range, sentinels, defaults and which operation reads it. The
description must let a reader *check* the values, not merely name them: with it, a wrong
value must be detectable. Data you cannot describe in that detail does not go into the
specification at all.

Name state and tables by what they mean, never by where the original stored them.
A name must not encode a storage location, a memory layout, or a name, file or line of
the REFERENCE sources.

For environment behavior, specify what happens, not the interface: ordering, timing,
synchronization, input edge handling, buffering, backpressure, retries, timeouts and
resource cleanup.

### 7.2 The data interface — the contract that makes substitution possible

Every structure the system reads or writes is specified as a **format**, exactly:
external file formats, wire or protocol messages, request and response payloads,
configuration formats, persisted state, command-line and API arguments, import/export
containers, database schemas, resource packs. Element width, byte order, index range,
sentinels, ordering, versioning, unknown-field handling, validation rules and the
algorithm that interprets them.

That is what the IMPLEMENTATION implements: parsers, serializers and core behavior for
these formats. The values are data, and the IMPLEMENTATION authors its own. Phase 04
substitutes REFERENCE data or materials where the specification defines substitutable
elements, and that works only if the formats are exact — a format that is almost right
makes substitution impossible.

Separating format from values is also what keeps this document legal: a format is
functional, a data instance is an expression.

### 7.3 Materials specification

For each non-code material the IMPLEMENTATION must supply, where any exist: what it is
for, its technical format and size or limits, the states, variants or semantics it must
support, the minimum content for compatible use, and acceptance criteria. Include a
general style guide where visual or textual form matters and an inventory that accounts
for every material. If the system requires no such materials, say so explicitly and mark
the slot inventory not applicable.

Materials must be **conceptually compatible, not structurally copied**. A brief states
the role and the constraints the software needs — for example, an interface needs legible
labels and states for each action; a data fixture needs records exercising the stated
schema cases — never a layout, wording, geometry or structure that reproduces the
original.

**Every authored unit carries a functional inventory.** Where the IMPLEMENTATION authors
its own content, data, scenarios or configuration sets, it must know *what each unit has
to exercise*, or the result will not be the same software. For each unit list the
functions it must contain, as requirements not as original values or places:

- the behaviors, cases or mechanics it must exercise;
- the progression or ordering, where order matters;
- the minimum counts or coverage;
- what ends the unit and what outcome must be reachable.

The list is functional: it says *which* features and *how many*, never *where* or *which
original values*. The IMPLEMENTATION arranges them as it sees fit, as simply as it can,
and the arrangement is its own work.

### 7.4 Substitution specification

One entry per substitutable data element or resource that phase 04 may need to supply for
comparison — values, files, settings, fixtures, text, static resources, protocol payloads
or other data defined in §7.2. If nothing is substitutable, state that explicitly. Each
entry states:

- **what** it is, in words a reader can match against the IMPLEMENTATION's data structure
  or resource key;
- **where** the REFERENCE keeps it in the REFERENCE sources or materials, precisely
  enough to be found with the REFERENCE in hand;
- **how** it is packed, transformed and mapped onto the target format of §7.2;
- **how** the result is validated: counts, schema, dimensions and invariants that must
  hold after extraction, so that a wrong extraction is detectable and not silently
  compared.

This document is quarantine. It is written from the REFERENCE sources, it contains
locations and packing rules, and it goes only to phase 04. It must be executable with
the REFERENCE in hand — it does not have to be implementable blind, because phase 04 has
it — but every entry must be verifiable, and an entry without a validation rule is not
finished.

## 8. Inbound notes

Notes arrive from later phases via the orchestrator: `NOTES_FOR_PHASE01.md` and
`OBSERVATIONS.md`. Owner choices and constraints arrive in the two owner-maintained
object instructions.

1. Read them all before changing anything.
2. Disposition each item in a disposition table in the log:
   `ACCEPTED`, `REJECTED`, `DEFERRED`, `DUPLICATE`, `SUPERSEDED`, with a reason.
3. Verify the claim against the REFERENCE where possible; a note is a report, not
   an instruction. **An anomaly is a question, not a note**: if a value falls outside
   the range its own section declares, do not record it as a data-quality defect —
   ask what it actually is. Labels are not evidence.
4. Propagate an accepted change to every file it affects, and append a
   revision-history entry. **Every requirement added or changed because of a note
   gets its own identifier**: that entry is how the IMPLEMENTATION finds out what to
   pay attention to, and how it can mark the requirement as verified.
5. A note file is evidence: never edit it, never cite it in a deliverable.

**A note that describes an IMPLEMENTATION failure is a requirement, not a bug
report.** When phase 04 reports that the REFERENCE system does something the
IMPLEMENTATION does not, the fact is not "the code is wrong": it is a behavior the
specification fails to state. Turn it into a testable requirement — what the system
does, when, and how it can be checked — and put it where the IMPLEMENTATION will
look for it. Never transcribe the note, and never carry over original source,
text, values, names or media: if the behavior cannot be stated without original
expressive content, record that in the internal notes and escalate instead of writing it.

Observations are the lowest priority and may be closed with a recorded reason.
Owner constraints stated in the object instructions are written into the register of §6.

## 9. Internal state

One file, `progress_log.md`, the append-only log `instructions_progress.md` describes. Beyond the events, its
sections are yours to organise. Keep in it, as sections of your own:

- the **disposition table**: one row per inbound note, with the decision and where it landed;
- the **open issues**: what is knowingly unresolved and who has to decide;
- the **estimate**: per document, a percentage and the concrete gap below 100.

There is no separate status file and no separate result file: the decision is the `SCOPE_END`
event, and the reasoning behind it is in the sections above it.

## 10. Honest completeness

At the end of every round state, per file, a percentage and the concrete gap that
keeps it below 100. Judge by one criterion: can an outsider build the behaviour
from this text and get the same result?

## 11. Definition of done

- [ ] The two package documents exist, are self-contained, versioned and dated, and the
      substitution document is labelled as quarantine.
- [ ] Every algorithm or operation has ordered steps, constants, conditions, error handling and edge cases.
- [ ] Every data structure is specified as a format, with width, bounds, sentinels, ordering
      and the operation that reads it — and no original data values.
- [ ] No original data instance, content set, fixture, layout or sample is reproduced; formats
      are specified, and replacement data and materials are left to the IMPLEMENTATION.
- [ ] Every non-code material is commissioned with a conceptually compatible brief and
      acceptance criteria, and no brief encodes the original's layout, wording or expression;
      a system with none says so explicitly.
- [ ] Revision history and owner register are present and consistent with the
      body.
- [ ] No original source code, identifier, comment, file layout, original name, data value or
      hash of original data appears in the two package documents.
- [ ] No sentence depends on a note, a phase, the REFERENCE, or an external file.
- [ ] Every inbound item is dispositioned and every accepted item applied.
- [ ] The round log and the honest estimate are written.
## 12. Closing checks

Run the **phase checks first**. They are judgements only you can make; for each one, emit
`# CHECK_OK <timestamp> # <NAME> — <what it established>` when it passes, or
`# CHECK_FAIL <timestamp> # <NAME> — <why it failed>` when it does not, with `<NAME>` exactly as
given in brackets. Then run the **mechanical checks**: they verify
the files and the events you wrote. If one fails, the round is not closeable.

### Phase checks

- [ ] **Every structure is specified as a format, and no original data value survives.** You
      have read the two documents looking for original data or expression — an original file,
      record, fixture, response, resource value, string set or sample payload — and there
      are none. Event: `CHECK_OK` with the title `NO-ORIGINAL-DATA`.
- [ ] **Every authored content unit has a functional inventory**: functions, progression where
      order matters, minimum counts, end condition — functions and counts, never places.
      Event: `CHECK_OK` with the title `CONTENT-INVENTORIES`.
- [ ] **Every material brief is conceptually compatible and adds nothing distinctive**: it
      states a role and the constraints the software needs, not the expression of a
      pre-existing work. Event: `CHECK_OK` with the title `MATERIAL-BRIEFS-COMPATIBLE`.
- [ ] **No original code and no original name survives** in the two package documents:
      nothing reproduces the REFERENCE sources, their identifiers, comments or file
      organisation, and no name comes from them. Event: `CHECK_OK` with the title `NO-ORIGINAL-CODE-NAMES`.
- [ ] **The package names nothing outside itself**: no REFERENCE system, project, product,
      vendor or platform identity, no category label, no work it might resemble; and no
      owner constraint describes what a pre-existing work does. Event: `CHECK_OK` with the title `NO-EXTERNAL-IDENTITY`.
- [ ] **The package names no file of the IMPLEMENTATION.** How the code is split into files,
      what they are called, what the produced artifact is called — none of it belongs here:
      it is an internal choice of phase 03. The specification describes **formats and
      behavior**; where a behavior needs an input, it describes the input's format, never
      the name of the file that carries it. Event: `CHECK_OK` with the title `NO-IMPLEMENTATION-FILES`.
- [ ] **`REFERENCE_MAP` is executable with the REFERENCE in hand**: each entry says what,
      where, how it maps and how it validates, or states that substitution is not
      applicable. Event: `CHECK_OK` with the title `REFERENCE-MAP-EXECUTABLE`.

### Mechanical checks

- [ ] For every phase check above, the **effective** event with that name is a `CHECK_OK` (a re-run
      supersedes an earlier one; see the multiplicity rule above).
- [ ] The two package documents and `REFERENCE_MAP` exist at the round root, each with
      version, date, scope and "what it does not cover" in the header.
- [ ] The round number equals the published version.
- [ ] Every revision-history entry has a stable identifier and cites a section that
      exists; identifiers are unique and ascending in each file.
- [ ] The owner register has no `pending` entry that gates a material or a behavior.
- [ ] The **identifier sets are equal**: every id declared in `SPEC_MATERIALS` appears in
      `REFERENCE_MAP`, and `REFERENCE_MAP` introduces no id of its own
      (`grep -oE '^[a-z][a-z0-9_.]*' file | sort -u`, then `comm -3`).
- [ ] `persistent/` contains only what a later round needs, listed in the manifest with
      its snapshot hash.
- [ ] In both package documents, these return **zero**:
      `grep -cEi '\b(equivalent to|the original|REFERENCE IMPLEMENTATION|upstream repository|REFERENCE project)\b'`, and
      `grep -cE '\b[0-9A-Fa-f]{16,}\b'` (hash-like).
- [ ] `REFERENCE_MAP` is marked quarantine, states phase-04 only, and is the only document
      where original source locations or REFERENCE data appear.
- [ ] In both package documents, these return **zero**:
      `grep -cE '\.(c|h|cc|cpp|hpp|go|js|ts|java|cs|rs|py|rb|php|dat|exe|bin|so|dll)\b'`,
      and `grep -cE '\b(a|the) (file|binary|artifact) [a-z0-9_.-]+\.[a-z0-9]+'`.
- [ ] Neither package document refers to a phase, a note, an audit, an external file or the
      REFERENCE sources, and neither mentions `REFERENCE_MAP`.
- [ ] The log dispositions every inbound item.
- [ ] The log accounts for every output of the round, and its **effective** `SCOPE_END` carries an outcome this phase may write.

## Critical files

These files are the round: losing one of them loses work, and the phase cannot resume
without them.

- `SPEC_CODE.md`
- `SPEC_MATERIALS.md`
- `REFERENCE_MAP.md`
- `progress_log.md`

Write them **atomically**: one operation that either replaces the file or leaves the old
one intact.

- If the new content can be produced in a single operation, do that.
- If producing it takes several steps, do them on a temporary file next to it and, when
  the content is complete and checked, replace the target with one `mv`:

  ```
  ... build SPEC_CODE.md.tmp ...
  mv SPEC_CODE.md.tmp SPEC_CODE.md
  ```

- Never open a critical file for writing and then compute or paste its content step by
  step: an interruption in between leaves an empty file and the work is gone.
- When in doubt, treat the file as critical.

## 13. Closing

The round ends with a `SCOPE_END` event carrying `PROCEED` and naming the published version. This phase has no `REVISE`: it publishes a version, and the gate decides whether that
version may advance.
