---
name: "source-command-handover"
description: "Migrated source command `handover`"
---

# source-command-handover

Use this skill when the user asks to run the migrated source command `handover`.

## Command Template

Hand the open work to a new session.

1. Commit and push everything on the topic branch first; nothing stays uncommitted. Clean up as `AGENTS.md` section 11 says before you write the block.
2. Write one block in English that a fresh session can paste as its first message:

```
Handover: Roads of Jade
Route: <model-id> <effort> (from AGENTS.md "Model routing")
Package: <MMO-Gxx-yy> (#<issue>) or "design: <topic>"
Branch: <branch> at <head SHA>, PR #<n> or "no PR yet"
Gate state: <running Gxx | paused, next Gxx>
Done: <what is finished and verified, with the checks and their results>
Open: <what remains, in order>
Next step: <the single next action>
Owner decisions pending: <closed questions, or "none">
Do not: <traps found, for example a check that only runs on Windows>
Storage: <final state | working copies that stay | deleted and space freed> (AGENTS.md section 11)
```

3. Tell the owner in German, in one line, to continue in a new session with that block.
