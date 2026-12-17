# Progress log protocol — start, resume, track

This document fixes the file, the shape of an event line, and the rules that keep a log readable by
the next run. It says nothing about the work itself: what each event means, what must be recorded,
what counts as done — all of that is in the project's own instructions.

## 1. Why this exists

Two reasons, and they are different.

**Continuity.** A run can be interrupted at any moment — by a limit, by a crash, by a person closing
the window — and the next run starts with an empty context and no memory of the conversation.
Anything that exists only in the conversation does not exist. **`progress_log.md` takes the place of
that memory**: the agent's own context, written outside the agent, a log of what is being done, what
was decided, and why — written *while* you work, not at the end.

**Inspectability.** The same log is read by people and by other agents who were not in the run, and
who need to know what was actually done there: whether it finished, where it broke, what is worth
keeping. Written for the next run, it is also the only account of the work that exists for anyone
else.

A *run* is one continuous stretch of agent activity. Where it ends is set from outside — a context
limit, the process stopping, the end of a turn — not by the agent, and not necessarily where the work
ends.

## 2. The file

`progress_log.md` is **one append-only log per scope of work**. The scope is not the repository and
not the folder: it is whatever the agent running is handed as its whole job. That may be a project,
a task inside a larger project, or one cycle of a job that repeats — each gets its own log, because
to the agent working it that is the whole job. Two agents on different parts of the same repository
keep two logs; a job that splits into cycles each complete in itself gives one log per cycle. The
test is not what the work is called but what the agent can be given as complete: the scope is the
thing that, once closed, leaves nothing of it pending.

- **One log per scope.** The file sits at the root of the scope; a project may fix a different path,
  but it must fix one, so that the next run finds it without searching. A new scope opens a new file,
  and a log is never reused.
- **English.** The log is written in English, whatever the language of the project, the conversation,
  or the code. Mixing languages destroys the filterability the format exists for, and leaves the next
  run guessing which words to search.
- **Append-only.** You add lines; you never rewrite or delete what is already there. A correction is a
  new event that names the one it corrects (§4.1).
- **The log is not only events.** Events are the lines the tracking hangs on, not the whole file: the
  file is markdown, and the rest is yours to choose. Tables, a short specification, a list of steps, a
  map of what depends on what — whatever would help a stranger picture the state of the work and why
  it got there, put it in. It can go in the body of an event, or in a section of its own (§3); the
  choice is only about what the material belongs to. Both are appended: if what you wrote earlier has
  gone stale, the correction is a new event or a new section, never an edit.

## 3. The event

An event is one line, always with this shape and nothing else:

```
# <KIND> <YYYY-MM-DDTHH:MM:SSZ> # <title>
```

Read left to right: one `#` and a space; the **kind** — uppercase letters, digits, underscore, nothing
else (§4); a space; the **timestamp**, UTC, ISO 8601, seconds, always ending in `Z`, fixed width,
which is what lets the whole log be filtered with one pattern (§3.2); a space, `#`, a space; and the
**title**, everything that follows on the line, whose content the instructions define and whose one
hard rule is that it stays on one line.

- **One line, one event.** Never break an event across two lines.
- **What marks an event is the shape, not the heading level.** A level-1 heading with the shape above
  is an event. A level-1 heading without it — `# What is still open` — is a section of your own, and
  it needs no permission: it has no kind, no timestamp and no second `#`, so it cannot be mistaken
  for an event and the pattern of §3.2 will not return it. The rule runs both ways: never give the
  shape to a line that is not an event, and never write the shape below level 1.
- **Nesting is markdown's.** `##` and deeper belong to the heading above them — `###` to that `##`,
  and so on — whether the heading above is an event or a section of yours. No separators, no ids, no
  markup of our own.
- **Where an event ends.** Everything below an event — prose, lists, tables, deeper headings, the
  steps you are about to take — is its body, and its body ends at the next level-1 heading, whether
  that heading is an event or a section. Inside the body you are free: shape it as the state of the
  work needs, not as the format suggests. The format asks only where it ends.
- **Title and body.** Unless the instructions say otherwise, the title says what happened, not why:
  the why goes in the body, where there is room for it. Keep the sequence ` # ` out of the title, so
  that the line can be split naively without cutting the title in two.

For example:

```
# INFO 2026-12-06T18:29:12Z # Export pipeline replaced, old one removed
```

## 3.1 A kind and a timestamp are what an event is called

An event is referred to by its kind and its timestamp, never by its title and never by its position:

```
# INFO 2026-12-12T12:12:12Z # Closing checks passed, no failures (opened at INFO 2026-12-12T11:11:11Z)
```

Both are short and fixed, so a reference survives editing and does not depend on how long the title
is or on how the instructions word it. When two events share a kind and a second — the clock does not
move between lines written in one go — the reference adds the first words of the title in brackets:
`INFO 2026-12-08T11:22:11Z [Event shape reworked]`.

References are what make the log a set of things pointing at each other instead of a flat narrative:
a correction names what it corrects, a closure names what it closes, a resumed run names what it
continues (§4.1, §7).

## 3.2 Timestamps are not a clock

Timestamps may jump forward and they may jump backwards. A run started later writes its start time
after the events of the previous run; a machine with a broken or reset clock can produce a time
earlier than the lines above it; two machines can disagree about what time it is.

**This is not an error and must not be repaired.** Do not rewrite a timestamp to make the sequence
monotonic, do not reorder events, do not drop one because it looks out of place.

The order of the log is the order of its lines. The timestamp exists to identify and to reference an
event, and to say roughly when it happened — nothing stricter. A reader who wants the sequence reads
the file top to bottom; a reader who wants a specific event greps for its timestamp.

To list every event and nothing else:

```
grep -E '^# [A-Z0-9_]+ [0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}Z # ' progress_log.md
```

## 4. Kinds

The protocol fixes one kind, **`INFO`**: always valid, and what you write when nothing more specific
applies. Everything else comes from the instructions, which declare their kinds in one place, each
with the condition under which it is written.

- **Never invent a kind.** A kind the instructions do not declare is invalid, and writing one breaks
  every check that reads the log, silently.
- **Keep the names stable.** A rename turns every existing reference into a dead end: a kind that has
  to change is better added than replaced.
- **What you find in a file is not a licence** — see §4.3.

An instruction that declares `RUN_START` and `RUN_END` produces lines like these, the second
referring to the first by kind and timestamp:

```
# RUN_START 2026-12-12T12:12:12Z # Searching specification violations
# RUN_END 2026-12-12T13:13:13Z # VIOLATION FOUND (started at RUN_START 2026-12-12T12:12:12Z)
```

## 4.1 Repairs: append, never edit

**Never modify the log in place, not even to repair it.** If an event is missing — a run was
interrupted, a check does not come out — **append it at the end**, and in its body say three things:
that you expected it earlier, which event it compensates (by kind and timestamp), and why you think
it was not there.

## 4.2 Never write a verdict you did not measure

An event whose kind implies a result, written when there is no result, says so in the first word of
its title:

```
# RUN_END 2026-12-12T13:13:13Z # ABANDONED: no measurement, the run stopped at 12:58:40Z
```

`ABANDONED` is not a kind and declares nothing: it is a convention on the title, which the
instructions leave free. It is the truth about something that never finished — not a fabricated
result, and not an event left out.

## 4.3 A change does not reach backwards

The instructions change: kinds get added, conditions tightened, and now and then the shape of the line
itself. None of that reaches backwards — the rule of repairs, applied to the rules themselves.

- **Events already written stay exactly as written**, in the shape and with the kinds that were in
  force at the time. Never convert them, never annotate them into the new form, never delete the ones
  that no longer parse: history that is rewritten stops being evidence.
- **A change applies from the next event you write** — not from the beginning of the file, not from
  the beginning of the run.
- **A kind or a shape found in the file is not yours.** It may come from an older version of the
  instructions, or from a previous owner of the file. "It was already there" is not a licence: if you
  inherit a log full of kinds you do not declare, say so in an `INFO` and go on writing your own — do
  not adopt the stranger's vocabulary, and do not convert theirs.
- **The file will not be uniform, and that is accepted.** A log may hold two shapes of event line at
  once, and the pattern of §3.2 finds only the ones in the current shape; the older ones are found by
  reading. That is the price of not falsifying the record, and it is cheaper than the alternative.
- **A new shape is a reason to open a log only when the scope itself is new** (§2) — never to
  retrofit, rebuild or duplicate an existing one. If a change leaves an inherited log unreadable, say
  so in an `INFO` and keep going.

## 5. Writing as you go

The single rule that matters: **if you would lose something by having your context cleared now,
write it down now**. In practice, three triggers, all of them, not a choice between them:

- **every decision** — what you decided, on what basis, what it rules out. A decision without a
  written reason is, at the next run, indistinguishable from an accident, and the next run will
  either undo it or repeat it;
- **before anything long or irreversible** — a build, a batch of long-running commands, a rewrite of
  a section, a test sequence. Before, not after: the point is to survive the step, not to report it;
- **at least every ten tool calls**, whatever else happened. This is a floor, not a target, and it is
  the one that has caught the losses in practice: work that felt like it needed no explanation
  accumulates silently, and ten calls is about how much of it fits before the context is the only
  copy.

## 6. Starting a run

1. Read the project's instructions — the rules of the work, wherever the project keeps them.
2. Read the end of the log: the last event it holds. Read further back only where you need a reason
   for something.
3. If there is no log, this is the first run: create it with the opening event the instructions
   declare — an `INFO` saying what the work is, if they declare none — then read the inputs the work
   needs.
4. Before touching anything else, write this run's opening event. On a first run it may be the same
   event as the previous step: one line saying what the work is and what this run does about it.

## 7. Resuming a run

1. The last closing event says what remains. Take it from there.
2. An opening event with no later closing event is what was in flight when the previous run stopped:
   finish that, or say why you are not.
3. If the log and the disk disagree, **the disk wins**: what builds and runs is what is true, and the
   log is a lower bound. Correct the log with a new event, say why, continue.
4. Do not re-explore what the log records as done.

If resuming costs more than reading the tail of the log, the log is out of date: bring it up to date
before doing anything else.

## 8. Closing

Two closures, not one, and they are different:

- **the run ends** — always, whether the work is finished or not, with the closing event the
  instructions declare, or an `INFO` if they declare none;
- **the scope of work ends** — only if the instructions declare how that is recorded: a check to run,
  a report to write, an outcome to state. Those are recorded before the closure, in that order, and
  the closure event is written last, carrying the outcome the instructions allow.

If the instructions declare no closing event, the last event of the run is the end, and there is
nothing else to write.

Reports are files. The event that records one names the file; the report itself is not copied into
the log.

## 9. What makes a log trustworthy

Not a procedure but the conditions a reader can check — the rules of §2 to §4.3, gathered in one
place. How they are verified, by eye or by a script written for one project, is decided project by
project: a log that satisfies them can be trusted to be read by a stranger, one that does not cannot.

- every level-1 heading is either an event — matching the shape of §3, or the shape in force when it
  was written (§4.3) — or a section that does not match it; nothing in between, and the shape never
  appears below level 1;
- every kind is `INFO` or one the instructions declare, for the events written under the current
  instructions;
- every reference names a kind and a timestamp, and the event it names exists in the log — or the
  reference says that it is missing, and why (§4.1);
- as many openings as closings, or the last run left open on purpose and said so — where the
  instructions declare such kinds;
- every appended repair says which event it compensates, and why it was not there;
- every `ABANDONED` event explains, in its body, what happened.
