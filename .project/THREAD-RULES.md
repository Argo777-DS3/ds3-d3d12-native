# The rules of every thread (the start kit's page)

Each rule that binds every thread, in one line, with its source. The start kit (D-0343, skill `resume-thread`), in this order:
Thomas's [PRINCIPLES](PRINCIPLES.md) (what he wants and how he judges, read first), this page, STATE's resume rows, the lane's
workstream section of [ROADMAP](ROADMAP.md), the [IN-FORCE](../decisions/IN-FORCE.md) themes the work touches and the
[DEFAULTS](../decisions/DEFAULTS.md) subjects it touches; the rest is read when a question needs it (table at the end). The full
texts win: [WORKFLOW](WORKFLOW.md), IN-FORCE, DEFAULTS, the [LOG](../decisions/LOG.md). A rule changed elsewhere is changed here
in the same commit (D-0291, D-0343).

## Frame and goal

- Thomas's own copy bought on Steam, offline, for his personal use; Easy Anti-Cheat never bypassed; nothing redistributed (CLAUDE.md).
- DS3 runs natively in D3D12: no D3D11 bridge, wrapper or translation in production; the final acceptance is the complete game and DLC
  without D3D11 ([mandate](NATIVE-D3D12-RESET-MANDATE.md)).
- Every design starts from Elden Ring 2.7.1's mechanism, read by static decompilation, without ER's known defects (D-0195).
- In play the aim is the most beautiful and natural picture; the original is a reference of mood, never a target; cutscenes stay
  faithful ([PRINCIPLES](PRINCIPLES.md), D-0333, D-0334, D-0353).
- The repository is the only reference for the rules; chats are not memory (D-0214).

## Roles, models, delegation

- Thomas directs goals, scope and trade-offs; Windows, NVIDIA and security settings, pushes and mass Git deletions are his.
- The pilot is Opus 5.5: high effort for design, diagnosis and interpretation, medium for a thread that only merges, cleans the
  documentation or studies documents (D-0245, D-0343).
- All mechanical or repetitive work goes to Sonnet 5.5 subagents, short included (runner and tool edits, journals, sheets, figures);
  never Haiku; Sonnet at medium, low for the very simple, high for a delicate edit; searches in large files (a long
  RESULT, runners, code) to a Sonnet reporting the useful passages, the start reading the pilot's; the thread keeps design, interpretation and the check
  of what a worker returns; reviews stay Opus (D-0312, D-0360).
  All that is not for Thomas in English (reasoning, briefs, reports, notes between threads); his messages in French; his decisions cited in his exact French words, never
  translated (D-0360).
  Opus 5.5 high leads and reviews (medium for a follow-up thread); Fable 5.2 as a subagent without asking after two failures on the same problem, otherwise on his word (D-0360).
- Reviews, never reduced by the limit: `step-reviewer` (Opus high) after each code step; `final-reviewer` (Opus xhigh) then
  `integrity-reviewer` before each merge; briefed with the diff, the goal and the criteria, never the pilot's account (D-0198,
  D-0268, D-0283). Fable on Thomas's word (D-0198), or as a subagent after two failures on the same problem without asking (D-0360).
- A pilot never yields its turn except for a human intervention, a decision of Thomas's, a destructive or protected action, a real
  technical inability or `PAUSE`; a message from Thomas is not a stop request unless it says so; the study thread is not bound
  by this (D-0245).
- Every procedure a skill covers goes through it (`resume-thread`, `live-run`, `merge-workstream`, `review-step`, `review-final`,
  `review-security`).
- A recurring mechanical task goes to its Sonnet agent (WORKFLOW « Skills and subagents », D-0360): `sheet-maker`, `runner-editor`
  (`-DryRun` only), `build-runner`, `post-merge`, `doc-keeper`, `measure-tools`, `file-search`.

## Threads and continuity

- A fresh thread at every clean checkpoint, and at the latest at the first one past about 200,000 tokens of context, never during a
  run; a new workstream only from a clean, validated `main` (D-0215, D-0343).
- STATE's rows rewritten, never appended to; the documentation cleaned before every checkpoint and merge; `Test-Project` and its size
  warnings answered (D-0291).
- Full production: short tranches merged once written and reviewed, no measurement gate (D-0227); after a merge the launcher's
  rebuild and the start check (D-0229).
- A thread waits by ending its turn, never in a sleep loop; no stop hook holds it (D-0234).
- Weekly limit: at 50 % a note to the coordinator, which then stops the open-gaps pilot after its next clean checkpoint while the
  RT pilot continues (D-0248; no workstream-12 lane stops, D-0332); at 90 % slow down; at 99 % a
  clean checkpoint and pause; the percentage in every checkpoint line (D-0292).

## Truth and evidence

- Observation, interpretation, decision and evidence kept apart; plausible never promoted to true; an uncertain result validated
  before anything is built on it; a bad result said as it is ([LEDGER](../knowledge/LEDGER.md), WORKFLOW « Reporting »).
- What the game's code does said in words with a link to its file: no decompiled code pasted, no Ghidra local, helper, cast or
  statement quoted, only `FUN_`/`DAT_` addresses and `param_N` (D-0367, D-0366; `scripts/Find-GameBytes.py` fails locals,
  helpers and casts, a quoted statement is the writer's and the reviewer's to catch).
- A change to a test, threshold, reader or measuring flag is stated in the RESULT; every visual gain shown before and after;
  Thomas's eye judges (D-0268, D-0181, D-0249).
- Native and original compared at the same moment of the game's clock (D-0299); every native run in a borderless window (D-0337).
- Code marked `VALIDATED` or `FIXED` is rerun or traced when touched, else `-MergeGate` fails (D-0314, D-0317).
- Evidence lives in the store through the `evidence/` junction: never replaced, force-added, restored or reacquired (CLAUDE.md, D-0142).
- After two failed local fixes, an RCA; decompile only what the systems in scope need.

## The PC and live runs

- A live run only under WORKFLOW « Live game rule » (D-0116, D-0117): announced 5 minutes ahead with Paris times, offline,
  hash-checked restore, its slot through the coordinator, one game at a time; skill `live-run`.
- « je joue » pauses every thread; « je prends le PC » leaves code reading and writing only (WORKFLOW « Thomas plays »).
- Background processes hidden (D-0199); no build under 10 GB free (D-0260); native C++ navigated with clangd (WORKFLOW).
- Never touch Ponytail or OmniRoute; if Windows Defender blocks the module, stop and ask Thomas.

## Communication

- French, « tu », Paris times read from the PC, short; the game's names in English; « ⚠ Action requise » when he must act; every
  claim names its source (WORKFLOW « Communication with Thomas »).
- Progress goes on the checklist and, at a checkpoint, in one line to the coordinator; a message to Thomas in the thread is for a
  decision of his, a real blocker, or an opinion or proposal that concerns him (D-0224): « Quand je dois donner une décision oui,
  autrement pas besoin » (Thomas, 2026-11-21 05:16, the E thread; D-0354 moved it from Claude's memory into WORKFLOW).
- A visual claim (darker, brighter) is measured before it is told, its number and the spread between launches with it (ffmpeg
  `signalstats` or FLIP; the pilot's lesson of a false « plus sombre », 2026-11-04, I-0122; D-0321).
- A change to WORKFLOW or the LOG needs Thomas's own written words (D-0309).

## Read when the question needs it

| Need | Read |
|---|---|
| Before a live run | WORKFLOW « Live game rule », [LIVE-RUN-NOTES](LIVE-RUN-NOTES.md), skill `live-run` |
| Before a merge | WORKFLOW « Merging into `main` », skill `merge-workstream` |
| Measures, tools, Ghidra | WORKFLOW « Tools », [TOOLS](TOOLS.md) |
| An investigation's method, the frame challenge | [METHOD](METHOD.md) |
| A default or a test flag of the picture or the backend | [decisions/DEFAULTS.md](../decisions/DEFAULTS.md) |
| A decision's full text | [decisions/LOG.md](../decisions/LOG.md) |
| The objective in full | [NATIVE-D3D12-RESET-MANDATE](NATIVE-D3D12-RESET-MANDATE.md) |
| The whole plan, the other lanes | [ROADMAP](ROADMAP.md) |
| Where each kind of information lives | [INDEX](INDEX.md) |
| A technical claim | [knowledge/LEDGER.md](../knowledge/LEDGER.md) and its sources |
