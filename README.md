<div align="center">

# Competitive Programming Template

**A comprehensive C++ & LaTeX ICPC reference notebook — *Tired But Not Retired***

[![Download Latest PDF](https://img.shields.io/badge/Download_Latest_PDF-template.pdf_(Full_Edition)-2ea44f?style=for-the-badge&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template.pdf)
[![Download Contest PDF](https://img.shields.io/badge/Download_Contest_PDF-Lightweight_2--Column-0969da?style=for-the-badge&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_contest.pdf)

[![All Release Themes](https://img.shields.io/badge/All_Editions_%26_Themes-Latest_Release-6e40c9?style=flat-square&logo=github)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest)
[![Build & Release PDFs](https://github.com/AbdoSleem552/competitive-programming-template/actions/workflows/release.yml/badge.svg)](https://github.com/AbdoSleem552/competitive-programming-template/actions/workflows/release.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](LICENSE)

**266 C++ implementations & usage examples** across **17 algorithm categories**, driven by a single-source catalog (`latex/catalog.yaml`) that builds both a **Full Reference Edition** and a **Lightweight 2-Column Contest Edition**.

</div>

---

## Editions & Themes (Latest Release)

Every GitHub Release automatically builds **both editions** from [latex/catalog.yaml](latex/catalog.yaml) and [latex/editions.yaml](latex/editions.yaml):

- **Full Edition (`full`):** 1-column layout, cover page, full mathematical derivations, complexity notes, and all usage examples across all **8 themes** (`template.pdf` defaults to **Modern Light**).
- **Lightweight Contest Edition (`light`):** Compact 2-column layout without cover page, usage examples, or long prose—focused on core battle-tested templates for contest printing (`template_contest.pdf` / `template_contest_dark.pdf`).

| Edition | Theme | Mode | File | Direct Download |
| :--- | :--- | :--- | :--- | :--- |
| **Full** *(Default)* | **Modern Light** | Light / Print | `template.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template.pdf) |
| **Contest (2-Col)** | **Modern Light** | Light / Print | `template_contest.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_contest.pdf) |
| **Contest (2-Col)** | **VS Code Dark Modern** | Dark / Screen | `template_contest_dark.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_contest_dark.pdf) |
| **Full** | **GitHub Light** | Light / Print | `template_github_light.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_github_light.pdf) |
| **Full** | **Solarized Light** | Light / Print | `template_solarized_light.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_solarized_light.pdf) |
| **Full** | **High Contrast Light** | Light / Print | `template_light_high_contrast.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_light_high_contrast.pdf) |
| **Full** | **VS Code Dark Modern** | Dark / Screen | `template_vscode_dark_modern.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_vscode_dark_modern.pdf) |
| **Full** | **One Dark Pro** | Dark / Screen | `template_one_dark_pro.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_one_dark_pro.pdf) |
| **Full** | **Monokai** | Dark / Screen | `template_monokai.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_monokai.pdf) |
| **Full** | **High Contrast Dark** | Dark / Screen | `template_dark_high_contrast.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_dark_high_contrast.pdf) |

---

## Standard Workflow to Update the Template

All sections, ordering, and edition memberships are managed in [latex/catalog.yaml](latex/catalog.yaml) (and validated automatically in CI):

1. **Add your C++ file** inside the topic folder (e.g., `data_structures/my_algo.cpp` and optional `my_algo_usage_example.cpp`).
2. **Add LaTeX notes (optional)** in `latex/descriptions/<name>.tex` if the algorithm needs formulas, tables, or complexity notes.
3. **Register it in [latex/catalog.yaml](latex/catalog.yaml)** with `editions: [light, full]` or `[full]`:
   ```yaml
   - title: My Algorithm
     file: data_structures/my_algo.cpp
     description: latex/descriptions/my_algo.tex   # optional
     example:
       file: data_structures/my_algo_usage_example.cpp  # optional
     editions: [light, full]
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
│   ├── editions.yaml         # Edition definitions (full, light)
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

# Build lightweight 2-column contest edition (-> template_contest.pdf)
.\latex\build_pdf.ps1 -Edition light

# Build with a specific theme
.\latex\build_pdf.ps1 -Theme vscode_dark_modern
.\latex\build_pdf.ps1 -Edition light -Theme vscode_dark_modern

# List all available themes
.\latex\build_pdf.ps1 -Theme list
```

### Cross-Platform (Python)
```bash
# Validate catalog
python latex/scripts/generate_tex.py --check

# Build full or lightweight edition
python .github/scripts/build_pdf.py --edition full --theme modern_light --out dist/template.pdf
python .github/scripts/build_pdf.py --edition light --theme modern_light --out dist/template_contest.pdf

# Build all 8 themes for an edition
python .github/scripts/build_pdf.py --edition full --all-themes --out-dir dist
```

---

## License

Released under the [MIT License](LICENSE).
