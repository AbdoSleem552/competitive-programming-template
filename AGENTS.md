# AI Agent Guide (`AGENTS.md`)

Instructions for AI coding assistants working in **`competitive-programming-template`**.

> **Core Rule — Keep the Entire Repository Synchronized:**  
> Never make an isolated edit and stop. Whenever you add, edit, move, rename, or delete any algorithm, description, theme, edition, folder, or script, you **must** update every related file across `content/`, `build/`, `.github/`, and root documentation (`README.md`, `CONTRIBUTING.md`, `AGENTS.md`) so the entire repository stays accurate and internally consistent.

---

## 1. Repository Layout (Content + Build Architecture)

```text
.
├── .github/workflows/release.yml      # Matrix CI build + separate Full & Contest releases
├── content/                           # All notebook content (algorithms + LaTeX math/notes)
│   ├── <17 topic folders>/*.cpp       # C++ implementations & *_usage_example.cpp
│   └── descriptions/*.tex             # Modular algorithm notes & pure-math sections
├── build/                             # PDF generation engine, config, themes & scripts
│   ├── catalog.yaml                   # Single source of truth for sections, order & editions
│   ├── editions.yaml                  # Edition settings (full, contest)
│   ├── template_base.tex              # LaTeX preamble & layout shell
│   ├── cpp_format.tex                 # tcolorbox + minted v3 config & \fn{} / \cpx{} macros
│   ├── assets/cover.jpg               # Cover artwork (used when cover: true)
│   ├── themes/*.tex                   # 8 LaTeX color themes
│   ├── pygments_styles/               # Custom cp-cpp Pygments lexer & 8 styles
│   ├── pyproject.toml                 # Editable Python package config (cp-pygments-styles)
│   └── scripts/
│       ├── generate_tex.py            # Catalog validator (--check) & .tex renderer
│       ├── build_pdf.py               # Unified cross-platform PDF builder
│       ├── build_pdf.ps1              # Thin Windows wrapper forwarding to build_pdf.py
│       └── rename_files.py            # Lowercase normalizer for content/ & build/catalog.yaml
├── AGENTS.md                          # This file (AI instructions & repo sync rules)
├── CONTRIBUTING.md                    # Human contributor guide
├── README.md                          # Project overview, download UI, stats & build commands
├── LICENSE
└── .gitignore
```

**Do NOT hand-edit or commit generated artifacts:**
- `build/template.tex` (dynamically generated from `build/template_base.tex` + `build/catalog.yaml` + `build/editions.yaml` and gitignored)
- `*.pdf`, `dist/`, `.temp_build/`, `_minted*/`, `*.aux`, `*.log`, `*.toc`, `*.egg-info/`, `__pycache__/`

---

## 2. Full-Repository Ripple-Update Matrix

Check **every** row matching your task and update all listed targets before finishing:

| Change Made | Required Synchronized Updates |
| :--- | :--- |
| **Add new algorithm** | 1. Add `content/<topic>/<snake_case>.cpp` (and optional `<snake_case>_usage_example.cpp`).<br>2. *(Optional)* Add `content/descriptions/<topic>__<slug>.tex`.<br>3. Register entry in `build/catalog.yaml` under the right `- section:` with explicit `editions:` (`[contest, full]` or `[full]`).<br>4. Update `README.md`: total C++ file count, topic file count in the `Contents` table, and `Highlights` if notable (plus `catalog.yaml` / `descriptions` counts if mentioned). |
| **Edit existing algorithm** | 1. Edit `content/<topic>/<file>.cpp`.<br>2. Inspect `build/catalog.yaml` for linked `description:`, `after:`, `example:`, and `extras:` entries.<br>3. If function names, signatures, 0/1-based indexing, invariants, or complexity changed, update the linked `content/descriptions/*.tex` and `*_usage_example.cpp`.<br>4. Update the `title:` in `build/catalog.yaml` (and `README.md` highlights if affected) when scope changes. |
| **Rename, move, or delete algorithm** | 1. Rename/move/remove `content/<topic>/<file>.cpp` and any companion `*_usage_example.cpp`.<br>2. Update or remove the item in `build/catalog.yaml`.<br>3. Rename or delete orphaned `.tex` files in `content/descriptions/` (`--check` fails on unused `.tex` files!).<br>4. Update folder/total counts and highlights in `README.md`. |
| **Add / rename topic folder** | 1. Update folder under `content/`.<br>2. Update all paths in `build/catalog.yaml`.<br>3. Update `Contents` table, topic count, and highlight links in `README.md`.<br>4. Update `AGENTS.md` / `CONTRIBUTING.md` if examples or counts reference it. |
| **Add / modify color theme** | 1. Add/update `build/themes/<theme>.tex` and matching style in `build/pygments_styles/`.<br>2. Register entry point in `build/pyproject.toml`.<br>3. Update `PREFERRED_THEMES` in `build/scripts/build_pdf.py`, `preferred` list in `.github/workflows/release.yml`, and theme comment list in `build/cpp_format.tex`.<br>4. Update theme tables, counts, and download links (Full & Contest) in `README.md`. |
| **Modify editions (`build/editions.yaml`)** | 1. Update `build/editions.yaml` and template placeholder handling in `build/scripts/generate_tex.py` if adding flags.<br>2. Update `.github/workflows/release.yml` release matrix & release jobs if adding/renaming editions.<br>3. Update edition descriptions, counts, and download buttons in `README.md`, plus docs in `CONTRIBUTING.md` & `AGENTS.md`. |
| **Modify paths, scripts, or CI** | 1. Keep `build/scripts/generate_tex.py`, `build/scripts/build_pdf.py`, `build/scripts/build_pdf.ps1`, `build/scripts/rename_files.py`, `build/template_base.tex`, `build/cpp_format.tex`, `build/pyproject.toml`, `.gitignore`, and `.github/workflows/release.yml` consistent.<br>2. Update tree diagrams, paths, and CLI commands in `README.md`, `CONTRIBUTING.md`, and `AGENTS.md`. |

---

## 3. Coding, LaTeX & YAML Invariants

1. **Never mutate tracked `.cpp` files for LaTeX output:** `build/scripts/build_pdf.py` always copies `content/` and `build/` into a temporary directory before replacing indentation with `@\indentguide@` and compiling.
2. **C++ formatting rules (`content/**/*.cpp`):**
   - Use **4 spaces** per indent level (never tabs), because `fix_empty_lines` converts multiples of 4 leading spaces into `@\indentguide@`.
   - Do **not** put `@...@` pairs inside C++ code or comments (`minted` uses `escapeinside=@@` in `build/cpp_format.tex`).
   - Keep line lengths compact (`<= 85` chars where practical) so code wraps cleanly in 2-column `contest` PDFs.
   - Use lowercase `snake_case.cpp` filenames; usage examples use `<name>_usage_example.cpp`.
3. **LaTeX description rules (`content/descriptions/*.tex`):**
   - Available custom macros from `build/cpp_format.tex`:
     - `\fn{name}` — inline monospace badge (escape underscores as `\_`).
     - `\cpx{O(N \log N)}` — inline highlighted complexity badge.
   - Note that items without `file:` and without `extras:` are treated as `is_math_only` by `generate_tex.py`: their descriptions still render in `contest` edition when `include_math_sections: true`, whereas descriptions attached to `.cpp` items only render when `include_descriptions: true` (`full` edition).
4. **YAML rules (`build/catalog.yaml`):**
   - Paths must be POSIX-style relative to repo root (`content/<topic>/...`, `content/descriptions/...`).
   - Escape literal `&` inside LaTeX titles as `\&`.
   - Supported item keys in `generate_tex.py`: `title`, `description`, `file`, `after`, `extras` (`title`, `description`, `file`, `editions`), `example` (`title`, `description`, `file`), and `editions` (`contest`, `full`).

---

## 4. Mandatory Verification Before Finishing

Run all applicable checks after your final edit and verify every command passes cleanly:

```bash
# 1. Validate catalog paths, uncatalogued .cpp files, and unused descriptions (ALWAYS run)
python build/scripts/generate_tex.py --check

# 2. Verify .tex generation & indent preprocessing for both editions (no TeX needed)
python build/scripts/build_pdf.py --edition full --dry-run --out dist/test.pdf
python build/scripts/build_pdf.py --edition contest --dry-run --out dist/test-contest.pdf

# 3. Compile-check Python scripts if edited
python -m py_compile build/scripts/generate_tex.py build/scripts/build_pdf.py build/scripts/rename_files.py
```

Also verify:
- If you added/edited C++ algorithms, syntax-check or test-compile them (`g++ -std=c++20` with standard CP headers) when a compiler is available.
- If you changed file counts, themes, editions, or structure, inspect `README.md`, `CONTRIBUTING.md`, and `AGENTS.md` to confirm every count, table, CLI command, and relative Markdown link matches the actual files on disk.
- Check `git status` before finishing to ensure no build artifacts (`*.pdf`, `dist/`, `.temp_build/`, `build/template.tex`, `_minted*/`, `*.aux`, `*.log`) are left staged or accidentally added.
