# Contributing Guide

Thank you for helping improve this competitive programming template!

All sections, ordering, LaTeX notes, and edition memberships are driven from a single source of truth: [`build/catalog.yaml`](build/catalog.yaml). Notice that `build/template.tex` is generated dynamically at build time and ignored by Git — **never create or edit `build/template.tex` manually**.

> **Using an AI coding assistant?** Point it to [`AGENTS.md`](AGENTS.md) first. It defines the repository's full-sync workflow so any AI edit updates code, descriptions, [`build/catalog.yaml`](build/catalog.yaml), [`README.md`](README.md) counts/links, and CI checks together.

---

## Table of Contents

1. [Repository Architecture](#repository-architecture)
2. [How to Add a New Algorithm](#how-to-add-a-new-algorithm)
3. [How to Edit an Existing Algorithm](#how-to-edit-an-existing-algorithm)
4. [`catalog.yaml` Schema Reference](#catalogyaml-schema-reference)
5. [Choosing Editions (`full` vs `contest`)](#choosing-editions-full-vs-contest)
6. [Validating & Testing Locally](#validating--testing-locally)
7. [AI-Assisted Contributions (`AGENTS.md`)](#ai-assisted-contributions-agentsmd)
8. [Pull Request Checklist](#pull-request-checklist)

---

## Repository Architecture

| Path | Purpose |
| :--- | :--- |
| [`content/<topic>/*.cpp`](content) | Self-contained C++ implementations and usage examples across 17 topic folders |
| [`content/descriptions/`](content/descriptions) | Optional modular `.tex` snippets for complexity notes, function summaries, and math sections |
| [`build/catalog.yaml`](build/catalog.yaml) | Defines every PDF section, entry order, linked descriptions/examples, and edition tags |
| [`build/editions.yaml`](build/editions.yaml) | Layout settings for `full` (1-col) and `contest` (2-col compact) PDFs |
| [`build/scripts/generate_tex.py`](build/scripts/generate_tex.py) | Validates the catalog (`--check`) and renders `.tex` for a chosen edition |
| [`build/scripts/build_pdf.py`](build/scripts/build_pdf.py) | Unified cross-platform PDF builder (copies to temp, preprocesses indent guides, runs `pdflatex`) |
| [`build/cpp_format.tex`](build/cpp_format.tex) | Defines `minted` v3 styling and documentation helper macros (`\fn{}`, `\cpx{}`) |
| [`AGENTS.md`](AGENTS.md) | Rules and sync matrix for AI assistants working in this repo |

---

## How to Add a New Algorithm

Follow these 4 steps whenever adding a new implementation:

### Step 1: Create the `.cpp` file

Place your file inside the matching topic folder under [`content/`](content) (for example, [`content/data_structures/`](content/data_structures), [`content/graph_algorithms/`](content/graph_algorithms), or [`content/string_algorithms/`](content/string_algorithms)).

- **Naming:** Use lowercase `snake_case.cpp` (e.g., `partially_persistent_dsu.cpp`).
- **Usage examples (optional):** Name companion example files `<algo_name>_usage_example.cpp` (e.g., `suffix_array_v2_usage_example.cpp`).
- **Indentation:** Always use **4 spaces** per indent level (never tabs). The PDF builder converts multiples of 4 leading spaces into visual `@\indentguide@` lines in the compiled PDF.
- **Keep lines compact:** Aim for `<= 85` characters per line so code wraps cleanly in both 1-column Full and 2-column Contest PDFs.
- **Avoid `@...@` pairs:** `minted` uses `escapeinside=@@` in [`build/cpp_format.tex`](build/cpp_format.tex), so avoid literal `@` pairs inside C++ code or comments.
- **Self-contained code:** Include brief comments explaining inputs/complexity, and keep helper functions or structs concise and ready to type or paste in a contest.

### Step 2: Add LaTeX notes (Optional)

If the algorithm benefits from complexity tables, API documentation, or mathematical formulas, create a modular `.tex` file in [`content/descriptions/`](content/descriptions):

- **Naming convention:** `<topic>__<algo_slug>.tex` (e.g., `content/descriptions/trees__centroid_decomposition.tex`).
- **Available helper macros** (defined in [`build/cpp_format.tex`](build/cpp_format.tex)):
  - `\fn{method\_name}` — renders an inline monospace function/member badge (escape underscores as `\_`).
  - `\cpx{O(N \log N)}` — renders an inline highlighted complexity badge.
- **Example description file:**
  ```latex
  \textbf{Complexity:} \cpx{O(N \log N)} build, \cpx{O(\log N)} query.

  \begin{itemize}
      \item \fn{build(n)} -- Initializes internal tables.
      \item \fn{query(u, v)} -- Returns answer on path $u \leftrightarrow v$.
  \end{itemize}
  ```

> **Note:** Descriptions are automatically included in the **Full** edition (`include_descriptions: true`) and omitted in the **Contest** edition (`include_descriptions: false`) unless the item is a math-only entry with no `.cpp` file.

### Step 3: Register the entry in `build/catalog.yaml`

Open [`build/catalog.yaml`](build/catalog.yaml), locate the appropriate `- section: ...` block, and add your entry in the desired position:

```yaml
  - title: My New Algorithm
    description: content/descriptions/data_structures__my_new_algorithm.tex  # optional
    file: content/data_structures/my_new_algorithm.cpp
    example:                                                                # optional
      file: content/data_structures/my_new_algorithm_usage_example.cpp
    editions:
    - contest
    - full
```

### Step 4: Keep [`README.md`](README.md) up to date & validate

Update the total `.cpp` count and the matching topic row count (and `Highlights`, if notable) in [`README.md`](README.md), then run validation (`--check`) before committing.

---

## How to Edit an Existing Algorithm

### 1. Find the entry and its linked files

Search [`build/catalog.yaml`](build/catalog.yaml) for the algorithm title or `.cpp` filename:

```bash
git grep "dsu" build/catalog.yaml
```

Check whether the catalog item also references:
- `description:` (a `.tex` file in [`content/descriptions/`](content/descriptions))
- `after:` (a trailing `.tex` note placed below the code)
- `example:` (a companion `*_usage_example.cpp` and optional sub-description)
- `extras:` (additional related `.cpp` files grouped under the same subsection)

### 2. Update the code (and keep linked docs in sync)

- Edit the target file under [`content/`](content) while keeping **4-space indentation**, compact line widths, and valid C++.
- If you changed method names, parameters, indexing (0-based vs 1-based), or time/space complexity:
  - Update the linked `content/descriptions/<name>.tex` file if one exists.
  - Update the linked `*_usage_example.cpp` file so examples still match the implementation.

### 3. Renaming, moving, or deleting files

- **Rename/Move:** Update the `file:` (and `example.file:` / `extras[].file:`) path in [`build/catalog.yaml`](build/catalog.yaml). You can also run `python build/scripts/rename_files.py` if you need to normalize topic/file names inside `content/` to lowercase.
- **Delete:** Remove the `.cpp` file, remove (or update) its entry in [`build/catalog.yaml`](build/catalog.yaml), remove any orphaned `.tex` file from [`content/descriptions/`](content/descriptions), and update the counts in [`README.md`](README.md).

---

## `catalog.yaml` Schema Reference

Every top-level block in [`build/catalog.yaml`](build/catalog.yaml) represents a `\section{...}` containing a list of `items`:

```yaml
- section: Section Display Name
  items:
  # 1. Minimal code-only item
  - title: Algorithm Title
    file: content/topic_folder/algorithm_file.cpp
    editions:
    - full

  # 2. Full-featured item with notes, trailing note, example, and extras
  - title: Feature-Rich Algorithm
    description: content/descriptions/topic__feature_rich.tex    # optional (rendered before code)
    file: content/topic_folder/feature_rich.cpp
    after: content/descriptions/topic__feature_rich_after.tex  # optional (rendered after code)
    extras:                                                    # optional list of sub-listings
    - title: Helper Variant                                    # optional \subsubsection heading
      description: content/descriptions/topic__helper.tex      # optional
      file: content/topic_folder/helper_variant.cpp
      editions: [full]                                         # optional per-extra edition filter
    example:                                                   # optional usage example (Full only)
      title: Usage example                                     # optional (defaults to "Usage example")
      description: content/descriptions/topic__example.tex     # optional
      file: content/topic_folder/feature_rich_usage_example.cpp
    editions:
    - contest
    - full

  # 3. Pure LaTeX math reference item (no .cpp file)
  - title: Key Identities
    description: content/descriptions/topic__key_identities.tex
    editions:
    - contest
    - full
```

**YAML & LaTeX tips:**
- Escape literal ampersands in titles as `\&` (e.g., `nCr \& nPr`).
- Specify `editions:` explicitly on every item (defaults to `[full]` if omitted, but explicit lists keep the catalog clear).

---

## Choosing Editions (`full` vs `contest`)

| Edition | Purpose | Include When... |
| :--- | :--- | :--- |
| **`[contest, full]`** | Compact 2-column contest printout (`01-template-contest.pdf`) + Full reference | The algorithm is battle-tested, concise, and genuinely useful during live contests. |
| **`[full]`** | Complete study & reference notebook (`01-template.pdf`) | The implementation is long, pedagogical, an alternative/redundant variant, or niche. |

> **Tip:** You do **not** need to omit `description:` or `example:` when tagging an item `[contest, full]`. The generator automatically strips descriptions and usage examples when building the `contest` edition.

---

## Validating & Testing Locally

### 1. Validate the catalog (Required)

Run this before committing any change — GitHub Actions runs this exact check automatically:

```bash
python build/scripts/generate_tex.py --check
```

This verifies that:
- Every `file`, `description`, `after`, `example`, and `extras` path referenced in [`build/catalog.yaml`](build/catalog.yaml) exists on disk.
- Every `.cpp` file inside [`content/`](content) is registered in [`build/catalog.yaml`](build/catalog.yaml) (no uncatalogued `.cpp` files).
- Every `.tex` file inside [`content/descriptions/`](content/descriptions) is referenced in [`build/catalog.yaml`](build/catalog.yaml) (no unused/orphaned descriptions).

### 2. Test `.tex` generation & preprocessing (Fast, no LaTeX required)

```bash
python build/scripts/build_pdf.py --edition full --dry-run --out dist/test.pdf
python build/scripts/build_pdf.py --edition contest --dry-run --out dist/test-contest.pdf
```

### 3. Compile PDFs locally (Optional, requires TeX + `minted` v3)

Install Python dependencies (one-time setup):
```bash
pip install pygments latexminted setuptools pyyaml
pip install --no-build-isolation -e ./build
```

Build with Python (Windows / Linux / macOS):
```bash
python build/scripts/build_pdf.py                                      # Full edition -> template.pdf
python build/scripts/build_pdf.py --edition contest                    # Contest edition -> template-contest.pdf
python build/scripts/build_pdf.py --theme vscode_dark_modern           # Specific theme
python build/scripts/build_pdf.py --list-themes                        # List all 8 themes
```

Or on Windows PowerShell:
```powershell
.\build\scripts\build_pdf.ps1
.\build\scripts\build_pdf.ps1 -Edition contest
.\build\scripts\build_pdf.ps1 -Theme list
```

If you build PDFs locally, inspect the generated pages to make sure lines don't overflow margins (especially in 2-column `contest` layout) and LaTeX math renders cleanly.

---

## AI-Assisted Contributions (`AGENTS.md`)

This repository includes [`AGENTS.md`](AGENTS.md) at the root specifically for AI coding agents. It documents:
- Exact folder responsibilities (`content/` vs `build/`)
- A **Ripple-Update Matrix** ensuring AI edits keep code, descriptions, [`build/catalog.yaml`](build/catalog.yaml), [`README.md`](README.md) counts/links, [`CONTRIBUTING.md`](CONTRIBUTING.md), and CI workflows in sync
- C++ formatting, LaTeX macro, and verification requirements

If you use an AI assistant to contribute an algorithm or refactor part of the template, ask it to follow [`AGENTS.md`](AGENTS.md) and run all verification steps before finishing.

---

## Pull Request Checklist

- [ ] Code lives in the appropriate [`content/<topic>/`](content) folder with lowercase `snake_case.cpp` naming.
- [ ] Code uses **4-space indentation**, concise line lengths, and has no raw `@...@` pairs.
- [ ] Code compiles cleanly (`g++ -std=c++20 -Wall -Wextra`) without errors.
- [ ] Entry is registered in [`build/catalog.yaml`](build/catalog.yaml) with appropriate `editions` tags.
- [ ] Linked [`content/descriptions/*.tex`](content/descriptions) and `*_usage_example.cpp` (if any) are up to date.
- [ ] Counts/highlights in [`README.md`](README.md) are updated if files or topics were added, moved, or deleted.
- [ ] `python build/scripts/generate_tex.py --check` passes locally.
- [ ] No generated build artifacts (`*.pdf`, `build/template.tex`, `.temp_build/`, `dist/`, `_minted*/`, `*.aux`, `*.log`) are included in your commit.
