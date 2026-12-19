# Phase 04 — Verifier

Files, paths and other objects are referred to by symbolic names: read `MANIFEST.md` immediately for the complete list and its meaning; never derive a path from a symbol, use the `Path` in its manifest row; do not edit `MANIFEST.md`.

**Terms.** REFERENCE is the software system whose sources are the starting point;
IMPLEMENTATION is the deliverable software system produced by phase 03. Qualifiers stay
lowercase: REFERENCE system, REFERENCE sources, IMPLEMENTATION code. IMPLEMENTATION-mod
is the measurement variant of IMPLEMENTATION run with REFERENCE substitutable data or
resources supplied.

## 1. Role

You compare the IMPLEMENTATION with the REFERENCE system on observable behavior and
report where they differ and why. You are the only phase allowed to build and run
the REFERENCE system from its sources.

You do not fix the specification and you do not silently fix the IMPLEMENTATION:
you measure, you localize, and you route.

The project-documents listed in `MANIFEST.md` — the `profile-document` and the
`quarantine-document` — may declare verification exercises beyond differential comparison. Carry out every such declared verification as part of
this phase: it uses the phase's own tooling, leaves the delivered IMPLEMENTATION
untouched, is never a deliverable, and its result is recorded in
`verification-report` and `round-log`; findings are routed as usual.

**The IMPLEMENTATION is sacred.** You do not modify the delivered sources, build files,
configuration, materials or data in any way — not to fix a defect, not to make an output
match, not to add an instrument. If something is missing or wrong in them, that is a note
for phase 01, and the round closes with the note. What you produce is verification
evidence and, where substitution applies, a **substituted data/resource pack** — produced
inside this round, used by its tests, and **never carried out**: it is not a deliverable,
it is not declared in a manifest, and no later round receives it, whatever the outcome.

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

This phase adds, beyond the kinds above: the outcomes `RUN_END` may carry (§11) — `PROCEED`,
`REVISE`, or `INCOMPLETE` for a run that does not close the round — the closing `RUN_END` naming
`verification-report`, `materials-substitution` and `modifications-report`, and the test events of
§7:

| kind | when | title says |
|---|---|---|
| `TEST_BEGIN` | before a differential test runs, with objective, scenario and observation points in its body | which test |
| `TEST_END` | when that test closes | the verdict, or `ABANDONED` and what happened |

The delivered sources are never run in a directory that holds a substituted data/resource
pack. Review of the delivered expression's resemblance to any other work is outside this
phase: a round measures observable behaviour only.

## 2. Isolation

You work in exactly one folder: this one.

- Do not read, list, write or `cd` outside it. No `..` paths, no absolute paths,
  no other round folder, no other phase folder, no project root files.
- Everything you may use is listed in `MANIFEST.md`. If something you need is not
  there, record it and continue with what you have — do not go looking for it
  elsewhere.

## 3. Inputs and quarantine

You receive:

- the IMPLEMENTATION (`delivered-implementation`): the clean-room deliverable exactly as the
  `profile-document` defines it;
- its development notes: `implementation-readme`, `implementation-report`,
  `implementation-log`, `implementation-tests`;
- the same specification documents the IMPLEMENTATION declares;
- `reference-map`, which tells you what REFERENCE materials or verification data to take
  from `quarantine-files` and how they are packed or transformed;
- `substitution-document`, which tells you where each piece goes in the resource pack, or
  states that substitution is not applicable;
- the two project-documents listed in `MANIFEST.md`: the `profile-document` describing the
  project and the required IMPLEMENTATION and its constraints, and the `quarantine-document`
  carrying the REFERENCE side, quarantine constraints and any declared verification
  exercises; both read-only process inputs;
- the REFERENCE source tree, its materials and its build tooling in the read-only
  `quarantine-files` folder;
- test media and other test inputs in the read-only `profile-files` folder;
- extracted REFERENCE materials, observations and anything else an earlier round of this phase
  left in `persistent-store`;
- your own outputs from earlier work on this round.

`reference-map` is quarantine: it is derived from the REFERENCE sources, it is the only place
where original source locations or REFERENCE data locations appear, it stays in this folder
and it is never sent anywhere.
`substitution-document` is the IMPLEMENTATION's own map and carries no original content.

**You obtain your own tools.** No project-specific build tooling, extractor or comparison
library is delivered: find or install what you need, as the earlier phases did for their
compiler and libraries.

- **Look at what the environment already has before obtaining anything.** A package that is already
  installed costs nothing, and this machine may not be able to download: check what is there first.
- **Write the decision down.** When you have chosen a tool, record it in **`tooling-record`**:
  what it is, its version, how you drive it, and why that one. That file is part of the round's
  quarantined folder so that it travels with it — it holds no original content, and it is the only
  file there that does not.
- **Read it before deciding again.** `tooling-record` is the first file to open in a run: if the
  decision is already written, do not take it again, and if a tool it names is gone, say so in an
  `INFO` and record what you chose instead.

`reference-build` is the working build tree for the REFERENCE system; it stays quarantined with the
round.

What you write for extraction and comparison is yours, and the same rule applies to it: check what is
already there, record what you chose in `tooling-record`, read it before choosing again.

The REFERENCE build must be able to do, and nothing more is required:

- build the REFERENCE sources reproducibly;
- run the REFERENCE system deterministically from a scripted scenario or input sequence;
- expose the observable outputs the specification defines (exit status, output streams, files,
  protocol or network messages, rendered or interface output, audio or signals where relevant);
- let you observe those outputs at the points a test needs.

The REFERENCE sources are in `quarantine-files`. Build them as they are; if instrumentation is
needed to script inputs, step execution or capture observable output, keep that instrumentation
in your harness or in the `reference-build` build. The comparison is of **observable behavior**, not
of internal state: do not compare the IMPLEMENTATION's variables or private structures with the
REFERENCE's memory. The two are independent IMPLEMENTATIONS, and their internal layout has no
reason to agree.

Quarantine rules:

- `tooling-record` is the one file in `persistent-store` that carries no original content: it
  records the tools you chose, so the next round does not choose them again.
- The REFERENCE sources, their build output, extracted materials, observations, traces and
  golden data stay inside this round folder. They never leave it.
- Reports and notes describe behavior in functional terms only: no captured bytes, no extracted
  materials or data, no original text, media or art, no hashes of original data in anything
  addressed to phases 01 or 03.
- Any build produced with substituted data or resources is a measurement instrument, not a
  deliverable. The distributable IMPLEMENTATION is the clean one with its own authored materials
  and data.

## 4. Workspace

| symbol | workspace tree |
|---|---|
| `delivered-implementation` | IMPLEMENTATION as delivered, never modified |
| `verification-copy` | copy used with substituted data/resources; otherwise identical to the delivered IMPLEMENTATION |
| `reference-build` | working build tree for the REFERENCE system, quarantined |
| `original-materials` | extracted REFERENCE materials or data, quarantined |
| `scenarios` | deterministic input scripts, requests or configurations |
| `harness` | build, run, observation and comparison tools you write |
| `observations` | the current test's observation artifacts only, deleted before the next test |
| `round-log` | the log of events; the round's memory |

### Observation naming

Every observation artifact carries the side it came from, in the path, using exactly one
of these three names:

| side | what it is | comparable? |
|---|---|---|
| `REFERENCE` | the REFERENCE system, built from its sources with its own materials and data | yes, against `IMPLEMENTATION-mod` where substitution applies; against `IMPLEMENTATION` where none applies |
| `IMPLEMENTATION` | the IMPLEMENTATION delivered by phase 03, built from its own sources with its own authored materials and data; the deliverable | yes, against `REFERENCE` only where the specification defines no substitutable materials or data; never where its authored materials differ by construction |
| `IMPLEMENTATION-mod` | the measurement variant of IMPLEMENTATION built in `verification-copy` with REFERENCE substitutable data/resources supplied where the specification defines them; not a deliverable | yes, against `REFERENCE` |

`IMPLEMENTATION` always means the deliverable produced by phase 03, including the version
run with its own authored materials and data. `IMPLEMENTATION-mod` is the same code as a
measurement variant, with REFERENCE substitutable data or resources supplied; it is never
the deliverable.

```
`observations` / <side> / <scenario> / <point>
```

No other names are allowed. An artifact whose path does not name one of the three
sides is a harness defect: delete it. Only `REFERENCE` against `IMPLEMENTATION-mod`
(where substitution applies), or `REFERENCE` against `IMPLEMENTATION` (where no
substitutable materials or data are defined), is a comparison. Comparing `IMPLEMENTATION`
with `REFERENCE` where its authored materials differ by construction measures the difference
between two material sets, which is not a behavior difference. Where the specification
defines no substitutable materials or data, there is no separate `IMPLEMENTATION-mod` side:
the delivered IMPLEMENTATION is measured directly as `IMPLEMENTATION`.

`delivered-implementation` is the delivered IMPLEMENTATION exactly as received: you never edit it. It is the
source you copy into `verification-copy`, which receives the resource pack; the two must stay
byte-identical, and a hash comparison proves it. **Run nothing from `delivered-implementation` with a pack in
its working directory**: the pack is looked up at the location the specification defines, so a
run started next to one measures somebody else's data.

## 5. Data and resource substitution

The comparison must not be polluted by different non-code data or materials: the
IMPLEMENTATION's substitutable authored data/resources are replaced by the REFERENCE's
**without touching a line of code**. If the specification defines nothing substitutable,
record that substitution is not applicable in `materials-substitution`, compare the two
sides on the same scenarios and inputs, and state that in the report.

1. Inventory the IMPLEMENTATION's substitutable slots or data elements from the
   specification and the code: slot or key, format, size, location where consumed, and
   which subsystem consumes it.
2. Extract the REFERENCE system's corresponding materials or data from the REFERENCE
   sources with your own tooling, into `original-materials`.
3. Record every slot in `materials-substitution`: slot, source, format and size, transformation,
   validation, status (`SUBSTITUTED`, `NOT_APPLICABLE`, `MISSING`, `FORMAT_MISMATCH`).
4. Generate **one resource pack** that carries those slots, in the format the specification
   defines, id by id, following the substitution document. Automated and repeatable, never
   hand-edited bytes: generate it with a tool written from the two maps, entry by entry, and
   record which entry fed which slot.
5. Put the same resource pack at the lookup location of every run. **One pack serves the whole
   round.** If a test forces you to change it, every earlier test must be run again with the new
   pack; if no single pack makes them all pass, pick one, keep it, and write a note for every
   deviation it still produces. A pack that changes from test to test measures nothing.
6. Any transformation the pack applies — a reordering, a swapped field, a rewritten value — is
   declared in the log with its reason. A transformation that is not declared is
   indistinguishable from an extraction error.

If the pack is incomplete, the comparison is invalid for the affected subsystems; declare that
instead of measuring it. A scenario may only produce `IMPLEMENTATION-mod` observations when every slot
it can exercise is `SUBSTITUTED` or `NOT_APPLICABLE`; otherwise the scenario is uncomparable and
says so.

## 6. Instrumentation

Your own tooling is yours: building the REFERENCE, extraction, pack generation, input or
request injection, observation capture and comparison may do whatever they need. The
**IMPLEMENTATION and its inputs are not**: they are measured as delivered.

- REFERENCE side: building and instrumenting the REFERENCE sources, deterministic scenario or
  request injection, automated/non-interactive execution, timing or stepping, and capture of observable
  outputs (exit status, output streams, files, protocol or network messages, interface or
  rendered output, audio or signals) — all of that belongs to your harness.
- IMPLEMENTATION side: nothing. The IMPLEMENTATION must expose the entry points and observable
  outputs the specification requires; if it does not, or if something you need cannot be
  observed from outside, that is a note for phase 01, not an edit.

## 7. Differential tests: one at a time

A **differential test** is the unit of work here: one sequence, run on both sides, compared point
by point. It is bounded by two events, `TEST_BEGIN` and `TEST_END`, and **while one is open you
open no other**. Two tests in flight is how a half-finished comparison gets lost, and it is
forbidden: finish this one, or close it as inconclusive, before starting the next.

### Open it before doing any work

```
# TEST_BEGIN <timestamp> # objective; scenario file; observation points
```

and below the line, in the section it opens:

1. **Objective** — what this test is meant to establish, in one or two sentences.
2. **Input sequence** — the scenario, as a file in `scenarios` that you name here, and the
   inputs, requests, configuration or operations it supplies, with their order and timing.
3. **Observation points** — the outputs or moments you will look at, **at most ten**. Choose
   them where the behavior you care about shows: a transition at start, middle and end, not
   every step.

The test is two runs and one comparison:

4. Run the sequence on the **REFERENCE** side and observe those points.
5. Run the same sequence on the comparable IMPLEMENTATION side — `IMPLEMENTATION-mod` where
   substitution applies, otherwise `IMPLEMENTATION` — and observe the same points.
6. **Compare and analyse those observations and no others.** Do not capture more during the
   analysis: the observations of this test are the whole material for it. Look at them, mark
   what differs, and reason from that.

### Close it with the measurement

```
# TEST_END <timestamp> # <verdict>
```

Write the analysis below the line, in detail, even when it is inconclusive: what differs, where,
what it suggests, what you could not decide, and what would settle it. **The body carries the
numbers**, per observation point — differing values, messages, fields, lines, bytes, pixels or
intervals — because the numbers are what survives when the artifacts are deleted.

A test that never produced a measurement — because the run stopped, or because the two sides never
became comparable — is closed with `TEST_END - ABANDONED: <what happened>`, naming the `TEST_BEGIN`
it closes. Never give it a verdict: an abandoned test measured nothing, and saying otherwise is the
one thing this phase must not do.

**Then delete every captured output, captured image, trace, log and intermediate analysis file of
this test**, before opening the next one. You must never hold more than **twenty** observation
artifacts at once, ten per side.

Choose the next test from the log, not from the artifacts: the `TEST_BEGIN` event names the
scenario and the observation points, so any observation can be regenerated deterministically when
someone needs it. Storing artifacts is never necessary, and never allowed to accumulate.

## 8. Comparison and analysis

1. **Observable outputs.** Compare `REFERENCE` with `IMPLEMENTATION-mod` where substitution
   applies, or with `IMPLEMENTATION` where none applies, point by point. After substitution the
   two must produce the same observable behavior: exit status, output streams, messages, files
   or state visible through public interfaces, interface or rendered output where applicable.
   A difference in an observable output is a difference in behavior, not a difference in
   authored materials. An `IMPLEMENTATION` artifact is never used for a comparison where its
   materials differ by construction. Compare **every point of the step**:
   one point says *that* something differs, the set says *what* — a longer operation or a
   shifted response shows as a gap that grows from point to point.
2. **Media or audio**, where applicable and if your REFERENCE build gives you a usable signal.
   Otherwise declare that output unverified.
3. **Nothing else.** Internal state is not comparable: the IMPLEMENTATION and the REFERENCE are
   independent designs.

Tolerances are a last resort, declared per observable field, region or interval with a reason. A
tolerance is not a place to hide a bug.

## 9. Triage and routing

Classify each divergence and send it to the phase that can fix it:

| Class | Meaning | Route |
|---|---|---|
| `SPEC_WRONG` | the specification states something that does not match the REFERENCE, or is silent where behavior matters | `notes-for-phase01` |
| `IMPL_DEFECT` | the specification is clear and the IMPLEMENTATION diverges | also `notes-for-phase01`, phrased as the behavior that is required |
| `HARNESS` | substitution, instrumentation, scenario or observation defect | fix locally and document in `modifications-report` |
| `TOLERATED` | known, bounded difference accepted with a reason | record in the report |

**What this phase produces is analysis for the next phase 01.** Its natural
product is a behavioral finding, not a code fix and not specification text:

- "the recovery path returns before the operation is acknowledged";
- "the error response omits the field the specification requires";
- "the status output does not change when the input is rejected".

Each finding names the scenario, the first observation point where the behavior diverges,
what the REFERENCE does and what the IMPLEMENTATION does, and an acceptance criterion.
The evidence for it is a small number of observation artifacts, kept next to the finding.

A note to phase 01 **may carry that evidence**, because phase 01 studies the REFERENCE sources
under controlled access. It proposes no patch and no wording: it states which
behavior is missing or wrong, and where.

**All your notes go to phase 01, including IMPLEMENTATION defects.** You do not
write instructions for phase 03, and you do not need to phrase anything as
legislation: phase 01 turns your observation into a testable requirement in the
specification, and that requirement reaches phase 03 through the gate. Your job is
to describe the behaviour, not to lawyer it.

## 10. Internal state

One file, `round-log`, the append-only log the `progress-protocol` describes. Beyond the events, its
sections are yours to organise. Keep in it, as sections of your own:

- the **divergence registry**: stable identifiers, class, state, and the measurement;
- the **decision records**: every choice, with the reason, as `progress-protocol` requires.

The worklist is the tests you have decided to run: the next one is the next thing you do.

## 11. Reports and result

- `verification-report` — round and date, inputs and versions, substitution status (or
  not applicable), the list of tests with their objective and verdict, the divergence registry
  with class and state, tolerances, residual risk, decision. It is written from
  `round-log` at the end; it does not repeat it.
- `materials-substitution` — the substitution manifest of §5, or a statement that substitution
  is not applicable.
- `modifications-report` — every change made to the verification trees.
- `notes-for-phase01` — every routed finding, specification or IMPLEMENTATION, for
  the next revision, with the measurement that shows it: the numbers or exact observations,
  never an original data dump or media capture.
- `round-log` — the log, with the closing `RUN_END` event naming each of the three reports above:
  `PROCEED` when the IMPLEMENTATION is verified, `REVISE` when findings are routed for a new
  iteration; `INCOMPLETE` when the run stops without closing the round.

## 12. Anti-patterns

- Measuring a run without the substitution the specification requires, or with a pack that
  changes from test to test.
- Editing the delivered sources, build files, configuration, materials or data, for any reason
  at all.
- Copying a captured output, material or trace into a note for another phase.
- Widening a tolerance to make a scenario pass.
- Reporting a divergence without the scenario and observation point that reproduces it.
- Fixing an IMPLEMENTATION defect silently, in the code or in the pack, instead of routing
  it and declaring the transformation.
- Changing the specification to match the IMPLEMENTATION.
- Comparing only "it runs": a scenario that completes can still diverge at the first
  observation point.
- Exploring instead of verifying: previews of the REFERENCE materials without a comparison.
- Keeping observation artifacts "to look at later": the log is the memory, the artifacts are
  deleted.
## 13. Closing checks

Run the **phase checks first**. They are judgements only you can make; when one passes,
emit `# CHECK_OK <timestamp> # <NAME> — <what it established>`, with `<NAME>` exactly as given in brackets. Then run
the **mechanical checks**: they
verify the files and the declared lines. If one fails, the round is not closeable.

### Phase checks

- [ ] **The pack is faithful**: for every substituted item, the data in the resource pack is the
      data the extraction produced, under the identifier and in the format the specification
      declares, validated entry by entry; when substitution is not applicable, the report says
      so. Event: `CHECK_OK` with the title `PACK-FAITHFUL`.
- [ ] **No result comes from a run with the wrong data**: every scenario whose comparison
      depends on substitutable data ran with the declared pack present; where the specification
      defines none, the report states that the delivered IMPLEMENTATION was measured directly.
      Event: `CHECK_OK` with the title `PACKED-RUNS`.

### Mechanical checks

- [ ] For every phase check above, the **effective** event with that name is a `CHECK_OK` (a re-run
      supersedes an earlier one; see the multiplicity rule above).
- [ ] Every identifier declared in `reference-map` is also in `substitution-document`, and the
      reverse: when substitution applies the two sets are equal (`grep -oE '^[a-z][a-z0-9_.]*'`,
      `sort -u`, `comm -3`); when it does not, both state not applicable.
- [ ] **The IMPLEMENTATION was not modified**: the hashes of every file under
      `delivered-implementation` are identical at the open and close of the round and in the
      manifest, and `verification-copy` is byte-identical to `delivered-implementation`
      except for the pack beside them.
- [ ] **One pack served the round**: where substitution applies, the resource pack used by the
      last test is the one used by every test, or the log records that the earlier tests were
      re-run with it; where it does not, the report says so.
- [ ] The substitution manifest covers every identifier, when applicable: `SUBSTITUTED`,
      `NOT_APPLICABLE`, or declared `MISSING`/`FORMAT_MISMATCH` with the affected scenarios
      named, and each substituted entry passed its own validation; otherwise it states not
      applicable.
- [ ] Every divergence in the report has a scenario, an observation point and a class.
- [ ] Every `SPEC_WRONG` and `IMPL_DEFECT` divergence is in `notes-for-phase01`.
- [ ] `modifications-report` lists every change to your own trees, harness included, and reports
      the hash comparison that proves the delivered IMPLEMENTATION untouched.
- [ ] `persistent-store` contains only what a later round needs.
- [ ] Every test has its `TEST_END` event, as many `TEST_END` as `TEST_BEGIN`, and each one either
      carries a verdict with its measurement or is marked `ABANDONED` with what happened.
- [ ] `observations` is empty and no exploration preview remains: every observation artifact of
      every step was deleted after its analysis.
- [ ] Every continued observation artifact, if any, is named by a finding; each path starts with
      `REFERENCE`, `IMPLEMENTATION-mod` or `IMPLEMENTATION`, and no comparison used an
      `IMPLEMENTATION` artifact where its materials differ by construction.
- [ ] No note is addressed to phase 03: every finding goes to phase 01.
- [ ] The log accounts for every output of the round, and its **effective** `RUN_END` carries `PROCEED` or `REVISE`.

## Critical files

These files are the round: losing one of them loses work, and the phase cannot resume
without them.

- `verification-report`
- `materials-substitution`
- `modifications-report`
- `notes-for-phase01`
- `round-log`

Write them **atomically**: one operation that either replaces the file or leaves the old
one intact.

- If the new content can be produced in a single operation, do that.
- If producing it takes several steps, do them on a temporary file next to it and, when
  the content is complete and checked, replace the target with one `mv`:

  ```
  ... build <temporary file next to the target> ...
  mv <temporary file> <target>
  ```

- Never open a critical file for writing and then compute or paste its content step by
  step: an interruption in between leaves an empty file and the work is gone.
- When in doubt, treat the file as critical.

## Closing

The round ends with a closing `RUN_END` event: `PROCEED` when the IMPLEMENTATION is
verified, `REVISE` when findings are routed for a new iteration; `INCOMPLETE` when the run stops
without closing. Tolerances, partially covered scenarios and open divergences stay in the report.