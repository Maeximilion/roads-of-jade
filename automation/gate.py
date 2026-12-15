"""Authorize pull requests from policy and registry read from the trusted base."""

from datetime import date
import json
import os
from pathlib import Path
import re
import subprocess
import sys
from urllib.request import Request, urlopen

GATES = tuple(f"G{number:02d}" for number in range(12))
RESUME_FILES = {"governance/gates.json", "governance/issues.json", "governance/decision.json"}
# A gate decision may also record its exit package on the board, so the owner's one comment covers both.
DECISION_FILES = RESUME_FILES | {"governance/project.json"}
SETUP_FILES = {"README.md", "AGENTS.md", "CONTRIBUTING.md", "SECURITY.md", ".gitignore", ".gitattributes"}
SETUP_DIRS = {".github", ".githooks", "automation", "tests", "docs", "governance"}
# Design lane (owner, 2026-12-10): ideas, plans, design documents, art, sound, models and maps are never
# blocked by a gate. Every changed asset needs a provenance record. Code, configuration, gameplay data,
# automation, workflows and governance stay behind the gates.
DESIGN_FILES = {"docs/content-research.md"}
# World Partition maps save each placed actor and object as its own package under <kind>/<map path>/x/yy/.
MAP_PACKAGE_DIRS = tuple(f"game/Content/{kind}/RoadsOfJade/Maps/"
                         for kind in ("__ExternalActors__", "__ExternalObjects__"))
DESIGN_DIRS = ("docs/design/", "docs/provenance/", "art-source/") + tuple(
    f"game/Content/RoadsOfJade/{folder}/" for folder in ("Art", "Audio", "Characters", "Environment", "Maps", "VFX")
) + MAP_PACKAGE_DIRS
# Lower case: matched against the lower-cased path, because the owner's Windows checkout ignores case.
ASSET_DIRS = ("art-source/", "game/content/")
# Gameplay logic and data inside engine assets stay gated even in design folders: Blueprint-family, data,
# AI and input names by Unreal convention, and any non-map asset whose bytes define its own Blueprint class
# or (outside World Partition map packages) name an engine gameplay class. Art imports C++ classes of the game
# module too (a notify, asset user data), so the module name is no marker: a data asset of a game class is
# caught by its DA_ name or the Data/ folder.
LOGIC_PREFIXES = ("BP_", "BPI_", "BPF_", "BPML_", "WBP_", "ABP_", "GA_", "GE_", "EUW_", "EUB_",
                  "DT_", "DA_", "CT_", "BT_", "BB_", "ST_", "IA_", "IMC_")
BLUEPRINT_MARKER = b"BlueprintGeneratedClass"
LOGIC_MARKERS = (b"DataTable", b"CurveTable", b"BehaviorTree", b"BlackboardData", b"StateTree",
                 b"InputMappingContext", b"InputAction")
# Owner exception lane: repository tooling outside the gate plan, admitted per revision by the owner's comment.
# The source register is in it so the owner can approve external art, sound and fonts in any project state.
EXCEPTION_FILES = {"CLAUDE.md", ".gitignore", "tests/test_claude_hooks.py", "governance/source-policy.json"} | DESIGN_FILES
EXCEPTION_DIRS = (".claude/",) + DESIGN_DIRS
# Everything outside the game project and the governance files is repository tooling and docs: it passes the
# owner exception lane, so no change ever needs a ruleset bypass (owner, 2026-12-11). Matched in lower case,
# because the owner's Windows checkout ignores case.
GATED_PREFIXES = ("game/", "governance/")
GAME_EXTENSIONS = {".uasset", ".umap", ".uproject", ".cpp", ".h", ".fbx", ".wav", ".ogg"}
POLICY_FIELDS = {"schema_version", "project_state", "active_gate", "completed_gates", "suspended_gate",
                 "resume_target", "eligible_issues", "bootstrap_exception"}


def parse_json(data):
    def unique_fields(pairs):
        result = {}
        for key, value in pairs:
            if key in result:
                raise ValueError(f"Duplicate governance field: {key}")
            result[key] = value
        return result
    return json.loads(data, object_pairs_hook=unique_fields)


def linked_issue(body):
    matches = re.findall(r"^Closes #([1-9]\d*)[ \t]*\r?$", body or "", flags=re.MULTILINE | re.IGNORECASE)
    if len(matches) != 1:
        raise ValueError("Reference exactly one registered issue on a separate 'Closes #N' line.")
    return int(matches[0])


def validate(policy):
    if not isinstance(policy, dict) or set(policy) - POLICY_FIELDS:
        raise ValueError("Unexpected gate fields; use only active_gate to mark the active gate.")
    if "schema_version" in policy and (type(policy["schema_version"]) is not int or policy["schema_version"] != 1):
        raise ValueError("Unsupported gate policy version.")
    state = policy["project_state"]
    active = policy["active_gate"]
    completed = policy["completed_gates"]
    suspended, target = policy["suspended_gate"], policy["resume_target"]
    if not isinstance(completed, list) or completed != list(GATES[:len(completed)]):
        raise ValueError("Completed gates must form an ordered prefix.")
    next_gate = GATES[len(completed)] if len(completed) < len(GATES) else None
    bootstrap = policy.get("bootstrap_exception")
    if bootstrap is not None and (not isinstance(bootstrap, dict) or not bootstrap or completed):
        raise ValueError("The repository bootstrap is only valid before G00 acceptance.")
    expected = "G01" if bootstrap else next_gate
    if state == "running":
        if active is None or active != expected or suspended is not None or target is not None:
            raise ValueError("Invalid running gate.")
    elif state == "paused":
        if active is not None or not expected or (suspended, target) not in ((expected, None), (None, expected)):
            raise ValueError("Invalid pause or resume target.")
    elif state == "completed":
        if not completed or any(value is not None for value in (active, suspended, target)):
            raise ValueError("Terminal state cannot authorize work.")
    else:
        raise ValueError("Unknown project state.")
    eligible = policy["eligible_issues"]
    if not isinstance(eligible, list) or (state != "running" and eligible):
        raise ValueError("Invalid eligible issue list.")
    if state == "running" and not eligible:
        raise ValueError("A running gate must authorize at least one work package; suspend the gate to wait.")
    if any(not isinstance(key, str) or not re.fullmatch(rf"MMO-{active}-0[1-7]", key) for key in eligible):
        raise ValueError("Only active gate issues may be eligible.")
    if len(eligible) != len(set(eligible)):
        raise ValueError("Duplicate eligible issue.")


def validate_registry(policy, registry):
    ids, numbers = set(), set()
    for row in registry["issues"]:
        key, gate, number = row["id"], row["gate"], row["github_issue_number"]
        if gate not in GATES or not isinstance(key, str) or not re.fullmatch(rf"MMO-{gate}-0[1-7]", key):
            raise ValueError("Registered work packages must name exactly one matching gate.")
        if type(number) is not int or number < 1 or key in ids or number in numbers:
            raise ValueError("Duplicate or invalid registered work package.")
        if "github_labels" in row:
            labels = [label for label in row["github_labels"] if label.startswith("gate:")]
            if labels != [f"gate: {gate}"]:
                raise ValueError("The issue's gate label must match its registered gate.")
        ids.add(key)
        numbers.add(number)
    if not ids.issuperset(policy["eligible_issues"]):
        raise ValueError("Eligible work packages must exist in the issue registry.")


def authorize(policy, registry, *, issue_number, paths, owner_resume=False):
    validate(policy)
    validate_registry(policy, registry)
    if not paths:
        raise ValueError("No changed paths.")
    if policy["project_state"] == "paused" and owner_resume and set(paths) <= DECISION_FILES and "governance/gates.json" in paths:
        return
    if policy["project_state"] != "running":
        raise ValueError("No active gate permits this change.")
    matches = [issue for issue in registry["issues"] if issue["github_issue_number"] == issue_number]
    if len(matches) != 1 or matches[0]["id"] not in policy["eligible_issues"] or matches[0]["gate"] != policy["active_gate"]:
        raise ValueError("Issue is outside the currently authorized work.")
    if policy["active_gate"] == "G01":
        for name in paths:
            p = Path(name)
            if name not in SETUP_FILES and (len(p.parts) < 2 or p.parts[0] not in SETUP_DIRS):
                raise ValueError("G01 permits repository setup paths only.")
            if p.suffix.lower() in GAME_EXTENSIONS:
                raise ValueError("Game assets and implementation are outside repository setup.")


def read_at(ref, path):
    return parse_json(subprocess.check_output(["git", "show", f"{ref}:{path}"]))


def owner_resume_authorized(pr, policy, proposal, comments):
    """Only explicit owner instructions for this exact base, head and gate count."""
    target = policy["suspended_gate"] or policy["resume_target"]
    repo = pr["base"]["repo"]
    owner = repo["owner"]["login"]
    command = f"Activate {target} {pr['base']['sha']} {pr['head']['sha']}"
    return (
        policy["project_state"] == "paused"
        and target in GATES
        and pr["user"]["login"] == owner
        and (pr["head"].get("repo") or {}).get("full_name") == repo["full_name"]
        and proposal["active_gate"] == target
        and proposal["project_state"] == "running"
        and proposal["completed_gates"] == policy["completed_gates"]
        and proposal.get("bootstrap_exception") == policy.get("bootstrap_exception")
        and any(c["user"]["login"] == owner and c["body"].strip() == command for c in comments)
    )


def exception_paths(paths):
    return bool(paths) and all(path in EXCEPTION_FILES or path.startswith(EXCEPTION_DIRS)
                               or not path.lower().startswith(GATED_PREFIXES) for path in paths)


def design_paths(paths):
    return bool(paths) and all(path in DESIGN_FILES or path.startswith(DESIGN_DIRS) for path in paths)


def gameplay_assets(paths, read_blob):
    """Added, modified or deleted engine assets that carry gameplay logic and therefore belong behind the gates.

    read_blob returns the asset's contents at the base and head revisions that have it, so deleting a
    Blueprint or stripping its logic counts as a gameplay change too."""
    found = []
    for path in paths:
        if not path.startswith("game/Content/"):
            continue
        name = path.rsplit("/", 1)[-1]
        # Case-insensitive like the owner's Windows checkout and the engine.
        if name.upper().startswith(LOGIC_PREFIXES):
            found.append(path)
        # A map's actor packages are level design like the .umap: a placed actor may name a Blueprint class or
        # data assets, so only the own-class and LFS checks apply to them.
        elif path.lower().endswith(".uasset") and defines_logic(name, read_blob(path), not path.startswith(MAP_PACKAGE_DIRS)):
            found.append(path)
    return found


def defines_logic(name, blob, markers=True):
    """Art that only references a Blueprint class (an anim notify, a post-process AnimBlueprint) imports the
    marker too; a Blueprint defines its own <name>_C class, a length-prefixed, null-terminated name, and its
    class default object Default__<name>_C."""
    # A Git LFS pointer hides the asset's bytes from the scan, so it fails closed.
    if b"version https://git-lfs.github.com/spec/" in blob or (markers and any(marker in blob for marker in LOGIC_MARKERS)):
        return True
    stem = name.rsplit(".", 1)[0].lower()
    low = blob.lower()
    # Non-ASCII names are stored as UTF-16, so the marker alone decides for them (fail closed).
    own_class = b"\x00" + stem.encode() + b"_c\x00" if stem.isascii() else b""
    default = re.search(rb"default__" + re.escape(stem.encode()) + rb"_c(?!\w)", low)
    return BLUEPRINT_MARKER in blob and (own_class in low or default is not None)


def map_of(path):
    """The .umap whose World Partition package this path is; the record of the map covers it."""
    return "game/Content/" + path.split("/", 3)[3].rsplit("/", 3)[0] + ".umap"


def unrecorded_assets(changed, provenance_text):
    """Added or modified asset files that no docs/provenance record names as a whole `path` token."""
    named = set(re.findall(r"`([^`\n]+)`", provenance_text))
    return [path for path in changed if path.lower().startswith(ASSET_DIRS) and path not in named
            and not (path.startswith(MAP_PACKAGE_DIRS) and map_of(path) in named)]


def owner_exception_authorized(pr, paths, comments):
    """The owner's 'Exception <base> <head>' comment admits tooling-only changes for this exact revision."""
    repo = pr["base"]["repo"]
    owner = repo["owner"]["login"]
    command = f"Exception {pr['base']['sha']} {pr['head']['sha']}"
    return (
        exception_paths(paths)
        and pr["user"]["login"] == owner
        and (pr["head"].get("repo") or {}).get("full_name") == repo["full_name"]
        and any(c["user"]["login"] == owner and c["body"].strip() == command for c in comments)
    )


def owner_comments(pr):
    repo = pr["base"]["repo"]["full_name"]
    number = int(pr["number"])
    url = f"https://api.github.com/repos/{repo}/issues/{number}/comments"
    page = 1
    while True:
        request = Request(f"{url}?per_page=100&page={page}", headers={"Accept": "application/vnd.github+json"})
        with urlopen(request, timeout=15) as response:
            batch = json.load(response)
        yield from batch
        if len(batch) < 100:
            return
        page += 1


def validate_running_change(policy, proposal, evidence, owner):
    """Validate an owner's recorded decision to change a running gate or its work packages."""
    old, new = policy["completed_gates"], proposal["completed_gates"]
    active = policy["active_gate"]
    import_g00 = (policy.get("bootstrap_exception") and old == [] and new == ["G00"]
                  and proposal["active_gate"] == "G01" and not proposal.get("bootstrap_exception"))
    decided_gate = "G00" if import_g00 else active
    if not isinstance(evidence, dict) or evidence.get("owner") != owner or evidence.get("gate") != decided_gate:
        raise ValueError("Gate decision must name its owner and the gate being decided.")
    if any(not isinstance(evidence.get(key), str) or not evidence[key].strip() for key in ("decision", "record", "date")):
        raise ValueError("Gate decision requires its date, decision and evidence reference.")
    date.fromisoformat(evidence["date"])
    decision = evidence["decision"]
    if import_g00:
        if decision not in ("accepted", "accepted_with_hardware_deferral"):
            raise ValueError("Importing G00 requires the owner's G00 acceptance.")
        return
    if policy.get("bootstrap_exception") != proposal.get("bootstrap_exception"):
        raise ValueError("The repository bootstrap cannot be introduced or changed.")
    if new == old:
        if decision == "package_authorized" and proposal["project_state"] == "running" and proposal["active_gate"] == active:
            return
        if decision == "paused" and proposal["project_state"] == "paused" and proposal["suspended_gate"] == active:
            return
        raise ValueError("An unfinished gate requires a package authorization or a decision to suspend it.")
    if decision != "accepted" or new != old + [active]:
        raise ValueError("Gate history requires an explicit acceptance of the active gate.")
    if proposal["project_state"] == "completed":
        return
    if proposal["project_state"] == "running":
        # Owner decision of 2026-12-10: an acceptance may start the next gate at once, so no pause follows.
        # validate() has already required the immediate successor and at least one of its packages.
        return
    if proposal["project_state"] != "paused" or proposal["suspended_gate"] is not None:
        raise ValueError("An accepted gate leads to its running successor or to a pause before it.")


def check_change(pr, paths, policy, registry, read_candidate, comments, allow_exception=False,
                 changed=None, provenance=lambda: "", read_blob=lambda path: b"", links=()):
    """Apply identical policy to local Git snapshots and hash-verified reviewer inputs.

    allow_exception admits the design lane and the owner exception lane. Only the CI policy check
    passes it, so neither lane makes a PR eligible for the automatic paid review (automation/review.py).
    changed lists the added or modified paths, which need provenance records in every PR the CI check sees;
    provenance returns the text of those records. Gameplay logic is classified over every changed path,
    deletions included. links lists symlinks and submodules, whose content the check cannot read.
    """
    proposal = read_candidate("governance/gates.json") if "governance/gates.json" in paths else policy
    validate(proposal)
    logic = ([path for path in paths if path in links] + gameplay_assets(paths, read_blob)) if allow_exception else []
    if allow_exception:
        # Provenance before import holds for every PR, packaged work included, not only for the lanes.
        assets = [path for path in (paths if changed is None else changed) if path.lower().startswith(ASSET_DIRS)]
        missing = unrecorded_assets(assets, provenance()) if assets else []
        if missing:
            raise ValueError(f"No provenance record in docs/provenance/ names {missing[0]} "
                             "(docs/provenance/README.md); add the record in the same change.")
    if allow_exception and exception_paths(paths) and not logic:
        validate_registry(policy, registry)
        if design_paths(paths) or owner_exception_authorized(pr, paths, list(comments())):
            return paths
        try:
            return _check_gated_change(pr, paths, policy, registry, read_candidate, comments, proposal)
        except ValueError as error:
            raise ValueError(f"{error} This tooling-only change can pass with the owner's comment "
                             f"'Exception {pr['base']['sha']} {pr['head']['sha']}'.") from error
    if logic:
        try:
            return _check_gated_change(pr, paths, policy, registry, read_candidate, comments, proposal)
        except ValueError as error:
            if logic[0] in links:
                raise ValueError(f"{error} {logic[0]} is a symlink or submodule, whose content the check cannot "
                                 "read, so it needs a gate package in every lane, the owner exception lane "
                                 "included.") from error
            raise ValueError(f"{error} {logic[0]} carries gameplay logic or data (a Blueprint, data, AI "
                             "or input asset) or hides its content in a Git LFS pointer, which "
                             "needs a gate package even inside a design folder.") from error
    return _check_gated_change(pr, paths, policy, registry, read_candidate, comments, proposal)


def _check_gated_change(pr, paths, policy, registry, read_candidate, comments, proposal):
    if policy["project_state"] == "paused":
        authorized = owner_resume_authorized(pr, policy, proposal, comments())
        authorize(policy, registry, issue_number=None, paths=paths, owner_resume=authorized)
    else:
        authorize(policy, registry, issue_number=linked_issue(pr["body"]), paths=paths)
        # The policy, the registry and the decision record are the owner's: any change to them needs the owner's
        # PR and one comment for its exact revisions (owner, 2026-12-11). Package acceptance records in
        # governance/project.json are not among them and pass without a comment.
        if proposal != policy or set(paths) & RESUME_FILES:
            repo = pr["base"]["repo"]
            head_repo = pr["head"].get("repo") or {}
            if pr["user"]["login"] != repo["owner"]["login"] or head_repo.get("full_name") != repo["full_name"]:
                raise ValueError("An owner decision is required to change gate authority.")
            if proposal != policy:
                if not set(paths) <= DECISION_FILES or "governance/decision.json" not in paths:
                    raise ValueError("Gate decisions require a separate evidenced governance change.")
                validate_running_change(policy, proposal, read_candidate("governance/decision.json"),
                                        repo["owner"]["login"])
            # The gate that runs after the change, else the one an acceptance pauses before, else the decided gate.
            target = proposal["active_gate"] or proposal["resume_target"] or policy["active_gate"]
            command = f"Activate {target} {pr['base']['sha']} {pr['head']['sha']}"
            owner = repo["owner"]["login"]
            if not any(c["user"]["login"] == owner and c["body"].strip() == command for c in comments()):
                raise ValueError(f"A governance change needs the owner's comment '{command}' on this pull request.")
    if proposal != policy or "governance/issues.json" in paths:
        candidate = read_candidate("governance/issues.json") if "governance/issues.json" in paths else registry
        validate_registry(proposal, candidate)
    return paths


def check_pull_request(event):
    pr = event["pull_request"]
    base, head = pr["base"]["sha"], pr["head"]["sha"]
    policy = read_at(base, "governance/gates.json")
    registry = read_at(base, "governance/issues.json")
    paths = subprocess.check_output(["git", "diff", "--no-renames", "--name-only", "-z", f"{base}...{head}"]).decode().split("\0")[:-1]
    changed = subprocess.check_output(["git", "diff", "--no-renames", "--name-only", "--diff-filter=AMT", "-z",
                                       f"{base}...{head}"]).decode().split("\0")[:-1]
    raw = subprocess.check_output(["git", "diff", "--no-renames", "--raw", "-z", f"{base}...{head}"]).decode().split("\0")[:-1]
    # ":<old mode> <new mode> <old id> <new id> <status>" then the path; 120000 is a symlink, 160000 a submodule.
    links = {path for meta, path in zip(raw[::2], raw[1::2]) if {"120000", "160000"} & set(meta[1:].split()[:2])}

    def read_blob(path):
        # Base and head contents, whichever exist: a deleted or stripped Blueprint is still a gameplay change.
        found = []
        for revision in (base, head):
            try:
                found.append(subprocess.check_output(["git", "show", f"{revision}:{path}"], stderr=subprocess.DEVNULL))
            except subprocess.CalledProcessError:
                pass
        return b"\n".join(found)

    def provenance():
        records = subprocess.check_output(["git", "ls-tree", "-r", "--name-only", "-z", head, "--", "docs/provenance"])
        # The README is the procedure with a fictional example, not a record.
        names = [name for name in records.decode().split("\0")
                 if name.endswith(".md") and name != "docs/provenance/README.md"]
        return "\n".join(subprocess.check_output(["git", "show", f"{head}:{name}"]).decode("utf-8", "replace")
                         for name in names)
    return check_change(pr, paths, policy, registry, lambda path: read_at(head, path), lambda: owner_comments(pr),
                        allow_exception=True, changed=changed, provenance=provenance, read_blob=read_blob,
                        links=links)


if __name__ == "__main__":
    try:
        changed = check_pull_request(json.loads(Path(os.environ["GITHUB_EVENT_PATH"]).read_text()))
        print(f"Gate scope verified for {len(changed)} changed paths.")
    except (ValueError, KeyError, OSError, subprocess.SubprocessError) as error:
        print(f"Gate check failed: {error}", file=sys.stderr)
        sys.exit(1)
