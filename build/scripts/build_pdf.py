"""Cross-platform PDF builder for competitive-programming-template."""

import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path
import yaml


PREFERRED_THEMES = [
    "modern_light",
    "github_light",
    "solarized_light",
    "light_high_contrast",
    "vscode_dark_modern",
    "one_dark_pro",
    "monokai",
    "dark_high_contrast",
]
EXCLUDED_DIRS = {"__pycache__", ".egg-info", "build"}
EXCLUDED_SUFFIXES = (".pdf", ".ps1", ".pyc", ".minted", ".aux", ".log", ".toc", ".out", ".fls", ".fdb_latexmk")


def load_editions(root_dir: Path) -> dict:
    with (root_dir / "build" / "editions.yaml").open("r", encoding="utf-8") as f:
        return yaml.safe_load(f)


def list_themes(root_dir: Path) -> list[str]:
    existing = {p.stem for p in (root_dir / "build" / "themes").glob("*.tex")}
    return [t for t in PREFERRED_THEMES if t in existing] + sorted(existing - set(PREFERRED_THEMES))


def print_themes(root_dir: Path) -> None:
    themes_dir = root_dir / "build" / "themes"
    print("\nAvailable themes:")
    for theme in list_themes(root_dir):
        first_line = (themes_dir / f"{theme}.tex").read_text(encoding="utf-8", errors="replace").splitlines()[0]
        desc = re.sub(r"^%\s*\S+\s*[—-]?\s*", "", first_line).strip()
        print(f"  - {theme:<22} {desc}")
    print()


def fix_empty_lines(file_path: Path) -> None:
    """Replace 4-space leading indentation with @\\indentguide@ markers."""
    raw = file_path.read_text(encoding="utf-8", errors="replace")
    newline = "\r\n" if "\r\n" in raw else "\n"
    trailing_nl = raw.endswith("\n")
    lines = raw.splitlines()

    def indent_level(line: str) -> int:
        return len(line) - len(line.lstrip(" "))

    def is_blank(line: str) -> bool:
        stripped = line.lstrip(" ").strip()
        return stripped == "" or stripped == "@{}@"

    result: list[str] = []
    for i, line in enumerate(lines):
        trimmed = line.lstrip(" ")
        leading = len(line) - len(trimmed)

        if is_blank(line):
            prev_indent = 0
            for p in range(i - 1, -1, -1):
                if not is_blank(lines[p]):
                    prev_indent = indent_level(lines[p])
                    break
            next_indent = 0
            for n in range(i + 1, len(lines)):
                if not is_blank(lines[n]):
                    next_indent = indent_level(lines[n])
                    break
            target = min(prev_indent, next_indent)
            num_guides = target // 4
            result.append("@\\indentguide@" * num_guides)
        else:
            num_guides = leading // 4
            rem = leading % 4
            if num_guides > 0:
                result.append(("@\\indentguide@" * num_guides) + (" " * rem) + trimmed)
            else:
                result.append(line)

    output = newline.join(result) + (newline if trailing_nl and result else "")
    if output != raw:
        file_path.write_text(output, encoding="utf-8")


def copy_project(src: Path, dst: Path) -> None:
    """Copy content/ and build/ into an isolated temporary build directory."""
    for folder in ("content", "build"):
        src_folder = src / folder
        for root, dirs, files in os.walk(src_folder):
            rel_root = Path(root).relative_to(src)
            dirs[:] = [
                d for d in dirs
                if d not in EXCLUDED_DIRS and not d.endswith(".egg-info") and not d.startswith("_minted")
            ]
            target_dir = dst / rel_root
            target_dir.mkdir(parents=True, exist_ok=True)
            for name in files:
                if name == "template.tex" and rel_root == Path("build"):
                    continue
                if name.endswith(EXCLUDED_SUFFIXES) or name.endswith(".data.minted"):
                    continue
                shutil.copy2(Path(root) / name, target_dir / name)


def build_pdf(root_dir: Path, theme: str, edition: str, output_path: Path, dry_run: bool = False) -> None:
    """Generate LaTeX from catalog, preprocess C++ files, apply theme, and run 3 pdflatex passes."""
    if theme:
        available = set(list_themes(root_dir))
        if theme not in available:
            raise ValueError(f"Unknown theme '{theme}'. Available: {', '.join(sorted(available))}")

    scripts_dir = root_dir / "build" / "scripts"
    if str(scripts_dir) not in sys.path:
        sys.path.insert(0, str(scripts_dir))
    from generate_tex import generate_tex  # noqa: PLC0415

    with tempfile.TemporaryDirectory(prefix="cp_template_build_") as tmp:
        tmp_dir = Path(tmp)
        copy_project(root_dir, tmp_dir)

        generate_tex(tmp_dir, edition, tmp_dir / "build" / "template.tex")

        if theme:
            cpp_fmt = tmp_dir / "build" / "cpp_format.tex"
            text = cpp_fmt.read_text(encoding="utf-8")
            updated = re.sub(
                r"\\input\{(?:build/)?themes/[^}]+\}",
                lambda _: f"\\input{{build/themes/{theme}}}",
                text,
            )
            cpp_fmt.write_text(updated, encoding="utf-8")

        for cpp_file in (tmp_dir / "content").rglob("*.cpp"):
            fix_empty_lines(cpp_file)

        if dry_run:
            return

        env = os.environ.copy()
        if os.name == "nt":
            env.setdefault("TEXSYSTEM", "miktex")
            env["TEXMF_OUTPUT_DIRECTORY"] = str(tmp_dir)

        for pass_num in range(1, 4):
            print(f"Running pdflatex pass {pass_num}/3 (edition={edition}, theme={theme or 'default'})...")
            proc = subprocess.run(
                ["pdflatex", "-shell-escape", "-interaction=nonstopmode", "build/template.tex"],
                cwd=tmp_dir,
                env=env,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                text=True,
                errors="replace",
            )
            pdf_file = tmp_dir / "template.pdf"
            if pass_num == 3 and not pdf_file.exists():
                log_file = tmp_dir / "template.log"
                tail = log_file.read_text(encoding="utf-8", errors="replace")[-4000:] if log_file.exists() else proc.stdout[-4000:]
                raise RuntimeError(f"PDF generation failed.\n{tail}")

        output_path.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(tmp_dir / "template.pdf", output_path)
        print(f"Generated {output_path}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Build competitive programming template PDF.")
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[2])
    parser.add_argument("--theme", default="", help="Theme name inside build/themes/ (e.g. modern_light)")
    parser.add_argument("--edition", default="full", help="Edition name in build/editions.yaml (e.g. full, contest)")
    parser.add_argument("--out", type=Path, help="Destination PDF path (defaults to edition output_name in repo root)")
    parser.add_argument("--all-themes", action="store_true", help="Build all themes inside build/themes/")
    parser.add_argument("--out-dir", type=Path, default=Path("dist"), help="Output directory for --all-themes")
    parser.add_argument("--list-themes", action="store_true", help="List available themes and exit")
    parser.add_argument("--dry-run", action="store_true", help="Only run copy, generation, and preprocessing")
    args = parser.parse_args()

    if args.list_themes:
        print_themes(args.root)
        return

    editions = load_editions(args.root)
    if args.edition not in editions:
        parser.error(f"Unknown edition '{args.edition}'. Available: {', '.join(editions.keys())}")

    if args.all_themes:
        themes = list_themes(args.root)
        prefix = "template" if args.edition == "full" else f"template-{args.edition}"
        for idx, theme in enumerate(themes, start=1):
            theme_slug = theme.replace("_", "-")
            filename = f"{idx:02d}-{prefix}.pdf" if theme == "modern_light" else f"{idx:02d}-{prefix}-{theme_slug}.pdf"
            build_pdf(args.root, theme, args.edition, args.out_dir / filename, dry_run=args.dry_run)
        return

    out_path = args.out or (args.root / editions[args.edition].get("output_name", "template.pdf"))
    build_pdf(args.root, args.theme, args.edition, out_path, dry_run=args.dry_run)


if __name__ == "__main__":
    main()
