Content and live-ops design for $ARGUMENTS (a topic such as "Lunar New Year event", "wardrobe and dyes", "daily contracts" or "town life in Huayin").

Design work proposes; it does not change the gate plan. Chat with the owner in German.

1. Read `docs/game.md`, `docs/content-research.md` (the research catalog, the owner decisions recorded so far and the open questions) and the issues that already carry designs for the topic, such as #68 (fortresses, supply, guilds) and the decision logs #100 to #102 (`gh api repos/Maeximilion/roads-of-jade/issues/<number> --jq .body`). Build on those drafts instead of proposing them again as new; note which owner decisions the topic depends on.
2. Think from first principles and show the steps: which player motive the content serves (progress, mastery, collection, expression, social, novelty), and the fixed constraints: server authority, PvP fairness and visibility (G06), no power for money (`CLAUDE.md` hard rule 3), provenance of every asset, the legal guardrails for random rewards, and the effort of a very small team.
3. Give two to four options, each with mechanics, Roads of Jade angle (caravans, the three towns, Trader, Hunter, Thief), effort S/M/L/XL, risks and the earliest gate it fits. Recommend one.
4. Ask the owner closed questions one at a time (`AskUserQuestion`), recommendation first. Record the owner's own ideas verbatim in the result.
5. Output: the answer in chat, or a private artifact page for longer catalogs. Design documents go to `docs/design/` (or `docs/content-research.md`) through the design lane, which is open in every project state (`docs/gates.md`); they stay proposals until the owner decides. New work packages only through the owner's governance change.
6. Broad research across many sources: the saved workflow `content-research` (`.claude/workflows/content-research.js`, args `{ "topic": "...", "today": "YYYY-MM-DD" }`), only on the owner's opt-in.
