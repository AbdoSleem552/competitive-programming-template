"""Cross-platform PDF builder for competitive-programming-template."""

import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path


EXCLUDED_DIRS = {".git", ".github", ".temp_build", "_minted", "dist", "cp_pygments_styles.egg-info"}
EXCLUDED_SUFFIXES = (".pdf", ".ps1", ".minted", ".aux", ".log", ".toc", ".out", ".fls", ".fdb_latexmk")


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
    """Copy project files into an isolated temporary build directory."""
    for root, dirs, files in os.walk(src):
        rel_root = Path(root).relative_to(src)
        dirs[:] = [
            d for d in dirs
            if d not in EXCLUDED_DIRS and not d.startswith("_minted")
        ]
        target_dir = dst / rel_root
        target_dir.mkdir(parents=True, exist_ok=True)
        for name in files:
            if name.endswith(EXCLUDED_SUFFIXES) or name.endswith(".data.minted"):
                continue
            shutil.copy2(Path(root) / name, target_dir / name)


def build_pdf(root_dir: Path, theme: str, edition: str, output_path: Path, dry_run: bool = False) -> None:
    """Generate LaTeX from catalog, preprocess C++ files, apply theme, and run 3 pdflatex passes."""
    scripts_dir = root_dir / "latex" / "scripts"
    if str(scripts_dir) not in sys.path:
        sys.path.insert(0, str(scripts_dir))
    from generate_tex import generate_tex  # noqa: PLC0415

    with tempfile.TemporaryDirectory(prefix="cp_template_build_") as tmp:
        tmp_dir = Path(tmp)
        copy_project(root_dir, tmp_dir)

        generate_tex(tmp_dir, edition, tmp_dir / "latex" / "template.tex")

        if theme:
            cpp_fmt = tmp_dir / "latex" / "cpp_format.tex"
            text = cpp_fmt.read_text(encoding="utf-8")
            updated = re.sub(
                r"\\input\{(?:latex/)?themes/[^}]+\}",
                lambda _: f"\\input{{latex/themes/{theme}}}",
                text,
            )
            cpp_fmt.write_text(updated, encoding="utf-8")

        for cpp_file in tmp_dir.rglob("*.cpp"):
            fix_empty_lines(cpp_file)

        if dry_run:
            return

        for pass_num in range(1, 4):
            print(f"Running pdflatex pass {pass_num}/3 (edition={edition}, theme={theme or 'default'})...")
            proc = subprocess.run(
                ["pdflatex", "-shell-escape", "-interaction=nonstopmode", "latex/template.tex"],
                cwd=tmp_dir,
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
    parser.add_argument("--theme", default="", help="Theme name inside latex/themes/ (e.g. modern_light)")
    parser.add_argument("--edition", default="full", help="Edition name in latex/editions.yaml (e.g. full, contest)")
    parser.add_argument("--out", type=Path, help="Destination PDF path (used with --theme)")
    parser.add_argument("--all-themes", action="store_true", help="Build all themes inside latex/themes/")
    parser.add_argument("--out-dir", type=Path, default=Path("dist"), help="Output directory for --all-themes")
    parser.add_argument("--dry-run", action="store_true", help="Only run copy, generation, and preprocessing")
    args = parser.parse_args()

    if args.all_themes:
        preferred = [
            "modern_light",
            "github_light",
            "solarized_light",
            "light_high_contrast",
            "vscode_dark_modern",
            "one_dark_pro",
            "monokai",
            "dark_high_contrast",
        ]
        existing = {p.stem for p in (args.root / "latex" / "themes").glob("*.tex")}
        themes = [t for t in preferred if t in existing] + sorted(existing - set(preferred))
        prefix = "template" if args.edition == "full" else f"template-{args.edition}"
        for idx, theme in enumerate(themes, start=1):
            theme_slug = theme.replace("_", "-")
            if theme == "modern_light":
                filename = f"{idx:02d}-{prefix}.pdf"
            else:
                filename = f"{idx:02d}-{prefix}-{theme_slug}.pdf"
            out_path = args.out_dir / filename
            build_pdf(args.root, theme, args.edition, out_path, dry_run=args.dry_run)
        return

    if not args.out:
        parser.error("--out is required unless --all-themes is specified")

    build_pdf(args.root, args.theme, args.edition, args.out, dry_run=args.dry_run)


if __name__ == "__main__":
    main()
