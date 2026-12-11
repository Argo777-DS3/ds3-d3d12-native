---
name: resume-thread
description: Start or resume a thread on the DS3 project (a fresh thread, a new workstream, after a context compression or a PC restart). Use before any technical decision, build or live run in a new conversation.
---

# Resume a thread

1. Read the start kit (D-0343): `.project/THREAD-RULES.md`, STATE's resume rows (`.project/STATE.md`), the lane's workstream
   section in `.project/ROADMAP.md` and the theme sections of `decisions/IN-FORCE.md` the work touches. After a context compression
   the kit is reread before any technical decision, implementation or live test; a conversation summary never replaces it. INDEX,
   the mandate and the rest of WORKFLOW, ROADMAP and IN-FORCE are read when a question needs them, and always the WORKFLOW section
   and the skill a step names (`live-run`, `merge-workstream`) before that step.
2. Check where the work stands: `git branch --show-current`, `git worktree list`, `git log --oneline -5 main` and the branch
   named in STATE's « Pilot branch » row. Never assume `main` is newest; reconcile before repeating any acquisition.
3. Check the other sessions on the PC before a build or a live run (another thread may be testing): the thread list or
   `list_sessions`, and whether `DarkSoulsIII` or `java` (headless Ghidra) runs.
4. In a new checkout or worktree: `pwsh -NoProfile -File scripts/Connect-EvidenceStore.ps1`; before reading or changing
   `native/`, `pwsh -NoProfile -File scripts/New-CompileCommands.ps1` (clangd, WORKFLOW).
5. Opening a workstream, or continuing one in this fresh thread: create or name its investigation
   (`scripts/New-Investigation.ps1` for a new one), then in the first commit write this thread's branch (the bare name) in STATE's
   « Pilot branch » row and the workstream in « Active workstream ». Copy the study that guides
   it (the study thread's report) into the investigation in that commit.
6. Not the pilot (a study, an audit, a review): leave « Pilot branch » alone.
