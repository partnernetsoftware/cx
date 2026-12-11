# Supervise concurrent work

## State by observation

Maintain one small status entry per task: owner, write domain, input identity, expected artifact or diagnosis, process handle, deadline and next action. Record the real PID/PGID or CI run and job IDs; do not turn a log line or the absence of new output into a terminal state. Before replacing a job verify the old process and its descendants are gone. A stopped worker either returns a partial result or hands off the exact remaining step.

Subscribe to completion events where available. Any watchdog needs both an overall deadline and a bounded number of observations. Do not poll indefinitely, restart on observation timeout alone, or rerun a frozen job merely to recover its log. Read the existing streams and artifact receipts. During longer waits, use independent read-only work, review, and hygiene checks rather than adding load to a controlled run.

## Patrol and pauses

Run [`tools/check-workspace.cx`](../../tools/check-workspace.cx) during each orchestrator patrol. Look for unauthorized checkouts, duplicate jobs, active write conflicts, low disk space and abandoned locks. Clean only finished paths you own after checking open handles and retaining cited logs and seals. Do not claim someone else's change from the index or delete unfamiliar files. Keep one `.claude/worktrees/v{version}` per active version and no temporary repositories.

Pause work with a named reason, scope, owner, effective time and resume event. For a quiet run, state which heavy commands are prohibited and whether current children must finish or stop. Record both target evidence and host load; classify a timeout from its actual return class and emitting code before deciding whether it was load. Once the pause clears, release the stated scope explicitly.

## Escalation and handoff

When one step stops, assign its smallest actionable next step without excluding independent work. Recover hung jobs only by their verified handles. If the same failure appears again on the same input, inspect its first refusal or timeout path and return evidence instead of changing the label and retrying. Send concise updates on new evidence, decisions, and deadlines at risk. Keep qualification on the version's exact candidate; don't conflate diagnostic reruns with release proof.
