<div align="center">

# Competitive Programming Template

**A comprehensive C++ & LaTeX ICPC reference notebook — *Tired But Not Retired***

[![Download Latest PDF](https://img.shields.io/badge/Download_Latest_PDF-01--template.pdf_(Full)-2ea44f?style=for-the-badge&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/01-template.pdf)
[![Contest Releases](https://img.shields.io/badge/Contest_Edition-2--Column_Releases-0969da?style=for-the-badge&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases?q=contest)

[![All Release Editions](https://img.shields.io/badge/All_Editions_%26_Themes-Latest_Release-6e40c9?style=flat-square&logo=github)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest)
[![Build & Release PDFs](https://github.com/AbdoSleem552/competitive-programming-template/actions/workflows/release.yml/badge.svg)](https://github.com/AbdoSleem552/competitive-programming-template/actions/workflows/release.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](LICENSE)

**266 C++ implementations & usage examples** across **17 algorithm categories**, driven by a single-source catalog (`latex/catalog.yaml`) that builds both a **Full Reference Edition** and a **Compact 2-Column Contest Edition**.

</div>

---

## Editions & Themes (Latest Release)

Every GitHub Release tag (e.g., `v1.0`) automatically publishes **two separate GitHub Releases** from [latex/catalog.yaml](latex/catalog.yaml) and [latex/editions.yaml](latex/editions.yaml):

- **Full Reference Edition (`v1.0` — Latest Release):** 1-column layout, cover page, full mathematical derivations, complexity notes, and all usage examples across all **8 themes** (`01-template.pdf` defaults to **Modern Light**).
- **Contest Edition (`v1.0-contest` — Separate Release):** Compact 2-column layout without cover page, usage examples, or long prose across all **8 themes** (`01-template-contest.pdf` defaults to **Modern Light**).

### Full Edition Assets (`releases/latest`)

| # | Theme | Mode | File | Direct Download |
| :---: | :--- | :--- | :--- | :--- |
| `01` | **Modern Light** *(Default)* | Light / Print | `01-template.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/01-template.pdf) |
| `02` | **GitHub Light** | Light / Print | `02-template-github-light.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/02-template-github-light.pdf) |
| `03` | **Solarized Light** | Light / Print | `03-template-solarized-light.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/03-template-solarized-light.pdf) |
| `04` | **High Contrast Light** | Light / Print | `04-template-light-high-contrast.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/04-template-light-high-contrast.pdf) |
| `05` | **VS Code Dark Modern** | Dark / Screen | `05-template-vscode-dark-modern.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/05-template-vscode-dark-modern.pdf) |
| `06` | **One Dark Pro** | Dark / Screen | `06-template-one-dark-pro.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/06-template-one-dark-pro.pdf) |
| `07` | **Monokai** | Dark / Screen | `07-template-monokai.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/07-template-monokai.pdf) |
| `08` | **High Contrast Dark** | Dark / Screen | `08-template-dark-high-contrast.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/08-template-dark-high-contrast.pdf) |

> **Contest Edition (2-Column Compact):** Available in its own dedicated `<tag>-contest` release on the [Releases page](https://github.com/AbdoSleem552/competitive-programming-template/releases?q=contest) with all 8 themes (`01-template-contest.pdf` through `08-template-contest-dark-high-contrast.pdf`).

---

## Standard Workflow to Update the Template

All sections, ordering, and edition memberships are managed in [latex/catalog.yaml](latex/catalog.yaml) (and validated automatically in CI):

1. **Add your C++ file** inside the topic folder (e.g., `data_structures/my_algo.cpp` and optional `my_algo_usage_example.cpp`).
2. **Add LaTeX notes (optional)** in `latex/descriptions/<name>.tex` if the algorithm needs formulas, tables, or complexity notes.
3. **Register it in [latex/catalog.yaml](latex/catalog.yaml)** with `editions: [contest, full]` or `[full]`:
   ```yaml
   - title: My Algorithm
     file: data_structures/my_algo.cpp
     description: latex/descriptions/my_algo.tex        # optional
     example:
       file: data_structures/my_algo_usage_example.cpp  # optional
     editions: [contest, full]
   ```
4. **Validate before pushing** (ensures all files exist and no `.cpp` file is left uncatalogued):
   ```powershell
   python latex/scripts/generate_tex.py --check
   ```

---

## Contents (17 Topic Folders · 266 Files)

| Topic | Files | Highlights |
| :--- | :---: | :--- |
| [string_algorithms/](string_algorithms) | 38 | KMP, Z, Manacher, Suffix Array V2, Suffix Automaton V2, Suffix Tree, Eertree, Aho-Corasick, Duval, Main-Lorentz, FFT Matching |
| [data_structures/](data_structures) | 39 | DSU (Rollback, Persistent, Partially Persistent), Dynamic Connectivity, Segment Tree (Lazy, Beats, Persistent, 2D, Sparse), Wavelet Tree, Li-Chao, Link-Cut Tree, KD-Tree, PBDS |
| [geometry/](geometry) | 27 | Points/Lines/Segments, Triangles, Circles, Polygon Area/PIP/Convexity, Convex Hull, Polygon Clipping, Max Manhattan Distance |
| [number_theory/](number_theory) | 24 | Miller-Rabin, Sieve / Segmented Sieve / SPF, Pollard's Rho (Big Numbers), BSGS, Tonelli-Shanks, K-th Roots Mod P, Mobius, Euler's Phi (Du-Sieve), Power Tower |
| [graph_algorithms/](graph_algorithms) | 22 | Dijkstra, Bellman-Ford, Floyd, Dinic Max Flow, MCMF, Hopcroft-Karp, Randomized General Graph Matching, Tarjan/Kosaraju SCC, Bridges, 2-SAT, Bron-Kerbosch |
| [tricks/](tricks) | 16 | Bitwise Range XOR/AND, Cyclic Median, Lehmer Code / K-th Permutation, Harmonic Lemma (`sum_of_remainders`, `total_divisors`), Pragmas |
| [range_queries/](range_queries) | 15 | 2D Prefix & Partial Sums, Higher-Order Difference Array, Mo's Algorithm (Hilbert Curve, 3D Updates, On Trees), Sqrt Decomposition, Online MEX |
| [dynamic_programming/](dynamic_programming) | 12 | LIS/LNDS, Divide & Conquer DP, SOS DP, Digit DP, Bitset Binary Splitting, Alien's Trick (WQS), Deque CHT, Knuth Optimization |
| [math/](math) | 12 | Dinkelbach's Algorithm, Floor Sum, Barrett Reduction, Modular Arithmetic, Recursive Mod Inverse, Base Conversion, Exact K-th Roots |
| [fibonacci_tricks/](fibonacci_tricks) | 11 | Fast Doubling, Matrix Form, Pisano Period, Sum & GCD Identities, Cassini Identity, Modulo Prime Properties |
| [trees/](trees) | 11 | Centroid Decomposition, LCA (`O(1)` & Binary Lifting), HLD, DSU on Trees (Sack), Tree Path Hash, Rooted/Unrooted Tree Isomorphism |
| [linear_algebra/](linear_algebra) | 10 | XOR Basis Vector, Berlekamp-Massey, Matrix Exponentiation, Gaussian Elimination (Real & `GF(2)`) |
| [big_numbers/](big_numbers) | 8 | Arbitrary-Precision Add, Subtract, Compare, Multiply, Divide, Modulo, Big Numeric Base |
| [convolution/](convolution) | 7 | FFT, NTT with Mod, FWHT (AND/OR/XOR), LCM/GCD Convolution, Subset Sum Convolution, Min-Plus Convolution, Online Convolution |
| [combinatorics/](combinatorics) | 6 | `nCr`/`nPr` (with Precompute & Overflow Handling), Lucas's Theorem, Stars and Bars, Catalan Numbers |
| [miscellaneous/](miscellaneous) | 6 | Fast I/O, Knight Move Distance, Josephus Problem, Random in Range, Halazona |
| [game_theory/](game_theory) | 1 | Grundy Numbers with Fixed Moves |

Plus dedicated LaTeX reference sections: **Divisibility Rules**, **Summation Formulas**, and **Binomial Coefficients & Lucas's Theorem**.

---

## Repository Structure

```text
.
├── .github/                  # GitHub Actions CI & cross-platform PDF builder
├── latex/                    # Single-source catalog, editions, descriptions, themes & scripts
│   ├── assets/               # Cover artwork
│   ├── descriptions/         # Modular LaTeX descriptions & math reference sections
│   ├── pygments_styles/      # Custom CP C++ Pygments lexer (cp-cpp) & 8 color themes
│   ├── scripts/              # generate_tex.py (catalog -> .tex + validation)
│   ├── themes/               # LaTeX theme color definitions
│   ├── build_pdf.ps1         # Windows local PDF builder
│   ├── catalog.yaml          # Single source of truth for all sections & editions
│   ├── cpp_format.tex        # tcolorbox + minted v3 styling
│   ├── editions.yaml         # Edition definitions (full, contest)
│   ├── setup.py              # Editable Python package for custom Pygments styles/lexer
│   └── template_base.tex     # LaTeX preamble & layout shell
├── LICENSE                   # MIT License
└── <topic>/                  # 17 competitive programming topic directories (*.cpp)
```

---

## Building Locally

### Prerequisites
- A TeX distribution with **`minted` v3** (e.g., MiKTeX on Windows or up-to-date TeX Live)
- Python 3.10+ with `pygments`, `latexminted`, and `pyyaml`:
  ```powershell
  pip install pygments latexminted setuptools pyyaml
  pip install --no-build-isolation -e ./latex
  ```

### Windows (PowerShell)
```powershell
# Build full edition with default theme (modern_light -> template.pdf)
.\latex\build_pdf.ps1

# Build compact 2-column contest edition (-> template-contest.pdf)
.\latex\build_pdf.ps1 -Edition contest

# Build with a specific theme
.\latex\build_pdf.ps1 -Theme vscode_dark_modern
.\latex\build_pdf.ps1 -Edition contest -Theme vscode_dark_modern

# List all available themes
.\latex\build_pdf.ps1 -Theme list
```

### Cross-Platform (Python)
```bash
# Validate catalog
python latex/scripts/generate_tex.py --check

# Build full or contest edition
python .github/scripts/build_pdf.py --edition full --theme modern_light --out dist/template.pdf
python .github/scripts/build_pdf.py --edition contest --theme modern_light --out dist/template-contest.pdf

# Build all 8 themes for an edition
python .github/scripts/build_pdf.py --edition full --all-themes --out-dir dist
```

---

## License

Released under the [MIT License](LICENSE).
