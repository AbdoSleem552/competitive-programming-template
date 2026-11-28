"""Generate a LaTeX template file from build/catalog.yaml and build/editions.yaml."""

import argparse
from pathlib import Path
import yaml


def load_yaml(path: Path):
    with path.open("r", encoding="utf-8") as f:
        return yaml.safe_load(f)


def check_catalog(root_dir: Path, catalog: list[dict]) -> list[str]:
    """Validate referenced files exist, no content .cpp is uncatalogued, and no description .tex is orphaned."""
    errors: list[str] = []
    referenced_cpp: set[str] = set()
    referenced_desc: set[str] = set()

    for sec in catalog:
        for item in sec.get("items", []):
            for key in ("description", "after"):
                p = item.get(key)
                if p:
                    referenced_desc.add(p)
                    if not (root_dir / p).is_file():
                        errors.append(f"Missing {key} file: {p}")

            if item.get("file"):
                f = item["file"]
                referenced_cpp.add(f)
                if not (root_dir / f).is_file():
                    errors.append(f"Missing cpp file: {f}")

            for ex in item.get("extras", []):
                if ex.get("description"):
                    referenced_desc.add(ex["description"])
                    if not (root_dir / ex["description"]).is_file():
                        errors.append(f"Missing extra description: {ex['description']}")
                if ex.get("file"):
                    referenced_cpp.add(ex["file"])
                    if not (root_dir / ex["file"]).is_file():
                        errors.append(f"Missing extra cpp file: {ex['file']}")

            ex_block = item.get("example")
            if ex_block:
                if ex_block.get("description"):
                    referenced_desc.add(ex_block["description"])
                    if not (root_dir / ex_block["description"]).is_file():
                        errors.append(f"Missing example description: {ex_block['description']}")
                if ex_block.get("file"):
                    referenced_cpp.add(ex_block["file"])
                    if not (root_dir / ex_block["file"]).is_file():
                        errors.append(f"Missing example cpp file: {ex_block['file']}")

    content_dir = root_dir / "content"
    if not content_dir.is_dir():
        errors.append("Missing content/ directory")
        return errors

    for cpp in sorted(content_dir.rglob("*.cpp")):
        rel = cpp.relative_to(root_dir).as_posix()
        if rel not in referenced_cpp:
            errors.append(f"Uncatalogued cpp file: {rel}")

    desc_dir = content_dir / "descriptions"
    if desc_dir.is_dir():
        for tex in sorted(desc_dir.glob("*.tex")):
            rel = tex.relative_to(root_dir).as_posix()
            if rel not in referenced_desc:
                errors.append(f"Unused description file: {rel}")

    return errors


def render_content(root_dir: Path, catalog: list[dict], edition_name: str, edition_cfg: dict) -> str:
    include_examples = edition_cfg.get("include_examples", True)
    include_descriptions = edition_cfg.get("include_descriptions", True)
    include_math_sections = edition_cfg.get("include_math_sections", True)

    chunks: list[str] = []
    for sec in catalog:
        sec_items = []
        for item in sec.get("items", []):
            editions = item.get("editions", ["full"])
            if edition_name not in editions:
                continue

            is_math_only = "file" not in item and not item.get("extras")
            if is_math_only and not include_math_sections:
                continue

            lines: list[str] = [f"\\subsection{{{item['title']}}}"]

            desc_path = item.get("description")
            if desc_path and (include_descriptions or is_math_only):
                lines.append((root_dir / desc_path).read_text(encoding="utf-8").rstrip())

            if item.get("file"):
                lines.append(f"\\lstinputlisting{{{item['file']}}}")

            if item.get("after") and (include_descriptions or is_math_only):
                lines.append((root_dir / item["after"]).read_text(encoding="utf-8").rstrip())

            for ex in item.get("extras", []):
                if ex.get("editions") and edition_name not in ex["editions"]:
                    continue
                if ex.get("title"):
                    lines.append(f"\\subsubsection{{{ex['title']}}}")
                if ex.get("description") and include_descriptions:
                    lines.append((root_dir / ex["description"]).read_text(encoding="utf-8").rstrip())
                if ex.get("file"):
                    lines.append(f"\\lstinputlisting{{{ex['file']}}}")

            ex_block = item.get("example")
            if ex_block and include_examples:
                ex_title = ex_block.get("title", "Usage example")
                lines.append(f"\\subsubsection{{{ex_title}}}")
                if ex_block.get("description") and include_descriptions:
                    lines.append((root_dir / ex_block["description"]).read_text(encoding="utf-8").rstrip())
                if ex_block.get("file"):
                    lines.append(f"\\lstinputlisting{{{ex_block['file']}}}")

            sec_items.append("\n".join(lines))

        if sec_items:
            chunks.append(f"\\section{{{sec['section']}}}\n\n" + "\n\n".join(sec_items))

    return "\n\n".join(chunks) + "\n"


def generate_tex(root_dir: Path, edition_name: str, out_path: Path) -> None:
    editions = load_yaml(root_dir / "build" / "editions.yaml")
    if edition_name not in editions:
        available = ", ".join(editions.keys())
        raise ValueError(f"Unknown edition '{edition_name}'. Available: {available}")

    cfg = editions[edition_name]
    catalog = load_yaml(root_dir / "build" / "catalog.yaml")
    base = (root_dir / "build" / "template_base.tex").read_text(encoding="utf-8")

    cover = ""
    if cfg.get("cover", True):
        cover = (
            "\\begin{titlepage}\n"
            "    \\begin{tikzpicture}[remember picture,overlay]\n"
            "        \\node[inner sep=0pt] at (current page.center) {\\includegraphics[width=\\paperwidth,height=\\paperheight]{build/assets/cover.jpg}};\n"
            "    \\end{tikzpicture}\n"
            "\\end{titlepage}"
        )

    frontmatter_parts = ["\\maketitle"]
    if cfg.get("toc", True):
        frontmatter_parts.append("\\tableofcontents")
    if cfg.get("clearpage_after_toc", True):
        frontmatter_parts.append("\\clearpage")
    frontmatter = "\n".join(frontmatter_parts)

    content = render_content(root_dir, catalog, edition_name, cfg)

    rendered = (
        base.replace("@@DOCUMENTCLASS@@", cfg["documentclass"])
        .replace("@@GEOMETRY@@", cfg["geometry"])
        .replace("@@CODE_FONTSIZE@@", cfg.get("code_fontsize", "\\small"))
        .replace("@@TITLE@@", cfg["title"])
        .replace("@@SUBTITLE@@", cfg["subtitle"])
        .replace("@@DATE@@", str(cfg["date"]))
        .replace("@@COVERPAGE@@", cover)
        .replace("@@FRONTMATTER@@", frontmatter)
        .replace("@@CONTENT@@", content)
    )

    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(rendered, encoding="utf-8")


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate LaTeX template from build/catalog.yaml.")
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[2])
    parser.add_argument("--edition", default="full", help="Edition name in build/editions.yaml")
    parser.add_argument("--out", type=Path, help="Output .tex path")
    parser.add_argument(
        "--check",
        action="store_true",
        help="Verify catalog references, uncatalogued .cpp files, and unused description .tex files",
    )
    args = parser.parse_args()

    catalog = load_yaml(args.root / "build" / "catalog.yaml")
    if args.check:
        errors = check_catalog(args.root, catalog)
        if errors:
            for err in errors:
                print(f"ERROR: {err}")
            raise SystemExit(1)
        print("Catalog check passed: all files exist, all .cpp files are catalogued, and no descriptions are unused.")
        if not args.out:
            return

    out_path = args.out or (args.root / "build" / "template.tex")
    generate_tex(args.root, args.edition, out_path)
    print(f"Generated {out_path} (edition={args.edition})")


if __name__ == "__main__":
    main()
