"""Validate the Week 4 report, portal, pinned links and Word structure."""
from pathlib import Path
from zipfile import ZipFile
import re
import subprocess
import xml.etree.ElementTree as ET
from docx import Document

ROOT = Path(__file__).resolve().parents[2]
REPORT = ROOT / "docs/reports/week-4/REPORT.md"
PORTAL = ROOT / "WEEK4_PORTAL_SUBMISSION.txt"
WORD = REPORT.with_name("DSA_Final_Report_Week4_KMP.docx")
REPO = "https://github.com/TuanKhaUTE/dsa-kmp-string-matching"


def main():
    report = REPORT.read_text(encoding="utf-8")
    assert report == PORTAL.read_text(encoding="utf-8"), "Portal differs from report"
    targets = re.findall(r"\[[^\]]+\]\(([^)]+)\)", report)
    objects = set()
    for target in targets:
        if target.startswith(REPO + "/blob/") or target.startswith(REPO + "/tree/"):
            tail = target[len(REPO):].split("/", 2)[2]
            rev, path = tail.split("/", 1)
            if rev == "main":
                assert (ROOT / path).exists(), target
            else:
                objects.add(rev + ":" + path)
        elif target.startswith(REPO + "/commit/"):
            objects.add(target.rsplit("/", 1)[1] + "^{commit}")
        elif not target.startswith(("https://", "http://")):
            assert (REPORT.parent / target).exists(), target
    result = subprocess.run(["git", "cat-file", "--batch-check=%(objectname)"],
                            input="\n".join(sorted(objects)) + "\n", text=True,
                            capture_output=True, cwd=ROOT, check=True)
    assert len(result.stdout.splitlines()) == len(objects), "Git object count"
    assert " missing" not in result.stdout, result.stdout
    with ZipFile(WORD) as archive:
        assert archive.testzip() is None
        for name in archive.namelist():
            if name.endswith((".xml", ".rels")):
                ET.fromstring(archive.read(name))
        assert not any(n.startswith(("word/header", "word/footer")) for n in archive.namelist())
        ns = {"w": "http://schemas.openxmlformats.org/wordprocessingml/2006/main"}
        xml = ET.fromstring(archive.read("word/document.xml"))
        colors = [e.get("{" + ns["w"] + "}val") for e in xml.findall(".//w:color", ns)]
        assert all(c in ("000000", "auto") for c in colors), colors
    doc = Document(WORD)
    assert len(doc.tables) >= 5 and len(doc.inline_shapes) == 2
    print("PASS report/portal identical, links=" + str(len(targets)) +
          ", pinned Git objects=" + str(len(objects)))
    print("PASS DOCX ZIP/XML, black text, no header/footer, tables=" + str(len(doc.tables)) +
          ", images=" + str(len(doc.inline_shapes)))


if __name__ == "__main__":
    main()