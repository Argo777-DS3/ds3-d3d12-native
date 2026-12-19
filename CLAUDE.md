# Working contract

**Frame.** Thomas's own copy of the game, bought on Steam; offline, for his personal use; Easy Anti-Cheat never bypassed;
nothing redistributed.

This repository is the persistent memory of the Dark Souls III native D3D12 project (« Dark Souls III: Rekindled ») and the
only reference for the rules; chats are not project memory (D-0214).

**Thomas's principles, first** ([`.project/PRINCIPLES.md`](.project/PRINCIPLES.md)), a digest whose sources win: in play the
most beautiful and natural picture, the original only a reference of mood, never a target (cutscenes faithful); true light, no
new cheat (the original's cover kept, D-0328); quality before cost; universal rules, never case by case; no adapters; dare and
bring him finished renders.

## Start here

The start kit (D-0343), in this order: [PRINCIPLES](.project/PRINCIPLES.md); [`.project/THREAD-RULES.md`](.project/THREAD-RULES.md);
STATE's resume rows ([`.project/STATE.md`](.project/STATE.md)); your lane's workstream in [`.project/ROADMAP.md`](.project/ROADMAP.md);
the themes of [`decisions/IN-FORCE.md`](decisions/IN-FORCE.md) your work touches, and of [`decisions/DEFAULTS.md`](decisions/DEFAULTS.md)
when it touches a default or a test flag. The rest when a question needs it (routes: [INDEX](.project/INDEX.md)). After a context
compression or in a new session, skill `resume-thread` comes before any technical decision, implementation or live test.
Archives (`.project/archive/`, `timing/`, the Git tags) are read only when a question needs them.

## Rules for every turn

All of them, one line each, are in THREAD-RULES; these few are repeated here because this file is always loaded:

- A pilot never yields its turn except for a necessary human intervention, a decision that is Thomas's, a destructive or
  protected action, a real technical inability or an explicit `PAUSE`; a message from Thomas is not a stop request unless it
  says so (D-0245). The study thread is not bound by this.
- Every procedure a skill covers goes through it (`resume-thread`, `live-run`, `merge-workstream`, `review-step`, `review-final`,
  `review-security`).
- Observation, interpretation, decision and evidence distinct; plausible never promoted to true
  ([`knowledge/LEDGER.md`](knowledge/LEDGER.md)); an uncertain result validated before building on it; a bad result reported as it is.
- Evidence lives in `C:/Users/User/Desktop/DS3_evidences` through the ignored `evidence/` junction (new checkout:
  `pwsh -NoProfile -File scripts/Connect-EvidenceStore.ps1`); never replace the junction, force-add evidence, or restore,
  recreate or reacquire removed evidence.
- Live tests only as WORKFLOW « Live game rule » says (D-0116, D-0117): announced, offline, hash-checked restore; never an
  unannounced run.
- Background processes run hidden (D-0199); pushes and mass Git deletions are Thomas's.

## Before ending meaningful work, and before every merge

Clean the documentation you touched (WORKFLOW « Threads and continuity », D-0291): STATE's rows rewritten, not appended to;
stale, contradictory or duplicated sentences removed; the size warnings of `Test-Project` answered. Update the ledger only on
evidence; record only consequential decisions in `decisions/LOG.md` with their line in IN-FORCE or DEFAULTS; run
`pwsh -NoProfile -File scripts/Test-Project.ps1` (PowerShell 7); make a coherent Git checkpoint. Recovery never authorizes a
merge into `main`.
