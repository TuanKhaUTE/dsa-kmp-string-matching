"""Build the Week 3 Word report from REPORT.md and saved benchmark analysis.

Run with the Codex bundled Python runtime (python-docx and Pillow).
The cover logo is read unchanged from the official Week 2 report.
"""
from io import BytesIO
import json
from pathlib import Path
import re

from docx import Document
from docx.enum.table import WD_TABLE_ALIGNMENT, WD_CELL_VERTICAL_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Inches, Pt, RGBColor
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[2]
REPORT = ROOT / "docs/reports/week-3/REPORT.md"
OUT = REPORT.with_name("DSA_Week3_ProgressReport_KMP.docx")
TEMPLATE = ROOT / "docs/reports/week-2/DSA_Week2_ProgressReport_KMP.docx"
ANALYSIS = ROOT / "docs/evidence/week-3/optimization-analysis/analysis.json"
GITHUB = "https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/0192de989c503a0364afbf575dacf9afa36f10c9/"
BLACK = RGBColor.from_string("000000")


def font(size):
    path = Path("C:/Windows/Fonts/times.ttf")
    return ImageFont.truetype(str(path), size) if path.exists() else ImageFont.load_default(size=size)


def chart():
    values = json.loads(ANALYSIS.read_text(encoding="utf-8"))["research_alphabets"]
    image = Image.new("RGB", (1200, 670), "white")
    draw = ImageDraw.Draw(image)
    label, small = font(25), font(21)
    left, right, top, bottom = 170, 1090, 45, 560
    def x(value):
        return int(left + (value - .95) / .18 * (right - left))
    for tick in (.95, 1.00, 1.05, 1.10):
        xx = x(tick)
        draw.line((xx, top, xx, bottom), fill="#777777" if tick == 1 else "#dddddd", width=2)
        draw.text((xx, bottom + 10), f"{tick:.2f}", font=small, fill="black", anchor="mt")
    for i, (alphabet, data) in enumerate(values.items()):
        yy = top + 25 + i * 50
        value = data["median_speedup"]
        draw.text((135, yy), alphabet, font=label, fill="black", anchor="rm")
        a, b = sorted((x(1), x(value)))
        draw.rectangle((a, yy - 13, max(a + 2, b), yy + 13), fill="#526f87" if value >= 1 else "#9b7359")
        draw.text((min(right + 5, max(x(value), x(1)) + 8), yy), f"{value:.3f}", font=small, fill="black", anchor="lm")
    draw.text((600, 635), "Median speedup Before / After", font=label, fill="black", anchor="mm")
    buffer = BytesIO()
    image.save(buffer, format="PNG")
    buffer.seek(0)
    return buffer


def set_font(style, size=None):
    style.font.name = "Times New Roman"
    style.font.color.rgb = BLACK
    if size:
        style.font.size = Pt(size)
    rpr = style.element.get_or_add_rPr()
    fonts = rpr.rFonts
    for attr in ("asciiTheme", "hAnsiTheme", "eastAsiaTheme", "cstheme", "csTheme"):
        fonts.attrib.pop(qn("w:" + attr), None)
    for attr in ("ascii", "hAnsi", "eastAsia", "cs"):
        fonts.set(qn("w:" + attr), "Times New Roman")


def clean(text):
    return text.replace("`", "").replace("**", "")


def resolve(target):
    if target.startswith("http"):
        return target
    path = (REPORT.parent / target).resolve()
    return GITHUB + path.relative_to(ROOT).as_posix()


def hyperlink(paragraph, title, url):
    part = paragraph.part
    rid = part.relate_to(url, "http://schemas.openxmlformats.org/officeDocument/2006/relationships/hyperlink", is_external=True)
    link = OxmlElement("w:hyperlink")
    link.set(qn("r:id"), rid)
    run = OxmlElement("w:r")
    props = OxmlElement("w:rPr")
    color = OxmlElement("w:color")
    color.set(qn("w:val"), "000000")
    props.append(color)
    underline = OxmlElement("w:u")
    underline.set(qn("w:val"), "single")
    props.append(underline)
    run.append(props)
    txt = OxmlElement("w:t")
    txt.text = title
    run.append(txt)
    link.append(run)
    paragraph._p.append(link)


def inline(paragraph, text):
    pos = 0
    for match in re.finditer(r"\[([^\]]+)\]\(([^)]+)\)", text):
        paragraph.add_run(clean(text[pos:match.start()]))
        hyperlink(paragraph, match.group(1), resolve(match.group(2)))
        pos = match.end()
    paragraph.add_run(clean(text[pos:]))


def table(doc, lines):
    rows = [[clean(v.strip()) for v in line.strip().strip("|").split("|")] for line in lines]
    rows = [row for row in rows if not all(re.fullmatch(r":?-+:?", v) for v in row)]
    grid = doc.add_table(rows=0, cols=len(rows[0]))
    grid.style = "Table Grid"
    grid.alignment = WD_TABLE_ALIGNMENT.CENTER
    grid.autofit = False
    widths = ([1.25, .65, .65, .75, .65, 1.8] if len(rows[0]) == 6
              else [1.6, 4.6] if len(rows[0]) == 2 else [1.0, 2.4, 2.8])
    total = sum(widths)
    for column, width in zip(grid.columns, widths):
        column.width = Inches(6.2 * width / total)
    for index, values in enumerate(rows):
        cells = grid.add_row().cells
        for cell, value, width in zip(cells, values, widths):
            cell.width = Inches(6.2 * width / total)
            cell.vertical_alignment = WD_CELL_VERTICAL_ALIGNMENT.CENTER
            p = cell.paragraphs[0]
            p.paragraph_format.space_after = Pt(3)
            p.paragraph_format.space_before = Pt(3)
            p.add_run(value).bold = index == 0
            for run in p.runs:
                run.font.size = Pt(10)
            if index == 0:
                shade = OxmlElement("w:shd")
                shade.set(qn("w:fill"), "E5EBEF")
                cell._tc.get_or_add_tcPr().append(shade)
        trpr = grid.rows[-1]._tr.get_or_add_trPr()
        trpr.append(OxmlElement("w:cantSplit"))
        if index == 0:
            trpr.append(OxmlElement("w:tblHeader"))
    doc.add_paragraph().paragraph_format.space_after = Pt(2)


def main():
    doc = Document()
    section = doc.sections[0]
    section.page_width, section.page_height = Cm(21), Cm(29.7)
    section.top_margin, section.bottom_margin = Cm(2.2), Cm(2.2)
    section.left_margin, section.right_margin = Cm(2.5), Cm(2.5)
    for style in doc.styles:
        if style.type == 1:
            set_font(style)
            properties = style.element.get_or_add_pPr()
            border = properties.find(qn("w:pBdr"))
            if border is not None:
                properties.remove(border)
    normal = doc.styles["Normal"]
    set_font(normal, 12)
    normal.paragraph_format.space_after = Pt(7)
    normal.paragraph_format.line_spacing = 1.15
    for name, size in (("Title", 22), ("Heading 1", 16), ("Heading 2", 13), ("Caption", 11)):
        set_font(doc.styles[name], size)
    doc.styles["Heading 1"].paragraph_format.space_before = Pt(12)
    doc.styles["Heading 1"].paragraph_format.space_after = Pt(6)
    logo_doc = Document(TEMPLATE)
    logo = logo_doc.part.related_parts["rId9"].blob
    def center(text, style=None):
        p = doc.add_paragraph(style=style)
        p.alignment = WD_ALIGN_PARAGRAPH.CENTER
        p.add_run(text)
        return p
    center("HO CHI MINH CITY UNIVERSITY OF TECHNOLOGY AND EDUCATION")
    center("HCM-UTE")
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    p.add_run().add_picture(BytesIO(logo), width=Inches(1.35))
    p = center("WEEK 3 PROGRESS REPORT", "Title")
    p.paragraph_format.space_before = Pt(24)
    center("COURSE NAME: DATA STRUCTURES & ALGORITHMS")
    center("KNUTH–MORRIS–PRATT STRING MATCHING")
    p = center("GVHD: Huỳnh Xuân Phụng")
    p.paragraph_format.space_before = Pt(24)
    center("Sinh viên: Trần Tuấn Kha – 23110028")
    center("21/12/2026")
    doc.add_page_break()
    lines = REPORT.read_text(encoding="utf-8").splitlines()
    i = 1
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
            table(doc, group)
            continue
        if line.startswith("## "):
            if line.startswith("## 7."):
                doc.add_page_break()
            doc.add_heading(clean(line[3:]), level=1)
            if line.startswith("## 4."):
                doc.add_picture(chart(), width=Inches(6.1))
                p = doc.add_paragraph("Hình 1. Median speedup theo alphabet của 600 ca nghiên cứu.", style="Caption")
                p.alignment = WD_ALIGN_PARAGRAPH.CENTER
        elif line.startswith("### "):
            doc.add_heading(clean(line[4:]), level=2)
        else:
            p = doc.add_paragraph(style="List Bullet" if line.startswith("- ") else None)
            inline(p, line[2:] if line.startswith("- ") else line)
        i += 1
    doc.core_properties.title = "Week 3 Progress Report"
    doc.core_properties.author = "Trần Tuấn Kha"
    doc.save(OUT)
    print(OUT)


if __name__ == "__main__":
    main()
