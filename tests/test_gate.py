import json
import unittest
from unittest.mock import patch

from automation import gate
from automation.gate import GATES, authorize, linked_issue, validate
from automation.source_check import prohibited


class GateTests(unittest.TestCase):
    def setUp(self):
        self.policy = dict(project_state="running", active_gate="G01", completed_gates=[],
                           suspended_gate=None, resume_target=None, eligible_issues=["MMO-G01-01"],
                           bootstrap_exception={"scope": "repository"})
        self.registry = {"issues": [{"id": "MMO-G01-01", "gate": "G01", "github_issue_number": 8},
                                    {"id": "MMO-G02-01", "gate": "G02", "github_issue_number": 15}]}

    def check(self, number, paths, resume=False):
        authorize(self.policy, self.registry, issue_number=number, paths=paths, owner_resume=resume)

    def test_setup_allowed(self):
        self.check(8, ["docs/game.md"])

    def test_locked_gate(self):
        with self.assertRaises(ValueError):
            self.check(15, ["docs/game.md"])

    def test_game_source_during_setup(self):
        for path in ["Source/Hero.cpp", "docs/Hero.uasset"]:
            with self.subTest(path=path), self.assertRaises(ValueError):
                self.check(8, [path])

    def test_paused_resume_is_narrow(self):
        self.policy.update(project_state="paused", active_gate=None, suspended_gate="G01", eligible_issues=[])
        self.check(None, ["governance/gates.json"], True)
        with self.assertRaises(ValueError):
            self.check(None, ["governance/gates.json", "Source/game.cpp"], True)
        with self.assertRaises(ValueError):
            self.check(None, ["governance/gates.json"])
        validate({**self.policy, "project_state": "running", "active_gate": "G01",
                  "suspended_gate": None, "eligible_issues": ["MMO-G01-01"]})
        with self.assertRaises(ValueError):
            validate({**self.policy, "suspended_gate": "G02"})

    def test_terminal(self):
        self.policy.update(project_state="completed", active_gate=None, eligible_issues=[])
        with self.assertRaises(ValueError):
            self.check(None, ["governance/gates.json"], True)

    def test_invalid_states(self):
        for update in ({"active_gate": None}, {"active_gate": "G05"}, {"completed_gates": ["G03"]},
                       {"project_state": "paused"}, {"eligible_issues": ["MMO-G02-01"]}):
            with self.subTest(update=update), self.assertRaises(ValueError):
                validate({**self.policy, **update})

    def test_issue_reference(self):
        self.assertEqual(linked_issue("A fix\nCloses #8"), 8)
        for text in ("", "Closes #8\nCloses #9", "Closes #0"):
            with self.assertRaises(ValueError):
                linked_issue(text)

    def test_exactly_one_gate_and_no_work_when_paused(self):
        for update in ({"active_gate": ["G00", "G01"]}, {"active_gates": ["G00", "G01"]},
                       {"project_state": "paused", "active_gate": None, "suspended_gate": "G01",
                        "eligible_issues": ["MMO-None-01"]}):
            with self.subTest(update=update), self.assertRaises(ValueError):
                validate({**self.policy, **update})
        with self.assertRaisesRegex(ValueError, "active_gate"):
            gate.parse_json('{"active_gate":"G00","active_gate":"G01"}')

    def test_registry_unique_issue_and_gate(self):
        issue = self.registry["issues"][0]
        for extra in (dict(issue, github_issue_number=90), dict(issue, id="MMO-G01-03"),
                      dict(issue, id="MMO-G01-02", gate="G02", github_issue_number=90),
                      dict(issue, id="MMO-G01-02", github_issue_number=90,
                           github_labels=["gate: G01", "gate: G02"])):
            with self.subTest(extra=extra), self.assertRaises(ValueError):
                authorize(self.policy, {"issues": [issue, extra]}, issue_number=8, paths=["README.md"])

    def test_lifecycle_through_pull_request_guard(self):
        def running(index):
            return dict(project_state="running", active_gate=GATES[index], completed_gates=list(GATES[:index]),
                        eligible_issues=[f"MMO-{GATES[index]}-01"], suspended_gate=None, resume_target=None)

        def inactive(policy, state, *, suspended=None, target=None, accepted=False):
            history = policy["completed_gates"] + ([policy["active_gate"]] if accepted else [])
            return dict(project_state=state, active_gate=None, completed_gates=history, eligible_issues=[],
                        suspended_gate=suspended, resume_target=target)

        def check(before, after, *, paths=("governance/gates.json", "governance/decision.json"),
                  approved=True, decision=None, comment=None, commenter="owner"):
            target = (before["suspended_gate"] or before["resume_target"]
                      or after["active_gate"] or after["resume_target"] or before["active_gate"])
            repo = {"owner": {"login": "owner"}, "full_name": "owner/project"}
            pr = {"user": {"login": "owner"}, "body": "Closes #1", "number": 7,
                  "base": {"sha": "base", "repo": repo}, "head": {"sha": "head", "repo": repo}}
            rows = [{"github_issue_number": i + 1, "id": f"MMO-{g}-01", "gate": g}
                    for i, g in enumerate(GATES)]
            rows.append({"github_issue_number": 99, "id": "MMO-G08-02", "gate": "G08"})
            current = before["active_gate"]
            if current:
                pr["body"] = f"Closes #{GATES.index(current) + 1}"
            intent = "paused" if after["suspended_gate"] else "accepted"
            evidence = {"owner": "owner", "date": "2026-12-02", "decision": intent,
                        "gate": current, "record": "https://github.com/owner/project/issues/1"}
            files = {"base:governance/gates.json": before, "head:governance/gates.json": after,
                     "base:governance/issues.json": {"issues": rows}, "head:governance/issues.json": {"issues": rows},
                     "head:governance/decision.json": evidence if decision is None else decision}
            def git(args):
                if args[1] == "show":
                    return json.dumps(files[args[-1]]).encode()
                return ("\0".join(paths) + "\0").encode()
            body = comment or f"Activate {target} base head"
            comments = [{"user": {"login": commenter}, "body": body}] if approved else []
            with patch.object(gate.subprocess, "check_output", side_effect=git), \
                    patch.object(gate, "owner_comments", return_value=comments):
                return gate.check_pull_request({"pull_request": pr})

        g04, g08 = running(4), running(8)
        paused = inactive(g04, "paused", suspended="G04")
        accepted = inactive(g08, "paused", target="G09", accepted=True)
        check(g04, paused)
        check(paused, g04)
        check(g08, accepted)
        check(accepted, running(9))
        check(g08, inactive(g08, "completed", accepted=True))
        check(g08, running(9))  # acceptance starts the successor at once (owner, 2026-12-10)
        check(running(11), inactive(running(11), "completed", accepted=True))
        for before, after in ((paused, running(5)), (g04, inactive(g04, "paused", target="G04")),
                              (g04, inactive(g04, "completed")), (g08, running(10)),
                              (g08, inactive(g08, "paused", suspended="G09", accepted=True)),
                              (inactive(g08, "completed", accepted=True), running(9))):
            with self.subTest(before=before, after=after), self.assertRaises(ValueError):
                check(before, after)
        for kwargs in ({"approved": False}, {"paths": ("governance/gates.json", "Source/game.cpp")}):
            with self.subTest(kwargs=kwargs), self.assertRaises(ValueError):
                check(accepted, running(9), **kwargs)
        # A running gate changes only on the owner's one comment for this exact head (owner, 2026-12-11).
        for kwargs in ({"approved": False}, {"commenter": "someone"}, {"comment": "Activate G09 base other"},
                       {"comment": "Activate G08 base head"}):
            with self.subTest(kwargs=kwargs), self.assertRaisesRegex(ValueError, "Activate G09 base head"):
                check(g08, running(9), **kwargs)
        with self.assertRaisesRegex(ValueError, "Activate G04 base head"):
            check(g04, paused, approved=False)
        with self.assertRaisesRegex(ValueError, "Activate G09 base head"):
            check(g08, accepted, approved=False)  # accept and pause: the comment names the next gate
        # The registry and the decision record need the same comment; package acceptance records do not.
        for paths in (("governance/issues.json",), ("governance/decision.json",)):
            check(g08, g08, paths=paths)
            with self.subTest(paths=paths), self.assertRaisesRegex(ValueError, "Activate G08 base head"):
                check(g08, g08, paths=paths, approved=False)
        check(g08, g08, paths=("governance/project.json",), approved=False)
        # The acceptance records its exit package on the board in the same change and under the same comment.
        with_board = ("governance/gates.json", "governance/decision.json", "governance/project.json")
        check(g08, running(9), paths=with_board)
        check(running(11), inactive(running(11), "completed", accepted=True), paths=with_board)
        with self.assertRaisesRegex(ValueError, "Activate G09 base head"):
            check(g08, running(9), paths=with_board, approved=False)
        with self.assertRaises(ValueError):
            check(g08, running(9), paths=with_board + ("docs/gates.md",))
        with self.assertRaises(ValueError):
            check(g08, accepted, decision={})
        package_decision = {"owner": "owner", "date": "2026-12-02", "decision": "package_authorized",
                            "gate": "G08", "record": "https://github.com/owner/project/issues/9"}
        check(g08, dict(g08, eligible_issues=["MMO-G08-02"]), decision=package_decision)
        with self.assertRaisesRegex(ValueError, "at least one"):
            check(g08, dict(g08, eligible_issues=[]), decision=package_decision)
        with self.assertRaisesRegex(ValueError, "at least one"):
            check(accepted, dict(running(9), eligible_issues=[]))
        with self.assertRaises(ValueError):
            check(g08, accepted, decision=package_decision)
        bootstrap = dict(self.policy, eligible_issues=["MMO-G01-01"])
        check(bootstrap, running(1), decision={"gate": "G00", "owner": "owner", "decision": "accepted",
                                               "date": "2026-12-02", "record": "https://github.com/owner/project/issues/7"})
        with self.assertRaises(ValueError):
            check(running(0), dict(running(0), bootstrap_exception={"scope": "repository"},
                                   active_gate="G01", eligible_issues=["MMO-G01-01"]))

    def test_owner_exception_lane(self):
        paused = dict(project_state="paused", active_gate=None, completed_gates=["G00", "G01", "G02"],
                      eligible_issues=[], suspended_gate=None, resume_target="G03")
        rows = [{"github_issue_number": 22, "id": "MMO-G03-01", "gate": "G03"}]
        repo = {"owner": {"login": "owner"}, "full_name": "owner/project"}

        def check(paths, *, comment="Exception base head", author="owner", commenter="owner", fork=False):
            pr = {"user": {"login": author}, "body": "", "number": 7, "base": {"sha": "base", "repo": repo},
                  "head": {"sha": "head", "repo": {"full_name": "someone/fork"} if fork else repo}}
            files = {"base:governance/gates.json": paused, "base:governance/issues.json": {"issues": rows},
                     "head:governance/gates.json": paused}

            def git(args):
                if args[1] == "show":
                    return json.dumps(files[args[-1]]).encode()
                return ("\0".join(paths) + "\0").encode()
            comments = [{"user": {"login": commenter}, "body": comment}] if comment else []
            with patch.object(gate.subprocess, "check_output", side_effect=git), \
                    patch.object(gate, "owner_comments", return_value=comments):
                return gate.check_pull_request({"pull_request": pr})

        tooling = (".claude/hooks/command_guard.py", "CLAUDE.md", "docs/content-research.md",
                   "tests/test_claude_hooks.py", ".gitignore")
        self.assertEqual(check(tooling), list(tooling))
        for kwargs in ({"comment": None}, {"comment": "Exception base other"}, {"comment": "Activate G03 base head"},
                       {"commenter": "visitor"}, {"author": "visitor"}, {"fork": True}):
            with self.subTest(**kwargs), self.assertRaisesRegex(ValueError, "Exception base head"):
                check(tooling, **kwargs)
        # Everything outside game/ and governance/ joins the lane, so no change needs a bypass (owner, 2026-12-11).
        others = ("automation/gate.py", "tests/test_gate.py", "docs/gates.md", "docs/game.md", "AGENTS.md",
                  "CONTRIBUTING.md", "README.md", ".github/workflows/pr-validation.yml", ".gitattributes")
        self.assertEqual(check(tooling + others), list(tooling + others))
        with self.assertRaisesRegex(ValueError, "Exception base head"):
            check(others, comment=None)
        for extra in ("game/Source/RoadsOfJade/ZoneProbe.cpp", "Game/Source/RoadsOfJade/ZoneProbe.cpp",
                      "game/Config/DefaultGame.ini", "governance/gates.json", "Governance/issues.json",
                      "governance/project.json"):
            with self.subTest(extra=extra), self.assertRaises(ValueError) as caught:
                check(tooling + (extra,))
            self.assertNotIn("can pass with the owner's comment", str(caught.exception))
        with self.assertRaisesRegex(ValueError, "No active gate"):
            gate.check_change({"user": {"login": "owner"}, "body": "", "number": 7,
                               "base": {"sha": "base", "repo": repo}, "head": {"sha": "head", "repo": repo}},
                              list(tooling), paused, {"issues": rows}, lambda path: None,
                              lambda: [{"user": {"login": "owner"}, "body": "Exception base head"}])

    def test_design_lane(self):
        paused = dict(project_state="paused", active_gate=None, completed_gates=["G00", "G01", "G02"],
                      eligible_issues=[], suspended_gate=None, resume_target="G03")
        rows = [{"github_issue_number": 22, "id": "MMO-G03-01", "gate": "G03"}]
        repo = {"owner": {"login": "owner"}, "full_name": "owner/project"}
        record = "| Editable source and export | `art-source/props/case.blend`, `game/Content/RoadsOfJade/Art/SM_Case.uasset` |"
        readme = "| Editable source and export | `art-source/props/cargo-case.blend` |"

        def check(paths, *, records=(record,), deleted=(), comment=None, blobs=None, policy=paused, typechanged=(),
                  links=()):
            pr = {"user": {"login": "owner"}, "body": "Closes #22", "number": 7, "base": {"sha": "base", "repo": repo},
                  "head": {"sha": "head", "repo": repo}}
            files = {"base:governance/gates.json": policy, "base:governance/issues.json": {"issues": rows},
                     "head:governance/gates.json": policy}
            texts = {f"head:docs/provenance/record-{i}.md": text for i, text in enumerate(records)}
            texts["head:docs/provenance/README.md"] = readme

            def git(args, **kwargs):
                if args[1] == "show":
                    key = args[-1]
                    if key.lower().endswith((".uasset", ".umap")):
                        revision, path = key.split(":", 1)
                        if revision == "head" and path in deleted:
                            raise gate.subprocess.CalledProcessError(128, args)
                        return (blobs or {}).get(key, (blobs or {}).get(path, b"\x00mesh data"))
                    return texts[key].encode() if key in texts else json.dumps(files[key]).encode()
                if args[1] == "ls-tree":
                    return "".join(f"docs/provenance/record-{i}.md\0" for i in range(len(records))).encode() + \
                        b"docs/provenance/README.md\0"
                if "--raw" in args:
                    modes = {p: "160000" if p in links else "100644" for p in paths}
                    return "".join(f":{modes[p]} {modes[p]} {'1' * 40} {'2' * 40} M\0{p}\0" for p in paths).encode()
                status = {**dict.fromkeys(paths, "M"), **dict.fromkeys(typechanged, "T"), **dict.fromkeys(deleted, "D")}
                letters = [arg.split("=", 1)[1] for arg in args if arg.startswith("--diff-filter=")]
                listed = [p for p in paths if not letters or status[p] in letters[0]]
                return "".join(f"{p}\0" for p in listed).encode()
            comments = [{"user": {"login": "owner"}, "body": comment}] if comment else []
            with patch.object(gate.subprocess, "check_output", side_effect=git), \
                    patch.object(gate, "owner_comments", return_value=comments):
                return gate.check_pull_request({"pull_request": pr})

        design = ("docs/design/caravan-sound.md", "docs/content-research.md", "docs/provenance/record-0.md",
                  "art-source/props/case.blend", "game/Content/RoadsOfJade/Art/SM_Case.uasset")
        self.assertEqual(check(design), list(design))
        self.assertEqual(check(("docs/design/map-sketch.md",), records=()), ["docs/design/map-sketch.md"])
        self.assertEqual(check(("art-source/old/removed.blend",), deleted=("art-source/old/removed.blend",)),
                         ["art-source/old/removed.blend"])
        with self.assertRaisesRegex(ValueError, "names art-source/props/new.blend"):
            check(("art-source/props/new.blend",))
        # The README's example is no record, and a record names a path as a whole `path` token (GATE-PROV-02).
        gong = "game/Content/RoadsOfJade/Audio/S_Gong.uasset"
        for asset, records in (("art-source/props/cargo-case.blend", (record,)),
                               (gong, (f"https://github.com/example/other-game/blob/main/{gong}",)),
                               (gong, (f"`{gong}.bak`",)), ("art-source/props/case", (record,))):
            with self.subTest(asset=asset, records=records), self.assertRaisesRegex(ValueError, "provenance"):
                check((asset,), records=records)
        with self.assertRaisesRegex(ValueError, "provenance"):
            check(("game/Content/RoadsOfJade/Maps/L_Huayin.umap",), records=())
        for code in ("game/Source/RoadsOfJade/ZoneProbe.cpp", "game/Content/RoadsOfJade/Data/DA_Prices.uasset",
                     "game/Content/RoadsOfJade/Blueprints/BP_Caravan.uasset", "game/Config/DefaultEngine.ini",
                     "docs/game.md", "automation/gate.py", "governance/issues.json"):
            with self.subTest(code=code), self.assertRaises(ValueError):
                check(("docs/design/notes.md", code))
        guard = "| Asset | `game/Content/RoadsOfJade/Characters/BP_Guard.uasset`, `game/Content/RoadsOfJade/Characters/SK_Guard.uasset`, `game/Content/RoadsOfJade/Maps/L_Huayin.umap` |"
        own_class = b"\x0b\x00\x00\x00SK_Guard_C\x00\x00\x00\x00\x00BlueprintGeneratedClass\x00"
        for asset, blob in (("game/Content/RoadsOfJade/Characters/BP_Guard.uasset", None),
                            ("game/Content/RoadsOfJade/Characters/SK_Guard.uasset", own_class)):
            with self.subTest(asset=asset), self.assertRaisesRegex(ValueError, "gameplay logic"):
                check((asset,), records=(guard,), blobs={asset: blob} if blob else None)
        self.assertEqual(check(("game/Content/RoadsOfJade/Characters/SK_Guard.uasset",), records=(guard,)),
                         ["game/Content/RoadsOfJade/Characters/SK_Guard.uasset"])
        self.assertEqual(check(("game/Content/RoadsOfJade/Maps/L_Huayin.umap",), records=(guard,),
                               blobs={"game/Content/RoadsOfJade/Maps/L_Huayin.umap": b"LevelScriptBlueprint"}),
                         ["game/Content/RoadsOfJade/Maps/L_Huayin.umap"])
        # Art that only references a Blueprint class (a notify, a post-process AnimBlueprint) defines no logic;
        # a Blueprint defines its own <name>_C class (GATE-DESIGN-03).
        walk = "game/Content/RoadsOfJade/Characters/A_Guard_Walk.uasset"
        for asset, blob in ((walk, b"\x00AN_Footstep_C\x00\x00BlueprintGeneratedClass\x00Default__AN_Footstep_C\x00"),
                            ("game/Content/RoadsOfJade/Characters/Guard.uasset",
                             b"\x00BlueprintGeneratedClass\x00Default__Guard_Cart_C\x00"),
                            ("game/Content/RoadsOfJade/Characters/SK_Guard.uasset", b"\x00ABP_GuardFace_C\x00\x00AnimBlueprintGeneratedClass\x00"),
                            ("game/Content/RoadsOfJade/Characters/Walk.uasset",
                             b"\x00A_Guard_Walk_C\x00\x00BlueprintGeneratedClass\x00"),
                            # Art that uses a C++ class of the game module (a notify, asset user data) is art too.
                            (walk, b"\x00AnimSequence\x00/Script/Engine\x00/Script/RoadsOfJade\x00AnimNotify_Footstep\x00"),
                            ("game/Content/RoadsOfJade/Art/SM_Lantern.uasset",
                             b"\x00StaticMesh\x00/Script/RoadsOfJade\x00LanternUserData\x00")):
            with self.subTest(asset=asset):
                self.assertEqual(check((asset,), records=(f"`{asset}`",), blobs={asset: blob}), [asset])
        renamed = "game/Content/RoadsOfJade/Characters/guard.uasset"
        with self.assertRaisesRegex(ValueError, "gameplay logic"):
            check((renamed,), records=(f"`{renamed}`",), blobs={renamed: b"\x00Guard_C\x00BlueprintGeneratedClass\x00"})
        # Windows checkouts ignore case, so the name and suffix checks do as well (GATE-DESIGN-07).
        for asset, blob in (("game/Content/RoadsOfJade/Characters/Guard.UASSET", b"\x00Guard_C\x00BlueprintGeneratedClass\x00"),
                            # The class default object Default__<name>_C defines the class too (GATE-DESIGN-07 input).
                            ("game/Content/RoadsOfJade/Characters/Guard.UASSET",
                             b"\x00Blueprint\x00BlueprintGeneratedClass\x00Default__Guard_C"),
                            ("game/Content/RoadsOfJade/Characters/bp_Guard.uasset", None)):
            with self.subTest(asset=asset), self.assertRaisesRegex(ValueError, "gameplay logic"):
                check((asset,), records=(f"`{asset}`",), blobs={asset: blob} if blob else None)
        # A Git LFS pointer hides the asset from the scan, so it needs a gate package as well (GATE-DESIGN-04).
        pointer = b"version https://git-lfs.github.com/spec/v1\noid sha256:" + b"0" * 64 + b"\nsize 48211\n"
        for asset in ("game/Content/RoadsOfJade/Characters/B_Guard.uasset", "game/Content/RoadsOfJade/Art/Guard.uasset"):
            with self.subTest(asset=asset), self.assertRaisesRegex(ValueError, "Git LFS"):
                check((asset,), records=(f"`{asset}`",), blobs={f"head:{asset}": pointer})
        # Deleting a Blueprint or stripping its logic is a gameplay change as well (Codex review on PR #150).
        blueprint = "game/Content/RoadsOfJade/Characters/BP_Guard.uasset"
        skeleton = "game/Content/RoadsOfJade/Characters/SK_Guard.uasset"
        for paths, deleted, blobs in (((blueprint,), (blueprint,), None),
                                      ((skeleton,), (skeleton,), {f"base:{skeleton}": own_class}),
                                      ((skeleton,), (), {f"base:{skeleton}": own_class,
                                                         f"head:{skeleton}": b"\x00mesh data"})):
            with self.subTest(paths=paths, deleted=deleted), self.assertRaisesRegex(ValueError, "gameplay logic"):
                check(paths, records=(guard,), deleted=deleted, blobs=blobs)
        self.assertEqual(check((skeleton,), records=(), deleted=(skeleton,)), [skeleton])
        # Gameplay data, AI and input assets are programming too, by name or by content (GATE-DESIGN-01).
        folder = "game/Content/RoadsOfJade/Characters/"
        named = [f"{folder}{prefix}Bandit.uasset" for prefix in ("DT_", "DA_", "CT_", "BT_", "BB_", "ST_", "IA_", "IMC_")]
        marked = {f"{folder}SM_Bandit{i}.uasset": b"/Script/Engine\x00" + marker for i, marker in enumerate(
            (b"DataTable", b"CurveTable", b"BehaviorTree", b"BlackboardData", b"StateTree", b"InputMappingContext",
             b"InputAction"))}
        marked["game/Content/RoadsOfJade/Environment/SM_LootDrops.uasset"] = b"/Script/Engine\x00DataTable"
        for asset in named + list(marked):
            with self.subTest(asset=asset), self.assertRaisesRegex(ValueError, "gameplay logic"):
                check((asset,), records=(f"`{asset}`",), blobs=marked)
        # A World Partition map keeps each placed actor in its own package outside Maps/ (GATE-DESIGN-02);
        # the map's record covers them, and a placed Blueprint actor is level design like the .umap itself.
        world = ("game/Content/RoadsOfJade/Maps/L_Huayin.umap",
                 "game/Content/__ExternalActors__/RoadsOfJade/Maps/L_Huayin/7/QK/0Z1A2B3C4D5E6F7G8H9I0J.uasset",
                 "game/Content/__ExternalObjects__/RoadsOfJade/Maps/L_Huayin/3/AB/5C6D7E8F9G0H1I2J3K4L5M.uasset")
        placed = {world[1]: b"/Script/Engine\x00BlueprintGeneratedClass\x00BP_Caravan_C"}
        self.assertEqual(check(world, records=(f"`{world[0]}`",), blobs=placed), list(world))
        self.assertEqual(check(world[1:2], records=(f"`{world[0]}`",), blobs=placed), list(world[1:2]))
        with self.assertRaisesRegex(ValueError, "provenance"):
            check(world[1:2], records=("`game/Content/RoadsOfJade/Maps/L_Hua.umap`",))
        # Only the data scan is skipped there: a Blueprint saved into a map's folder still defines its own class.
        saved = "game/Content/__ExternalActors__/RoadsOfJade/Maps/L_Huayin/0/AB/Guard.uasset"
        for blob in (b"\x08\x00\x00\x00Guard_C\x00ab\x00BlueprintGeneratedClass\x00", pointer):
            with self.subTest(blob=blob), self.assertRaises(ValueError):
                check((saved,), records=(f"`{world[0]}`",), blobs={saved: blob})
        for outside in ("game/Content/__ExternalActors__/RoadsOfJade/Data/L_Huayin/7/QK/0Z1A.uasset",
                        "game/Content/__ExternalActors__/RoadsOfJade/Maps/L_Huayin/7/QK/BP_Caravan.uasset"):
            with self.subTest(outside=outside), self.assertRaises(ValueError):
                check((outside,), records=(f"`{outside}` `{world[0]}`",))
        # A symlink replaced by real bytes (status T) needs a record as well (GATE-PROV-03).
        banner = "game/Content/RoadsOfJade/Art/T_Banner.uasset"
        with self.assertRaisesRegex(ValueError, "names " + banner):
            check((banner,), records=(), typechanged=(banner,))
        # A submodule or symlink brings in content the check never reads, so it needs a gate package (GATE-DESIGN-08).
        vendor = "game/Content/RoadsOfJade/Art/VendorPack"
        for link in (vendor, "art-source/props/case.blend"):
            with self.subTest(link=link), self.assertRaisesRegex(ValueError, "submodule"):
                check((link,), records=(f"`{link}`",), links=(link,))
        # Links stay refused in the owner exception lane too, and the message names them, not gameplay logic.
        with self.assertRaisesRegex(ValueError, "is a symlink or submodule") as caught:
            check((".claude/skills",), records=(), links=(".claude/skills",), comment="Exception base head")
        self.assertNotIn("gameplay logic", str(caught.exception))
        # Every PR needs provenance for its assets, packaged work and Blueprint drops included (GATE-PROV-01).
        running = dict(paused, project_state="running", active_gate="G03", resume_target=None,
                       eligible_issues=["MMO-G03-01"])
        cart = ("game/Source/RoadsOfJade/Cargo.cpp", "game/Content/RoadsOfJade/Art/SM_CargoCart.uasset")
        self.assertEqual(check(cart, records=(f"`{cart[1]}`",), policy=running), list(cart))
        self.assertEqual(check((vendor,), records=(f"`{vendor}`",), links=(vendor,), policy=running), [vendor])
        # The Windows checkout ignores case, so a case variant of an asset folder needs a record too.
        for paths in (cart, (blueprint, skeleton), ("game/Content/RoadsOfJade/Data/DT_Prices.uasset",),
                      (cart[0], "game/content/RoadsOfJade/Art/SM_X.uasset"), (cart[0], "Art-Source/props/x.blend")):
            with self.subTest(paths=paths), self.assertRaisesRegex(ValueError, "provenance"):
                check(paths, records=(), policy=running)
        # The owner registers external material through the exception lane, also while paused (GATE-DESIGN-05).
        register = ("governance/source-policy.json", "docs/provenance/record-0.md", "art-source/props/case.blend")
        self.assertEqual(check(register, comment="Exception base head"), list(register))
        with self.assertRaisesRegex(ValueError, "Exception base head"):
            check(register)
        self.assertEqual(check(("docs/design/notes.md", ".claude/commands/content.md"), comment="Exception base head"),
                         ["docs/design/notes.md", ".claude/commands/content.md"])
        with self.assertRaisesRegex(ValueError, "Exception base head"):
            check(("docs/design/notes.md", ".claude/commands/content.md"))

    def test_secret_filter(self):
        self.assertFalse(prohibited(".env.example", b"PLACEHOLDER="))
        self.assertTrue(prohibited(".env", b""))
        self.assertTrue(prohibited("docs/data.txt", b"ghp_" + b"x" * 36))
