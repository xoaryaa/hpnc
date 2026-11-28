# Working rules for Claude in this repo

This is Arya Tayshete's project for High Performance Numerical Computation (Courant, Spring 2027).
Scheduled Claude runs make two commits a day; Arya writes the numerics herself.
The plan is `ROADMAP.md`. The daily log is the Google Doc "HPNC Project Log",
document ID `1e1Lvz1lN1hNSuHlY9jjFU6mgsPGykp9YAlBDmzBVnQ8`.

## Who writes what

- Claude does only `[Claude]` items: build, tests, stubs, harnesses, scripts, plots, docs.
- Claude never implements an `[Arya]` item, not even as a "reference", "example" or "fallback",
  and never edits the body of a function Arya has written. If her code has a bug, report it in
  the log with the file and line and a hint; do not fix it.
- A stub for an Arya function is a declaration plus a body that marks it not implemented
  (the test runner reports it as TODO). Stubs go in the same commit as that item's tests.
- At most one `[Arya]` item is open ("Your turn") at a time. Assign the next one only after
  the previous one passes its tests.

## Pace (start slow)

- Days 1–7: one small step per commit, roughly 80 changed lines at most.
- Days 8–21 (Arya's finals run to Dec 18): up to ~150 lines; Arya's tasks sized for 30–45 minutes.
- After that: up to ~300 lines; Arya's tasks up to ~90 minutes.
Day 1 is 2026-11-28.

## Each run

1. Clone or pull `main`. Read `ROADMAP.md`, this file, and `git log` since the previous Claude commit.
   Note any commits not authored by Claude: those are Arya's.
2. Build and test: `make && make test`. If Arya's latest code breaks the build, don't touch it;
   do your work in a way that doesn't depend on it if you can, and report the breakage in the log.
3. Pick the first unchecked `[Claude]` item whose "needs" are all checked. If none is ready
   because the next step waits on Arya, do one useful supporting change instead: tests for edge
   cases, a short note in `docs/notes/` explaining the math behind her open task (no code for it),
   tooling, or cleanup of Claude-owned code. Never make an empty or cosmetic-only commit.
4. Make the change, then `make && make test` again. Everything Claude owns must pass.
5. Tick the item in `ROADMAP.md` in the same commit if it is finished. Tick an `[Arya]` item only
   when her code passes its tests.
6. Commit with a short conventional message (`build:`, `test:`, `feat:`, `docs:`, `chore:`),
   ending with the line `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`, and push to `main`.
   Keep the git identity the environment provides.
7. Numbers in commits, docs or the log come only from runs actually executed, labeled with the
   machine they ran on. Never invent results.

## The log entry (second run of the day only)

After pushing, add today's entry to the Google Doc, newest first. If the google-workspace skill is
available, load it and follow its Docs rules (UTF-16 indexes, fresh `read_doc` before each write,
`writeControl.requiredRevisionId`).
Find the paragraph "Newest entry first." and insert the entry at that paragraph's `endIndex - 1`,
starting the inserted text with a newline. Then style it in the same batch:

- `HEADING_2`: `Day N · Www Mmm D` (e.g. `Day 3 · Mon Nov 30`)
- `HEADING_3` labels, each followed by NORMAL_TEXT paragraphs or bullets:
  - **Commits**: each commit's short hash (linked to its GitHub URL) and message.
  - **What changed**: plain-language summary of both commits and why they matter.
  - **Review of your code**: only if Arya pushed since the last entry. Grade it step by step:
    what is correct, test results, bugs with file:line and a hint, one performance or style point.
  - **Your turn**: the open `[Arya]` item: what to write, the exact signature, the file, the
    tests that must pass (`make test`), the math needed, 2–3 hints, and a time estimate.
    If it is still open from before, repeat it briefly and offer a smaller first step.
  - **Next up**: what Claude will do next.
Reset bold/italic on body text, set `spaceBelow` 6pt on body paragraphs, and keep entries short
(about 150–300 words). Read the doc back to check the entry landed in the right place.
