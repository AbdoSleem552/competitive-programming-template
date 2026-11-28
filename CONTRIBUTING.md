# Contributing Guide

Thank you for helping improve this competitive programming template!

All sections, ordering, LaTeX notes, and edition memberships are driven from a single source of truth: [`latex/catalog.yaml`](latex/catalog.yaml). Notice that `latex/template.tex` is generated dynamically at build time and ignored by Git — **never create or edit `latex/template.tex` manually**.

---

## Table of Contents

1. [Repository Architecture](#repository-architecture)
2. [How to Add a New Algorithm](#how-to-add-a-new-algorithm)
3. [How to Edit an Existing Algorithm](#how-to-edit-an-existing-algorithm)
4. [`catalog.yaml` Schema Reference](#catalogyaml-schema-reference)
5. [Choosing Editions (`full` vs `contest`)](#choosing-editions-full-vs-contest)
6. [Validating & Testing Locally](#validating--testing-locally)
7. [Pull Request Checklist](#pull-request-checklist)

---

## Repository Architecture

| Path | Purpose |
| :--- | :--- |
| `<topic>/*.cpp` | Self-contained C++ implementations and usage examples across 17 topic folders |
| [`latex/catalog.yaml`](latex/catalog.yaml) | Defines every PDF section, entry order, linked descriptions/examples, and edition tags |
| [`latex/editions.yaml`](latex/editions.yaml) | Layout settings for `full` (1-col) and `contest` (2-col compact) PDFs |
| [`latex/descriptions/`](latex/descriptions) | Optional modular `.tex` snippets for complexity notes, function summaries, and math derivations |
| [`latex/scripts/generate_tex.py`](latex/scripts/generate_tex.py) | Validates the catalog (`--check`) and renders `.tex` for a chosen edition |
| [`latex/cpp_format.tex`](latex/cpp_format.tex) | Defines `minted` v3 styling and documentation helper macros (`\fn{}`, `\cpx{}`) |

---

## How to Add a New Algorithm

Follow these 3 steps whenever adding a new implementation:

### Step 1: Create the `.cpp` file

Place your file inside the matching topic directory (for example, `data_structures/`, `graph_algorithms/`, or `string_algorithms/`).

- **Naming:** Use lowercase `snake_case.cpp` (e.g., `partially_persistent_dsu.cpp`).
- **Usage examples (optional):** Name companion example files `<algo_name>_usage_example.cpp` (e.g., `suffix_array_v2_usage_example.cpp`).
- **Indentation:** Always use **4 spaces** per indent level (never tabs). The PDF builders convert multiples of 4 leading spaces into visual `@\indentguide@` lines in the compiled PDF.
- **Keep lines compact:** Aim for `<= 85` characters per line so code wraps cleanly in both 1-column Full and 2-column Contest PDFs.
- **Avoid `@...@` pairs:** `minted` uses `escapeinside=@@` in [`latex/cpp_format.tex`](latex/cpp_format.tex), so avoid putting literal `@` pairs inside C++ code or comments.
- **Self-contained code:** Include brief comments explaining inputs/complexity, and keep helper functions or structs concise and ready to type or paste in a contest.

### Step 2: Add LaTeX notes (Optional)

If the algorithm benefits from complexity tables, API documentation, or mathematical formulas, create a modular `.tex` file in [`latex/descriptions/`](latex/descriptions):

- **Naming convention:** `<topic>__<algo_slug>.tex` (e.g., `latex/descriptions/trees__centroid_decomposition.tex`).
- **Available helper macros** (defined in [`latex/cpp_format.tex`](latex/cpp_format.tex)):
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

### Step 3: Register the entry in `latex/catalog.yaml`

Open [`latex/catalog.yaml`](latex/catalog.yaml), locate the appropriate `- section: ...` block, and add your entry in the desired position:

```yaml
  - title: My New Algorithm
    description: latex/descriptions/data_structures__my_new_algorithm.tex  # optional
    file: data_structures/my_new_algorithm.cpp
    example:                                                              # optional
      file: data_structures/my_new_algorithm_usage_example.cpp
    editions:
    - contest
    - full
```

Make sure to test everything with `--check` right away (see [Validating & Testing Locally](#validating--testing-locally)).

---

## How to Edit an Existing Algorithm

### 1. Find the entry and its linked files

Search [`latex/catalog.yaml`](latex/catalog.yaml) for the algorithm title or `.cpp` filename:

```bash
# Cross-platform search
git grep "dsu" latex/catalog.yaml
```

Check whether the catalog item also references:
- `description:` (a `.tex` file in `latex/descriptions/`)
- `after:` (a trailing `.tex` note placed below the code)
- `example:` (a companion `*_usage_example.cpp` and optional sub-description)
- `extras:` (additional related `.cpp` files grouped under the same subsection)

### 2. Update the code (and keep linked docs in sync)

- Edit the target `.cpp` file while keeping **4-space indentation**, compact line widths, and valid C++.
- If you changed method names, parameters, indexing (0-based vs 1-based), or time/space complexity:
  - Update the linked `latex/descriptions/<name>.tex` file if one exists.
  - Update the linked `*_usage_example.cpp` file so examples still match the implementation.

### 3. Renaming, moving, or deleting files

- **Rename/Move:** Update the `file:` (and `example.file:` / `extras[].file:`) path in [`latex/catalog.yaml`](latex/catalog.yaml). You can also run `python latex/rename_files.py` if you need to normalize topic/file names to lowercase.
- **Delete:** Remove the `.cpp` file and remove (or update) its corresponding entry in [`latex/catalog.yaml`](latex/catalog.yaml) and any orphaned `.tex` file in [`latex/descriptions/`](latex/descriptions).

---

## `catalog.yaml` Schema Reference

Every top-level block in [`latex/catalog.yaml`](latex/catalog.yaml) represents a `\section{...}` containing a list of `items`:

```yaml
- section: Section Display Name
  items:
  # 1. Minimal code-only item
  - title: Algorithm Title
    file: topic_folder/algorithm_file.cpp
    editions:
    - full

  # 2. Full-featured item with notes, trailing note, example, and extras
  - title: Feature-Rich Algorithm
    description: latex/descriptions/topic__feature_rich.tex    # optional (rendered before code)
    file: topic_folder/feature_rich.cpp
    after: latex/descriptions/topic__feature_rich_after.tex  # optional (rendered after code)
    extras:                                                  # optional list of sub-listings
    - title: Helper Variant                                  # optional \subsubsection heading
      description: latex/descriptions/topic__helper.tex      # optional
      file: topic_folder/helper_variant.cpp
      editions: [full]                                       # optional per-extra edition filter
    example:                                                 # optional usage example (Full only)
      title: Usage example                                   # optional (defaults to "Usage example")
      description: latex/descriptions/topic__example.tex     # optional
      file: topic_folder/feature_rich_usage_example.cpp
    editions:
    - contest
    - full

  # 3. Pure LaTeX math reference item (no .cpp file)
  - title: Key Identities
    description: latex/descriptions/topic__key_identities.tex
    editions:
    - contest
    - full
```

**YAML & LaTeX tips:**
- Escape literal ampersands in titles as `\&` (e.g., `nCr \& nPr`).
- Use `editions:` explicitly on every item (defaults to `[full]` if omitted, but explicit lists keep the catalog clear).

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
python latex/scripts/generate_tex.py --check
```

This verifies that:
- Every `file`, `description`, `after`, `example`, and `extras` path referenced in `latex/catalog.yaml` exists on disk.
- Every `.cpp` file inside the 17 topic folders is registered in `latex/catalog.yaml` (no orphaned `.cpp` files).

### 2. Test `.tex` generation (Fast, no LaTeX required)

```bash
python .github/scripts/build_pdf.py --edition full --dry-run --out dist/test.pdf
python .github/scripts/build_pdf.py --edition contest --dry-run --out dist/test-contest.pdf
```

### 3. Compile PDFs locally (Optional, requires TeX + `minted` v3)

Install Python dependencies (one-time setup):
```bash
pip install pygments latexminted setuptools pyyaml
pip install --no-build-isolation -e ./latex
```

Build with PowerShell (Windows):
```powershell
.\latex\build_pdf.ps1                   # Full edition (modern_light -> template.pdf)
.\latex\build_pdf.ps1 -Edition contest  # Contest edition (2-col -> template-contest.pdf)
```

Build with Python (Linux / macOS / Windows):
```bash
python .github/scripts/build_pdf.py --edition full --theme modern_light --out dist/template.pdf
python .github/scripts/build_pdf.py --edition contest --theme modern_light --out dist/template-contest.pdf
```

If you build PDFs locally, inspect the generated pages to make sure lines don't overflow margins (especially in 2-column `contest` layout) and LaTeX math renders cleanly.

---

## Pull Request Checklist

- [ ] Code uses **4-space indentation**, concise line lengths, and has no raw `@...@` pairs.
- [ ] Code compiles cleanly (`g++ -std=c++20 -Wall -Wextra`) without errors.
- [ ] Entry is registered in [`latex/catalog.yaml`](latex/catalog.yaml) with appropriate `editions` tags.
- [ ] Linked `latex/descriptions/*.tex` and `*_usage_example.cpp` (if any) are up to date.
- [ ] `python latex/scripts/generate_tex.py --check` passes locally.
- [ ] No generated build artifacts (`*.pdf`, `latex/template.tex`, `.temp_build/`, `dist/`, `_minted*/`, `*.aux`, `*.log`) are included in your commit.
- [ ] Commit messages follow concise conventional style (e.g., `feat(trees): add heavy-light decomposition example`, `fix(strings): fix off-by-one in kmp`).
