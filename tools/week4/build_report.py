"""Create the Week 4 Word report from the same Markdown used for the portal."""
from pathlib import Path
import importlib.util
import re

from docx import Document
from docx.enum.table import WD_TABLE_ALIGNMENT, WD_CELL_VERTICAL_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Inches, Pt

ROOT = Path(__file__).resolve().parents[2]
REPORT = ROOT / "docs/reports/week-4/REPORT.md"
OUTPUT = REPORT.with_name("DSA_Final_Report_Week4_KMP.docx")
spec = importlib.util.spec_from_file_location("week3_builder", ROOT / "tools/week3/build_submission.py")
helpers = importlib.util.module_from_spec(spec)
spec.loader.exec_module(helpers)


def inline(paragraph, text):
    pattern = r"(\*\*[^*]+\*\*|\[[^\]]+\]\([^)]+\))"
    for part in re.split(pattern, text):
        if part.startswith("**") and part.endswith("**"):
            paragraph.add_run(part[2:-2]).bold = True
        elif re.fullmatch(r"\[[^\]]+\]\([^)]+\)", part):
            match = re.fullmatch(r"\[([^\]]+)\]\(([^)]+)\)", part)
            helpers.hyperlink(paragraph, match.group(1), match.group(2))
        else:
            paragraph.add_run(part.replace("  ", " "))


def add_table(doc, lines):
    rows = [[v.strip() for v in line.strip().strip("|").split("|")] for line in lines]
    rows = [r for r in rows if not all(re.fullmatch(r":?-+:?", v) for v in r)]
    count = len(rows[0])
    ratios = {2: [0.25, 0.75], 3: [0.23, 0.49, 0.28],
              5: [0.27, 0.13, 0.20, 0.17, 0.23]}.get(count, [1/count] * count)
    table = doc.add_table(rows=0, cols=count)
    table.style = "Table Grid"
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.autofit = False
    for col, ratio in zip(table.columns, ratios):
        col.width = Inches(6.2 * ratio)
    for index, values in enumerate(rows):
        row = table.add_row()
        row._tr.get_or_add_trPr().append(OxmlElement("w:cantSplit"))
        if index == 0:
            row._tr.get_or_add_trPr().append(OxmlElement("w:tblHeader"))
        for cell, value, ratio in zip(row.cells, values, ratios):
            cell.width = Inches(6.2 * ratio)
            cell.vertical_alignment = WD_CELL_VERTICAL_ALIGNMENT.CENTER
            p = cell.paragraphs[0]
            p.paragraph_format.space_after = Pt(3)
            p.paragraph_format.space_before = Pt(3)
            inline(p, value)
            for run in p.runs:
                run.font.size = Pt(10)
                if index == 0:
                    run.bold = True
            if index == 0:
                shade = OxmlElement("w:shd")
                shade.set(qn("w:fill"), "E5EBEF")
                cell._tc.get_or_add_tcPr().append(shade)
    doc.add_paragraph().paragraph_format.space_after = Pt(2)


def main():
    doc = Document()
    section = doc.sections[0]
    section.page_width, section.page_height = Cm(21), Cm(29.7)
    section.top_margin = section.bottom_margin = Cm(2.2)
    section.left_margin = section.right_margin = Cm(2.5)
    for style in doc.styles:
        if style.type == 1:
            helpers.set_font(style)
            border = style.element.get_or_add_pPr().find(qn("w:pBdr"))
            if border is not None:
                border.getparent().remove(border)
    helpers.set_font(doc.styles["Normal"], 11)
    doc.styles["Normal"].paragraph_format.space_after = Pt(6)
    doc.styles["Normal"].paragraph_format.line_spacing = 1.12
    for name, size in (("Title", 22), ("Heading 1", 16), ("Heading 2", 13)):
        helpers.set_font(doc.styles[name], size)
    def center(text, style=None):
        p = doc.add_paragraph(text, style=style)
        p.alignment = WD_ALIGN_PARAGRAPH.CENTER
        return p
    center("HO CHI MINH CITY UNIVERSITY OF TECHNOLOGY AND EDUCATION")
    center("HCM-UTE")
    template = Document(ROOT / "docs/reports/week-2/DSA_Week2_ProgressReport_KMP.docx")
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    from io import BytesIO
    p.add_run().add_picture(BytesIO(template.part.related_parts["rId9"].blob), width=Inches(1.35))
    p = center("FINAL PROJECT REPORT WEEK 4", "Title")
    p.paragraph_format.space_before = Pt(24)
    center("COURSE NAME: DATA STRUCTURES & ALGORITHMS")
    center("KNUTH–MORRIS–PRATT STRING MATCHING")
    p = center("GVHD: Huỳnh Xuân Phụng")
    p.paragraph_format.space_before = Pt(24)
    center("Sinh viên: Trần Tuấn Kha – 23110028")
    center("27/12/2026")
    doc.add_page_break()
    lines = REPORT.read_text(encoding="utf-8").splitlines()
    i = next(i for i, line in enumerate(lines) if line.startswith("## 1."))
    while i < len(lines):
        line = lines[i].strip()
        if not line:
            i += 1
            continue
        if line.startswith("|"):
            group = []
            while i < len(lines) and lines[i].strip().startswith("|"):
                group.append(lines[i].strip())
                i += 1
            add_table(doc, group)
            continue
        if line.startswith("## 5."):
            doc.add_picture(helpers.chart(), width=Inches(6.0))
            p = doc.add_paragraph("Hình 1. Median speedup theo alphabet của 600 ca nghiên cứu.", style="Caption")
            p.alignment = WD_ALIGN_PARAGRAPH.CENTER
        if line.startswith("### "):
            doc.add_heading(line[4:], level=2)
        elif line.startswith("## "):
            doc.add_heading(line[3:], level=1)
        else:
            numbered = re.match(r"^\d+\.\s+", line)
            p = doc.add_paragraph()
            inline(p, line)
        i += 1
    doc.core_properties.title = "Final Project Report Week 4"
    doc.core_properties.author = "Trần Tuấn Kha"
    doc.save(OUTPUT)
    print(OUTPUT)


if __name__ == "__main__":
    main()