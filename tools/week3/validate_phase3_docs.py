"""Check local Markdown links, Phase 3 evidence references and source provenance."""

import json
import re
import subprocess
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, text=True).strip()


def main():
    files = [p for p in ROOT.rglob("*.md")
             if not any(part in p.relative_to(ROOT).parts for part in (".git", "tmp", "build", "baseline"))]
    checked = 0
    for path in files:
        content = path.read_text(encoding="utf-8-sig")
        for target in re.findall(r"\[[^\]]*\]\(([^\s)]+)(?:\s+[^)]*)?\)", content):
            if target.startswith(("https://", "http://", "mailto:", "#")):
                continue
            target = target.split("#", 1)[0]
            if target:
                checked += 1
                if not (path.parent / target).exists():
                    raise ValueError(f"Missing link: {path.relative_to(ROOT)} -> {target}")
    report = (ROOT / "docs/reports/week-3/PHASE3.md").read_text(encoding="utf-8")
    commits = set(re.findall(r"github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/([0-9a-f]{40})", report))
    for commit in commits:
        git("cat-file", "-t", commit)
    metadata = json.loads((ROOT / "docs/evidence/week-3/optimization-full/metadata.json").read_text(encoding="utf-8"))
    blob = git("rev-parse", metadata["source_commit"] + ":src/student_kmp.cpp")
    if blob != metadata["student_source_git_blob"]:
        raise ValueError("Benchmark source blob mismatch")
    ET.parse(ROOT / "docs/evidence/week-3/optimization-analysis/speedup.svg")
    print(f"PASS Markdown files={len(files)} local_links={checked} commit_links={len(commits)} SVG=valid source_blob={blob}")


if __name__ == "__main__":
    main()
