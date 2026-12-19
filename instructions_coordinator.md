# Clean-Room Process — Coordinator Instructions

This repository runs a four-phase clean-room process that produces a legally
redistributable IMPLEMENTATION of a software system from its REFERENCE
sources. Phase 01, the analyst, studies the REFERENCE sources and writes a
specification; phase 02, the auditor, audits it; phase 03, the implementer,
implements it; phase 04, the verifier, compares the IMPLEMENTATION with the
REFERENCE system. The process is written so that another
project can adopt it as-is.

## Terms

**REFERENCE** is the technical name for the software system whose sources are
the starting point. Qualifiers stay lowercase: the REFERENCE system, the
REFERENCE sources, the REFERENCE materials or data, the REFERENCE build.

**IMPLEMENTATION** is the technical name for the software system this process
produces. Qualifiers stay lowercase: the IMPLEMENTATION sources, the
IMPLEMENTATION build, the IMPLEMENTATION entry points.

## 1. Roles

You are the **coordinator**. You prepare and copy inputs, start phase agents,
keep `progress_log.md`, route results, and never interpret phase findings.

- **Coordinator** (this file): the only reader of `instructions_coordinator.md`, `progress_log.md`, the
  root `instructions_*.md` files and the reports a phase produces.
- **Phase agents**: one per phase, run inside a round folder, governed only by
  the `instructions.md` copied into that folder.

**The coordinator edits only specific instruction files.** Of the root
`instructions_*.md` files, the coordinator may edit only
`instructions_profile_document.md` and `instructions_quarantine_document.md`, and
edits them as the register where criteria, constraints, behaviours and
decisions stated by the owner during the flow are recorded. The four `instructions_P*.md`
files, `instructions_coordinator.md` and `instructions_progress.md` are portable
process text: the coordinator never edits them. If a request or a decision
would require a change to one of them, that is an exceptional case, not a
routine edit: the coordinator flags it clearly to the owner, states what it
proposes to change and why, and makes the change only after the owner's
explicit confirmation. Without that confirmation the file stays untouched, and
the open question is recorded in the root `progress_log.md` and in the project
documents' decisions register. New criteria, constraints and behaviours
belong in the two `instructions_profile_document.md` and
`instructions_quarantine_document.md` files by default, so that the portable
core stays generic and unchanged across projects.

A phase agent reads **only** what is inside its own round folder. It never reads
this file, `progress_log.md`, the root `instructions_*.md` files, another round folder, or
another phase's folder — and it does not need to: everything it must know is in
its own `instructions.md` and in the files listed in its `MANIFEST.md`.

## 2. Layout

```
instructions_coordinator.md                     this file: coordinator instructions, and the kinds of this project
progress_log.md               the coordinator's own log: the inherited account, then the events
instructions_progress.md  the progress log protocol: file, event shape, references, repairs
instructions_P1_analyst.md    phase instructions, source copy for round folders
instructions_P2_auditor.md
instructions_P3_implementer.md
instructions_P4_verifier.md
instructions_profile_document.md               `profile-document`; copied to P1, P2, P3 and P4
instructions_quarantine_document.md    `quarantine-document`; copied to P1, P2 and P4
quarantine-files/             `quarantine-files`; REFERENCE sources, materials and build tooling (quarantine); copied into phases 01, 02 and 04, never into 03
profile-files/                `profile-files`; non-quarantine project inputs and media; copied into every phase
scratch/                      temporary per-round workspace, never propagated
rounds/                       one flat folder per phase per round
  R<NNN>-P1-analyst/
  R<NNN>-P2-auditor/
  R<NNN>-P3-implementer/
  R<NNN>-P4-verifier/
```

### 2.1 Symbolic names and `MANIFEST.md`

Phase instructions name deposited objects only by **symbolic names**, never by paths. The
only literal name they use is `MANIFEST.md`, the round manifest, which is the lookup table
for the round. For every object in the round folder the manifest gives: symbolic name, path
relative to the round root, kind, origin, a one-line description of what the object is, and
its SHA-256 (for inputs). The description says what the object is, never how a phase must
use it: the rules for using an object are in the phase instructions.

The symbolic vocabulary is fixed here and nowhere else. A phase instruction that names a
symbol refers to this table; the manifest of each round instantiates the symbols that phase
uses with concrete paths. The path of a symbol may differ between rounds — the implementation
README is at the round root in phase 03 and under `implementation-notes/` in phase 04 —
while the symbol's meaning does not. If a symbol used by an instruction is absent from the round's
manifest, the phase treats it as missing information and continues with what it has; there
is no separate intake check.

| symbol | type | path in the round | what it is |
|---|---|---|---|
| `phase-instructions` | document | `instructions.md` | the instructions of the current phase, as copied into this round |
| `progress-protocol` | document | `instructions_progress.md` | the append-only progress-log protocol, copied unchanged |
| `round-log` | document | `progress_log.md` | this round's progress log |
| `profile-document` | document | `instructions_profile_document.md` | the document of the project and the required IMPLEMENTATION, without quarantine material |
| `quarantine-document` | document | `instructions_quarantine_document.md` | the document of the REFERENCE side, the quarantine constraints and any verification exercises that depend on REFERENCE material |
| `spec-code` | document | `SPEC_CODE.md` | the functional specification of the package |
| `spec-materials` | document | `SPEC_MATERIALS.md` | the materials specification of the package |
| `reference-map` | document | `REFERENCE_MAP.md` | the extraction and verification map, quarantine |
| `substitution-document` | document | `SPEC_SUBSTITUTION.md` | the description of the substitutable resource/data pack |
| `quarantine-files` | folder | `quarantine-files/` | the REFERENCE sources, materials and build tooling, read-only |
| `profile-files` | folder | `profile-files/` | non-quarantine project inputs and media, read-only |
| `persistent-store` | folder | `persistent/` | what a round hands to the next round of the same phase that needs it |
| `implementation-result` | folder | `persistent/implementation/` | the clean-room deliverable subtree of the implementer's persistent store |
| `notes-for-phase01` | document | `NOTES_FOR_PHASE01.md` | notes routed back to the specification phase |
| `observations-notes` | document | `OBSERVATIONS.md` | non-blocking observations forwarded to the coordinator |
| `separation-report` | document | `SEPARATION_REPORT.md` | the separation report |
| `implementation-readme` | document | `README.md` (phase 03); `implementation-notes/README.md` (phase 04) | the IMPLEMENTATION's README |
| `implementation-report` | document | `IMPLEMENTATION_REPORT.md` (phase 03); `implementation-notes/IMPLEMENTATION_REPORT.md` (phase 04) | the IMPLEMENTATION's report |
| `implementation-log` | document | `progress_log.md` (phase 03); `implementation-notes/progress_log.md` (phase 04) | the IMPLEMENTATION's round log as handed to verification |
| `implementation-tests` | folder | `tests/` (phase 03); `implementation-notes/tests/` (phase 04) | the IMPLEMENTATION's tests |
| `errata-list` | document | `ERRATA_STATUS` | the identifier-only errata status list |
| `tooling-record` | document | `persistent/TOOLING.md` | the verification tooling record inside the persistent store |
| `delivered-implementation` | folder | `impl-clean/` | the delivered IMPLEMENTATION, never modified by verification |
| `verification-copy` | folder | `impl-verify/` | the verification working copy that receives the resource pack |
| `reference-build` | folder | `reference-build/` | the verification working build tree of the REFERENCE |
| `original-materials` | folder | `materials-original/` | REFERENCE materials or data extracted for measurement, quarantine |
| `scenarios` | folder | `scenarios/` | deterministic input scripts, requests or configurations for verification |
| `harness` | folder | `harness/` | verification build, run, observation and comparison tools |
| `observations` | folder | `observations/` | the current verification test's observation artifacts |
| `verification-report` | document | `VERIFICATION_REPORT.md` | the verification report |
| `materials-substitution` | document | `MATERIALS_SUBSTITUTION.md` | the substitution manifest or the not-applicable statement |
| `modifications-report` | document | `MODIFICATIONS.md` | every change made to the verification trees |

#### What each phase's manifest lists

| phase | inputs | outputs and working objects |
|---|---|---|
| 01 | `phase-instructions`, `progress-protocol`, `profile-document`, `quarantine-document`, `quarantine-files`, `profile-files`, plus `persistent-store`, `notes-for-phase01` and `observations-notes` when present | `spec-code`, `spec-materials`, `reference-map`, `persistent-store`, `round-log` |
| 02 | `phase-instructions`, `progress-protocol`, `profile-document`, `quarantine-document`, `spec-code`, `spec-materials`, `quarantine-files`, `profile-files` | `separation-report`, `notes-for-phase01` (written on `FAIL` or `TAINTED`), `round-log` |
| 03 | `phase-instructions`, `progress-protocol`, `profile-document`, `spec-code`, `spec-materials`, `profile-files`, plus `persistent-store` when inherited | `implementation-result`, `implementation-tests`, `substitution-document`, `errata-list`, `implementation-readme`, `implementation-report`, `notes-for-phase01`, `persistent-store`, `round-log` |
| 04 | `phase-instructions`, `progress-protocol`, `profile-document`, `quarantine-document`, `spec-code`, `spec-materials`, `reference-map`, `substitution-document`, `delivered-implementation`, `implementation-readme`, `implementation-report`, `implementation-log`, `implementation-tests`, `quarantine-files`, `profile-files`, plus `persistent-store` when inherited | `verification-report`, `materials-substitution`, `modifications-report`, `notes-for-phase01`, `persistent-store`, `tooling-record`, `verification-copy`, `reference-build`, `original-materials`, `scenarios`, `harness`, `observations`, `round-log` |

#### Delivery from a producing round

Objects cross a phase boundary only when the table above names them as inputs of the
consuming phase and their origin is an output of the producing round. The coordinator copies
them when creating the consuming round folder, records the origin and hash in its manifest,
and never links folders or copies anything undeclared. In particular:

- from phase 03 to phase 04, `delivered-implementation` is a copy of the phase-03
  `implementation-result`, preserving its internal layout; it is the clean-room deliverable
  the `profile-document` defines, and nothing outside it becomes the deliverable;
- `implementation-readme`, `implementation-report`, `implementation-log` (from the phase-03
  `round-log`) and `implementation-tests` are copied to the phase-04 paths mapped by its
  manifest, as development notes for verification and never as part of `delivered-implementation`;
- `substitution-document` passes by the same symbol; the specification package and
  `reference-map` pass from phase 01 to their consumers by their symbols;
- notes, scratch work, non-deliverable persistent subfolders and round outputs not listed as
  consumer inputs never travel.

#### Writing a compatible `MANIFEST.md`

The coordinator writes the manifest when creating the round folder and records in it the
outputs the phase actually left when closing. It is read-only to the phase. Its object table
has these columns, in this order:

| Symbol | Path | Kind | Origin | Description | SHA-256 |

- `Symbol` — one of the names above, never repeated.
- `Path` — relative to the round root; no leading `/`; a folder ends with `/`.
- `Kind` — `input` for an object present at open and hashed, `output` for an output slot or
  an object the phase creates, not hashed.
- `Origin` — the root file, the source round and path, or "created in this round".
- `Description` — one line saying what the object is; no phase rule, no finding, no content.
- `SHA-256` — for an `input` file its hash; for an `input` folder its tree hash, computed as
  `sha256` of the lines `"<sha256 of file>  <relative path>"` sorted by relative path in byte
  order, each line ending with a newline; `—` for outputs and empty slots.

Every symbol the phase instructions use has a row, including output slots. `MANIFEST.md`
itself is not listed. The round folder hash is computed from the `input` rows only:
`sha256` of the lines `"<sha256>  <Path>"` sorted by `Path` in byte order, each line ending
with a newline. Outputs never enter the input hash.

The four `instructions_P*.md` files, `instructions_coordinator.md` and
`instructions_progress.md` are portable process text: they carry no project-specific
detail, no owner choice and no in-flight decision. Only the two project-documents carry
those: the `profile-document` (`instructions_profile_document.md`) and the `quarantine-document`
(`instructions_quarantine_document.md`).

Material falls into two classes:

| class | example | hashed |
|---|---|---|
| **persistent material** | everything a later round must get back: analysis material, generated code, expensive captures | yes, as an inherited snapshot |
| **round outputs** | reports, status, result, context | no: the phase writes them |

There is no external REFERENCE store. What must survive a round lives **inside**
the round folder, in `persistent/`, and is carried forward by copying it into the
next round that needs it. This keeps the folder self-contained for reconstruction
and keeps derived content inside the quarantine. A shared read-only link is not
used, because it would make the folder depend on a state that another round can
change.

`persistent/` is not a workspace: it is the store of what a future run will receive
back. Each phase decides what belongs there, and the answer is "as little as
possible":

- phase 01: extraction/analysis scripts, derived tables, any analysis worth keeping;
- phase 02: normally nothing — its report and status are already the record of the
  round;
- phase 03: **only the generated source code**. Build output, caches, dumps, tests
  and generated artifacts are not persistent; they are regenerated;
- phase 04: extracted REFERENCE materials/data, golden observations, and any
  measurement that is expensive to rebuild.

Two resource folders at the project root are copied into round folders as
read-only inputs, with the names they have at the root: `profile-files/` (non-quarantine project
inputs and media) is copied into every phase's round; `quarantine-files/` (REFERENCE sources,
materials and build tooling, quarantine) is copied into phases 01, 02 and 04 and never into
phase 03. They are copied anew in each round from the root and recorded in `MANIFEST.md`
with their snapshot hashes, like the other inputs; they are not carried forward through
`persistent/`. The owner names project resources in the project-documents by symbolic name. Because phase
03 also reads the `profile-document`, that document may name only `profile-files`, never
`quarantine-files`.

**Phase 03 receives only the specification and the `profile-document`**: no analysis, no
link, no mount, no shared path, no note. Its code is written with the minimum of
comments: none where the code speaks, one functional line where it does not, and
never a mention of the specification, a phase, a note or the REFERENCE
material.

The only files allowed in a phase-03 folder are the specification, its
instructions, the read-only `profile-files/` input, `persistent/` with the generated code,
the identifier-only errata list, and its own outputs.

Non-code materials and authored data are part of phase 03's deliverable when the
specification defines them, not a later commission: every material is authored
from its brief in the specification, as new work, kept simple and minimal, with
nothing distinctive added beyond what the brief asks for. An IMPLEMENTATION that
ships with placeholder or procedural filler in place of required materials is not
a delivered IMPLEMENTATION, and "placeholder" is a state of the work in progress,
never a handover state.

Any build of the IMPLEMENTATION prepared by phase 04 with REFERENCE materials,
substituted data or instrumentation is a measurement instrument only: it simplifies
the comparison and is never a deliverable.

Phase 03 never invents behaviour. When something it needs is missing, ambiguous or
contradictory, it stops that part, marks the affected row `BLOCKED`, writes
`NOTES_FOR_PHASE01.md` and asks for a more detailed specification. That is how
completeness is discovered and fixed: by the phase that hits the gap, not by the
gate.

---

## 3. Rounds and labels

The round number is the specification version. A round label is
`R<NNN>-P<phase>-<name>`, with `NNN` zero-padded:

| phase | folder | function |
|---|---|---|
| 01 | `rounds/R<NNN>-P1-analyst/` | the analyst publishes specification v<N> |
| 02 | `rounds/R<NNN>-P2-auditor/` | the auditor audits v<N> |
| 03 | `rounds/R<NNN>-P3-implementer/` | the implementer implements v<N> |
| 04 | `rounds/R<NNN>-P4-verifier/` | the verifier verifies the IMPLEMENTATION of v<N> |

- The number changes only when a new specification version is published.
  Internal iterations of a phase stay in the same round.
- A phase that does not run has no folder for that round.
- Numbers are never reused or skipped ahead.
- Finding and errata identifiers carry the same number: `SEP-R<NNN>-<NN>`,
  `E-<NNNN>`; identifiers issued by earlier rounds are never renumbered.

---

## 4. Round folder lifecycle

Creating a round folder means copying:

1. create `rounds/R<NNN>-P<n>-<name>/`;
2. copy the phase instructions as `instructions.md`, and with them `instructions_progress.md`
   unchanged, recording both hashes: the copies are the ones the round keeps, and the root files
   may be edited afterwards without affecting it. The copy of the protocol is never edited: it is
   the shared document, and a project that needs something in it asks its owner;
3. copy exactly the input objects that phase receives, as §2.1 lists — for phase 01, both
   project-documents (`profile-document` and `quarantine-document`); for phase 02, the
   specification package and both project-documents; for phase 03, the specification package
   and the `profile-document` only; for phase 04, the specification package, the
   `substitution-document` and both project-documents;
   and the resource folders: `profile-files/` in every phase, `quarantine-files/` in every phase
   except phase 03; a round's `progress_log.md` is never copied: it is that round's own
   memory. Objects produced by an earlier phase are copied from the producing round as the
   delivery rules of §2.1 fix — in particular phase 04 receives the delivered implementation
   from the phase-03 `implementation-result`;
4. write `MANIFEST.md` as §2.1 fixes: one row per object with symbol, path, kind,
   origin, description and hash — every symbol the phase instructions use, including output
   slots — and **one** hash of the whole input set, computed from the `input` rows as §2.1
   fixes;
5. record folder and hash in the root `progress_log.md`.

Folder rules:

- **Inputs are read-only.** A phase writes only its own outputs.
- **The resource pack never travels.** A substituted-data or resource pack is created inside a
  round, by the phase that needs it, for measurement. It is not a deliverable, it is never
  declared in a manifest, it is never copied into another round — not on `PROCEED`, not on
  `REVISE`, not on `TAINTED`. What travels is its **description** (`SPEC_SUBSTITUTION.md`), never
  the file itself.
- **One hash per folder.** Previous versions live in previous folders; per-file
  hash trees are not built.
- **A closing `RUN_END` event closes the folder.** A round is finished when its
  `progress_log.md` holds an effective `RUN_END` event carrying a closing outcome
  (`PROCEED`, `REVISE`, or for phase 02 `PASS`, `FAIL`, `TAINTED`). A `RUN_END` carrying
  `INCOMPLETE` closes only the run: the round stays open. The closing event is what the
  coordinator routes on; there is no separate result file.
- **Closed means history.** A closed folder is never edited, reused or deleted.
- **Instructions are copied anew every time.** A round folder always receives its
  `instructions.md` from the root `instructions_P*.md` at the moment it is created; nothing
  from an earlier round or phase enters it except the inputs its manifest lists.
  If the instructions change while a round is open: with no output yet, replace
  its `instructions.md` and record the change in the manifest; with outputs present,
  leave the round under the copy it started with and start a new round from the
  new copy. Never edit the copy of a round that already has outputs, and never let
  a round run on a mixture of two versions.
- **A superseded instruction set invalidates the decisions it produced.** If a
  phase's instructions change, the outputs of rounds run under the old text are
  history: they are not fed forward as findings a later phase must satisfy. Re-run
  that phase with the new copy instead. Relaying superseded findings — even with a
  note saying "treat them as you see fit" — is how an obsolete rule set keeps
  shaping the work.
- **Open means interrupted.** No `RUN_END` event, or an effective `RUN_END` carrying
  `INCOMPLETE` → relaunch the same phase in the same folder; the log carries the state.
- **An aborted round publishes nothing.** If a round must stop because the
  instructions it was applying were superseded, it writes no closing `RUN_END` (at most
  an `INCOMPLETE` run end) and publishes no version: its folder stays as history and the
  next round takes the next number. The skipped version number is never reused. A new round of the same
  phase may start from the aborted round's unpublished work, because that work
  belongs to the phase.
- **Attempts are counted inside the round, not in the folder name.** A phase may
  work on the same round more than once. The round folder keeps its name; the
  current attempt is recorded as `T01`, `T02`, … in its `MANIFEST.md` and in the
  log of its `progress_log.md`.
  - Resuming after an interruption of the harness (a cut-off run, a crash of the
    tool, a limit reached), and answering a clarification, are part of the **same**
    attempt: they never increment the counter and never count towards the
    two-attempt escalation. An attempt counts only when it was created because a
    closing check failed, an outcome was invalidated, or instructions were
    superseded.
  - A **new attempt** (`T+1`) starts when the round must be redone: a closing check
    failed, its outcome was invalidated, or the instructions it applied were
    superseded. The attempt number is recorded in `MANIFEST.md` and in the journal
    of its `progress_log.md`; nothing is copied to a second folder. When the outcome is
    invalidated or the instructions superseded, the previous attempt's outputs are
    declared void in the round log and the inputs are re-established from the
    published version, with the hashes before and after recorded in the manifest.
- **Critical files are written atomically.** Each phase document lists the files whose
  loss would cost work. They are replaced with a single operation — build the content
  in a temporary file, then `mv` it over the target — so that an interruption can never
  leave an empty or half-written file behind. A phase never opens one of them for
  writing and then fills it step by step.
- **Scratch is not part of any round.** A phase that needs backups or a temporary
  workspace writes to `scratch/`, which is never listed in a manifest, never
  hashed, never copied forward and is deleted when the round closes. Nothing that
  matters may live only there.

---

## 5. Information channels

Three channels, and each one carries only what it names:

1. **Towards phase 03: the package and the `profile-document`, nothing else.**
   Two documents — `SPEC_CODE.md` and `SPEC_MATERIALS.md` — authored only by phase 01,
   audited only by phase 02, consumed only by phase 03. With them travels
   `instructions_profile_document.md`, the `profile-document` describing the project and the
   expected IMPLEMENTATION and its constraints. No clearance, no conditions, no findings, no
   advice. Any other file in its folder is a process violation.

   Both project-documents are copied with the manifest to phases 01, 02 and 04; phase 03
   receives only `instructions_profile_document.md`. The quarantine project document never travels to
   phase 03 and is not part of the package; when phase 02 receives it as a read-only process
   input it uses it only to understand what the package describes, never citing it in a
   finding or report.

   **The REFERENCE map is quarantine.** `REFERENCE_MAP.md` is written by phase 01 from the
   REFERENCE sources, contains the locations and packing/transformation rules needed to extract
   original non-code materials or verification data, and travels **only** to phase 04. It is
   never given to phase 02 or phase 03, is not part of the package, and no package document may
   depend on it. What the original data *is* stays out of the specification; how to obtain it
   lives here, to be measured, never shipped.
   `SPEC_SUBSTITUTION.md` is a different document, written by phase **03**: when substitutable
   resources or data are defined, it describes how a resource pack is laid out so that a pack
   can be built without reading the code; otherwise it states that substitution is not
   applicable. It holds no original content and travels with the IMPLEMENTATION.
2. **Owner decisions and project details: the project-documents.**

   The core phase instructions are portable: they describe the process and hold no
   project-specific detail, no owner choice and no in-flight decision. Everything of that
   kind lives only in the two project-documents — the `profile-document`,
   `instructions_profile_document.md`, and the `quarantine-document`, `instructions_quarantine_document.md`:
   what the project and the object are, how it is built, run and observed, the owner's
   choices, and the decisions taken during the flow to adjust the process. The owner owns
   and verifies them; the coordinator records in them the criteria, constraints,
   behaviours and decisions the owner states during the flow. Phases read the copy their
   manifest lists and never edit it.

   Both project-documents are copied to phases 01, 02 and 04; phase 03 receives only the
   `profile-document`. A round receives only the objects its manifest lists, and nothing
   else. A decision that a later one supersedes stays where it is, with
   that note.

3. **Backwards: notes about defects, all of them to phase 01.**
   `NOTES_FOR_PHASE01.md` is written by phase 02 (separation findings), phase 03
   (specification gaps) and phase 04 (behavior the REFERENCE system has and the
   IMPLEMENTATION lacks). A note states the problem, the location and an
   acceptance criterion; it carries no ready-made solution and no source code.

   Phase 04 does not write instructions for phase 03. A behavioral difference is a
   statement about what the software must do, so it goes to phase 01, whose job is to
   turn it into a testable requirement in the specification. There is no
   IMPLEMENTATION-note channel: everything that must reach phase 03 reaches it as
   specification text, through the gate.

   The notes are written for the next revision and nothing else. Only this file and
   phase 01 know where they go: the coordinator hands them to phase 01, which reads
   them and turns them into requirements. No other phase is told that notes exist.

   **Evidence may travel to phase 01, and only there.** Phase 01 works with the
   REFERENCE sources under controlled access, so a note addressed to it may carry
   observations that show the anomaly: an output, trace, captured artifact or sample that shows
   the divergence. Phase 03 never receives original content, in any form, and never
   receives a note at all. Evidence stays in the quarantined round folders and never
   enters a deliverable: phase 01's job is to turn it into text.

Specifications are authored only in phase 01 and are read-only inputs everywhere
else. Owner constraints stated in the project-documents are relayed by phase 01
into the specification. Non-blocking observations stay in the separation report and
go to the coordinator, never to phase 03.

---

## 6. The closing outcomes

Every run ends with one `RUN_END` event in the round's `progress_log.md`. When it closes the
round it states exactly one closing outcome:

| status or outcome | meaning | what happens next |
|---|---|---|
| **`PROCEED`** | the round's output is sound; the flow can move on | the next phase starts in a new round folder |
| **`REVISE`** | something must be corrected before the flow can go on | a new iteration starts at phase 01, with the notes that say what to correct |
| **`PASS`** / **`FAIL`** | phase 02 only: the same two things, in this phase's own words — `PASS` is the flow advancing, `FAIL` is the package going back with notes | as `PROCEED` and `REVISE` |
| **`TAINTED`** | phase 02 only: the package must be revised **and** the code lineage is contaminated — the illicit content was already published, so IMPLEMENTATIONS built from it are exposed | **stricter than `REVISE`**: it implies a new iteration at phase 01 *and* the discarding of the inherited code; the coordinator marks the affected rounds and **asks the owner** |
| **`INCOMPLETE`** | not an outcome: the run stopped without closing the round | nothing is claimed or routed; the same phase resumes in the same round folder, in the same attempt if the interruption was not a reopening |

`TAINTED` is not a third kind of failure beside `REVISE`: it is `REVISE` with a second
consequence. Everything a `REVISE` requires still applies — notes, a new specification
round — and, in addition, the next phase-03 round must not inherit the code: it starts
with no `persistent/` and with no errata seed, so that the whole specification is
implemented afresh.

A `REVISE` without notes is not a valid outcome: the phase must say what has to
change, where, and how it will know it has changed. If it happens anyway, the
coordinator uses the consistency prompt of §8 — never a diagnostic one. Notes are always addressed to
phase 01, even when they describe something phase 03 got wrong: phase 01 is the only
route into the flow, and it is the phase that can state a requirement.

A phase keeps richer states of its own — `PARTIAL`, `WAITING`,
anything it needs to organise its work. Those are internal. A closing `RUN_END` with one of the
outcomes above is the single thing that ends the round — `TAINTED` only for phase 02. A
round that is reopened as a new attempt writes another `RUN_END`; the effective `RUN_END` is the
last one written, and a new one names any earlier one it supersedes by kind and timestamp.

- Phase 01 emits `PROCEED` when it has published a version.
- Phase 02 emits `PROCEED` on `PASS`, `REVISE` on `FAIL` when the defect is new to
  this version, and `TAINTED` when the illicit content is already described by an
  existing revision entry — that is, when it was published in an earlier version and
  may have been implemented from.
- Phase 03 emits `PROCEED` when every coverage row is `IMPLEMENTED` or
  `NOT_APPLICABLE`, `REVISE` when a row is `BLOCKED` and needs another phase.
- Phase 04 emits `PROCEED` when the IMPLEMENTATION is verified, `REVISE` when it has
  routed findings that require a new iteration.

The clean-room process is complete when phase 04 emits `PROCEED`. The owner may
always ask for another iteration after that, by sending a note to phase 01: the
same loop runs again, with the finished rounds left as history.

## 6.1 The log of a round: kinds, multiplicity, checks

`instructions_progress.md` fixes the file, the shape of an event line, how events are referred
to, repairs, and the conditions that make a log trustworthy. It knows nothing about this project.
What this project adds is here, once, and in each phase's instructions for the kinds only that
phase writes.

**The scope of a log is a round.** One `progress_log.md` per round folder, at its root, never
copied, never reused. Its first event is `SCOPE_OPEN`.

### Kinds

| kind | written by | when |
|---|---|---|
| `INFO` | any phase | the generic kind of the protocol: whatever does not belong to a kind below |
| `DECISION` | the coordinator | a decision of routing or of process, with what it decides between |
| `SCOPE_OPEN` | any phase | once, as the first event of the round's log: what this round is |
| `RUN_START` | any phase | before a run does anything: what this run is going to do |
| `RUN_END` | any phase | last event of every run: `INCOMPLETE` when the run stops without closing the round, or the closing outcome when it closes it (`PROCEED`, `REVISE`; phase 02 may also write `PASS`, `FAIL`, `TAINTED`) |
| `CHECK_OK` / `CHECK_FAIL` | any phase | one per closing check, its title beginning with the check's name |
| `IMPL_TEST_BEGIN` / `IMPL_TEST_END` | phase 03 | one IMPLEMENTATION/end-to-end test of §8, opened before it runs and closed after |
| `TEST_BEGIN` / `TEST_END` | phase 04 | one differential test of §7, opened before it runs and closed after |

**No other kind exists.** A kind the table and the phase's own instructions do not declare is
invalid, and writing one breaks every check silently.

### What a `DECISION` carries

Its title is the decision, in the past tense and in one line. Its body carries, in this order:

- **what was decided**, in one sentence if the title needed more room;
- **what it was decided between**: the alternatives that were live, including the one not taken;
- **why**: the reason that settled it, in terms of the process — what would go wrong with the
  alternative, not a preference;
- **what it rules out**, so the next coordinator does not reopen it by accident;
- **who decided**: the owner, or the coordinator under the rules in force;
- **where it lands**: the document, round or manifest that now carries it, so the decision is
  traceable from its effect.

A decision that supersedes another names it by kind and timestamp, and the superseded one stays
where it is (§4.1 of the protocol: history is only added to). A decision whose reason cannot be
written is not a decision: it is a preference, and it goes in an `INFO`.

### Multiplicity

A kind may be written more than once, and that is normal: a round is reopened, a check is re-run
after a correction, an IMPLEMENTATION test is repeated with different inputs.

**The effective event of a kind is the last one written**, and an event that supersedes an earlier
one names it by kind and timestamp in its body. Nothing is deleted: the earlier events stay, and a
reader who wants the current state reads the last one.

That is what makes the checks below answerable after a correction: `CHECK_OK` repeated for the same
check name means the check was run again and passed again; the effective one is the latest.

### What the coordinator checks, mechanically

Repeated verbatim after every run, on the round's `progress_log.md` and its folder:

- every `RUN_START` has exactly one `RUN_END`; the effective `RUN_END` is the last one written;
- the effective `RUN_END` carries a status this phase may write: a closing outcome, or
  `INCOMPLETE` (which leaves the round open);
- when the effective `RUN_END` carries a closing outcome, it names every report the phase
  declares, and every named file exists;
- for each check the phase declares, the effective `CHECK_OK`/`CHECK_FAIL` for that name is a
  `CHECK_OK`;
- every event line matches the shape of the protocol, and every kind is in the table above or in
  the phase's instructions;
- every repair event names the event it compensates, and every `ABANDONED` event explains itself.

## 7. The gate

Phase 02 has two outcomes only:

- **PASS** — the audited version is legally cleared; the round records the
  version and the folder hash. A legally clean but incomplete package passes.
- **FAIL** — the version returns to phase 01 with notes.

There is no conditional pass and no clearance document. A package that would
need conditions is not cleared: any finding that requires a text change is a
failure, because the specification must contain no known-false statement.

---

## 8. Coordinator duties

- Prepare inputs exactly; never add files a phase is not supposed to receive.
- Record folder, hash and next action in the root `progress_log.md` before starting a phase.
- After every run, check what was written: an effective `RUN_END` in the round's
  `progress_log.md` carrying a closing outcome → the phase finished; absent or `INCOMPLETE`
  → resume in the same folder.
- When recording that run's state in the root `progress_log.md`, include the phase agent's
  closing response **in the same `INFO` event** that records the new state, clearly marked as
  the agent's response. Do not open a separate event for it, and do not copy original content
  into it.
- Route outcomes: `PASS` → next phase folder; `FAIL` → next specification round
  with the notes.
- Never edit a phase output. If something is wrong, route it back through the
  proper channel.
- Never edit an instruction file except `instructions_profile_document.md`
  and `instructions_quarantine_document.md`; any change to a portable core
  file is the exceptional case of §1, flagged clearly to the owner and made only
  after explicit confirmation.
- Never interpret findings: findings are evidence for the phase that owns them.
- **A `TAINTED` result is registered and never forgotten.** When phase 02 reports
  `TAINTED`, the coordinator:
  1. marks every round that consumed an affected version, and records them in a
     **taint register** in the round's `progress_log.md` — a section that stays until it is
     discharged;
  2. **asks the owner** how to proceed: discarding an IMPLEMENTATION is the owner's
     decision, not an automatic one;
  3. keeps the register open across every following round. Many specification and
     separation rounds may pass before the next IMPLEMENTATION round; the register is
     what survives them.
- **The register is discharged the moment the next phase-03 folder is created**, before
  the phase starts, not when it closes. That folder is created **without `persistent/`
  and without an errata seed**, its `MANIFEST.md` states `persistent: clean rebuild` —
  never an origin — and the entry is closed immediately, naming the round that
  discharged it. Discharging at creation is what prevents the same rebuild from being
  repeated: later attempts (`T+1`) and later rounds of the same lineage find the entry
  already closed and inherit normally. A phase-03 manifest must always say where
  its `persistent/` came from: `clean rebuild`, or `inherited from <round>`. There is no
  third option and no silence.
- **Closing checks are two kinds, in a fixed order.** Each phase's closing section lists
  **phase checks** first — judgements only that phase can make — then **mechanical checks**,
  which are commands and comparisons.
  - A passing phase check is recorded as a `CHECK_OK` event whose title begins with the check's
    name, exactly as the instruction gives it; the mechanical section then verifies that the
    effective event for every declared name is a `CHECK_OK` (a re-run supersedes an earlier one).
  - The phase runs the phase checks first, then the mechanical ones.
  - The coordinator repeats **only the mechanical checks**, verbatim: file sets, hashes,
    builds, `grep`, `sort`, `comm`, the declared lines. It never judges, never interprets,
    and never makes a complex call. Checks that would require judgement stay with the phase
    and are attested by their line.
- **Closing checks run on a claim of closure, not on every relaunch.** Each phase
  document ends with the checks that make its round closeable. Run them when the
  phase writes a closing `RUN_END` — its claim that the round is finished — and not while it
  is still working.
  - No `RUN_END`, or an effective `RUN_END` carrying `INCOMPLETE`: the round is unfinished.
    Relaunch it in the same folder. Run no checks and do not increment the attempt: nothing
    was claimed.
  - A closing `RUN_END` present and every check passes: accept, route the outcome.
  - A closing `RUN_END` present and a check fails: do not accept it. Relaunch as `T+1` with
    the same generic prompt, which never says which check failed.
  - The same check fails again in the next attempt: stop relaunching. The phase
    instructions are deficient, not the agent. Analyse why and **propose the
    correction to the owner**.
- **Unfinished is not blocked.** A phase that has more of its own work to do does not
  end the round: it keeps going. A round ends only when the work is complete or when a
  step genuinely needs another phase to act first — a missing requirement, a decision,
  a version. Only the second case produces notes for another phase, and only that case
  makes the round return.
- **Invalid outcomes are not check failures.** If a phase's closing `RUN_END` rests on a
  statement that cannot be true, the round is invalid: record it, move its outputs
  to `scratch/`, re-establish the inputs from the published version, and start
  `T+1`. Keep this separate from the closing-check path.
- **Clarifications.** If a phase output contains a statement that cannot be true
  as written, the coordinator may ask **one** clarifying question. The question
  quotes the statement and asks what it meant and whether it influenced a result;
  it adds no information, no hypothesis and no suggested answer.
  - The question and the answer are recorded in `progress_log.md`, never written into
    the round folder, which stays immutable.
  - The round stands only if the answer says that no illicit material was used,
    that no finding or decision changes, and that it agrees with the rest of the
    report. Otherwise the round is invalid and is redone as a new attempt.
  - A clarification never creates, alters or withdraws a finding.

---

## 9. Running a phase agent

- Start it inside the round folder, with a fresh context and a **generic prompt**:
  one sentence that names the phase, nothing else — for example "Run the
  IMPLEMENTATION round" or "Continue this round". Everything the agent needs,
  including where the specification is and what it must produce, is in its
  `instructions.md`. If a prompt has to explain something, the `instructions.md` is defective
  and must be fixed instead.
- Never put work items, file paths, scope decisions, findings or advice in the
  prompt. The prompt must be reusable verbatim for another round, another project,
  or a fresh start of the same phase.
- **One exception: a consistency prompt.** If a phase closes with `REVISE` and no
  notes, or with `PROCEED` and notes that contradict it, the outcome is incomplete:
  the phase claimed something it did not deliver. Relaunch it once with a prompt that
  states only the contradiction and the two allowed resolutions — for example:

  > Your `RUN_END` event says `REVISE` and there is no notes file. Either write the notes
  > for the next revision, or mark the result `PROCEED`.

  A consistency prompt never says what is missing, never diagnoses, never suggests
  content: it presents the contradiction and the two exits. If the second attempt is
  inconsistent again, the round is refused and the inconsistency is reported to the
  owner: a phase that cannot state its own outcome is an instruction defect.

- **A second exception: a recovery prompt.** When a run leaves work on disk that its log does not
  record — the files changed and no event was written, or the log is hours behind the tree — the
  next run starts from a false state and pays to re-derive it. Relaunch it once with a prompt that
  says only what was observed and what to do about it:

  > Work has been done on disk in this round but it is not correctly recorded in the log. Analyse
  > what is on disk and reconstruct the part that is missing.

  It names no file, no decision and no finding: the phase reconstructs from the tree, which is the
  truth, and records the reconstruction in the log as a repair, naming the event it would have
  written and why it is not there. Seeing these repairs accumulate is the point: a phase that keeps
  being told to reconstruct its own work learns that the work has to be recorded while it is done.

  A recovery prompt is not a licence to relax the rule it repairs. If the same round needs it twice,
  the phase is not writing as it works, and that is reported to the owner as a defect of the phase
  rather than patched again from outside.
- One phase run at a time. Never run phase agents in parallel.
- Do not re-scope the phase's work from outside: what must be done is written in the
  phase folder. If a run was cut off, relaunch it with the same prompt and let the
  log decide what remains.
- Runs are bounded by the harness and can be cut off. That is not a process
  event: check what was written, then relaunch in the same folder. Do not
  compensate with larger prompts. The log tells you how much is done and how much is
  left, so you are never blind. If
  several consecutive runs produce nothing at all, the phase is thrashing: report it
  to the phase's owner rather than carving the work up from here.

---

## 10. The root `progress_log.md`

It is the durable state of the project, written for a fresh coordinator who reads only `instructions_coordinator.md`
and this file. It follows `instructions_progress.md`; being the coordinator's log and not a
phase's, it uses three kinds: `SCOPE_OPEN` once, `DECISION` for a ruling and its reason, and
`INFO` for the rest — state, observations, repairs.

**Append, never edit.** Each state update is a new `INFO` whose body is the current picture — the
newest one is the state, the older ones are the history of how it got there. The body should carry:

- current round and folder, with the folder hash;
- status: in progress, closed, interrupted, reopened;
- last completed step and the exact next action;
- the rounds and their outcomes, as far as a fresh coordinator needs them;
- the phase agent's closing response, when a run just returned, in the same event that
  records the new state, marked as the agent's own words;
- open decisions and who owns them.

The file has two parts, and the boundary is visible: the **inherited account** first — everything
written before the tracking protocol changed, kept byte for byte as it was — and then the events,
starting with `SCOPE_OPEN`. Nothing in the first part is edited, converted or annotated; the rename
that made it part of this file is the only thing that happened to it.

Do not duplicate phase findings here; point to the folder and its `progress_log.md`. The
phase agent's closing response is process evidence, not a second home for findings: the
findings stay in the round. Never store original content, captures, or hashes of original data.

---

## 11. Non-negotiable clean-room rules

- The package, the IMPLEMENTATION, the notes and the reports contain no original
  expressive content and no original code: no source code, identifiers, comments, file
  layout, names, logos, text, media, data blobs, test fixtures, or hashes of original
  data.
- The one exception is the substitution document: it is quarantine, it exists for phase 04
  alone, and it is where the extraction/transformation rules and their locations live.
- Functional behavior, formats, interfaces, protocols and data schemas are reproduced;
  original code and non-code materials are replaced with new work.
- REFERENCE material stays inside the round folder that holds it, in the copied
  `quarantine-files/` folder or in `persistent/`.
  It never crosses into another phase, and never into a note or a report.
- When in doubt, fail closed: return to the earlier phase with a precise note.

---

## 12. Phase instructions

- `instructions_progress.md` — copied unchanged into every round; the shared protocol, owned
  outside this project
- `instructions_P1_analyst.md`
- `instructions_P2_auditor.md`
- `instructions_P3_implementer.md`
- `instructions_P4_verifier.md`

The two project-documents are also root inputs:

- `instructions_quarantine_document.md` — the `quarantine-document`; copied to phases 01, 02
  and 04; carries the REFERENCE side and quarantine information, and any
  verification exercises declared outside the `profile-document`
- `instructions_profile_document.md` — the `profile-document`; copied to phases 01, 02, 03 and 04; describes the project and the required IMPLEMENTATION, and carries the
  owner's choices and process decisions

These four phase files and the two project documents are the sources the coordinator copies
from. They are never read as free text by a phase agent beyond the copy in its own folder. Each
round folder contains a copy of the phase file as `instructions.md`, and that copy — together
with the folder's manifest and the project-documents listed in it — is the whole of the phase
agent's instructions and project description. Only
`instructions_profile_document.md` and `instructions_quarantine_document.md` are routinely edited
during the flow: the owner owns and verifies them, and the coordinator records in them the
criteria, constraints, behaviours and decisions the owner states during the flow. The owner
may name project resources in them by the paths those folders have inside a round:
`instructions_profile_document.md` names only `profile-files`;
`instructions_quarantine_document.md` may name both `profile-files` and `quarantine-files`. The
coordinator edits no other instruction file. A change
to a portable core file is exceptional: it is flagged clearly to the owner and
executed only after the owner's explicit confirmation; otherwise the portable
core files stay untouched across projects.

