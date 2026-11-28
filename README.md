<div align="center">

# Competitive Programming Template

**A comprehensive C++ & LaTeX ICPC reference notebook — *Tired But Not Retired***

[![Download Latest PDF](https://img.shields.io/badge/Download_Latest_PDF-template.pdf_(Modern_Light)-2ea44f?style=for-the-badge&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template.pdf)

[![All Release Themes](https://img.shields.io/badge/All_Themes-Latest_Release-0969da?style=flat-square&logo=github)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest)
[![Build & Release PDFs](https://github.com/AbdoSleem552/competitive-programming-template/actions/workflows/release.yml/badge.svg)](https://github.com/AbdoSleem552/competitive-programming-template/actions/workflows/release.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](LICENSE)

**264 C++ implementations & usage examples** across **17 algorithm categories**, compiled into a syntax-highlighted LaTeX notebook with custom Pygments themes, VS Code–style indent guides, complexity badges, and math cheatsheets.

</div>

---

## Download by Theme (Latest Release)

Every release automatically builds and attaches all **8 themes** via GitHub Actions. **`template.pdf`** uses **Modern Light** by default for crisp printing and readability.

| Theme | Mode | File | Direct Download |
| :--- | :--- | :--- | :--- |
| **Modern Light** *(Default)* | Light / Print | `template.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template.pdf) |
| **GitHub Light** | Light / Print | `template_github_light.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_github_light.pdf) |
| **Solarized Light** | Light / Print | `template_solarized_light.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_solarized_light.pdf) |
| **High Contrast Light** | Light / Print | `template_light_high_contrast.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_light_high_contrast.pdf) |
| **VS Code Dark Modern** | Dark / Screen | `template_vscode_dark_modern.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_vscode_dark_modern.pdf) |
| **One Dark Pro** | Dark / Screen | `template_one_dark_pro.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_one_dark_pro.pdf) |
| **Monokai** | Dark / Screen | `template_monokai.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_monokai.pdf) |
| **High Contrast Dark** | Dark / Screen | `template_dark_high_contrast.pdf` | [Download](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/template_dark_high_contrast.pdf) |

---

## Contents (17 Topic Folders · 264 Files)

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
| [miscellaneous/](miscellaneous) | 5 | Fast I/O, Josephus Problem, Random in Range, Halazona |
| [game_theory/](game_theory) | 1 | Grundy Numbers with Fixed Moves |

Plus dedicated LaTeX reference sections in [latex/template.tex](latex/template.tex): **Divisibility Rules**, **Summation Formulas**, and **Binomial Coefficients & Lucas's Theorem**.

---

## Repository Structure

```text
.
├── .github/                  # GitHub Actions CI & cross-platform PDF builder
├── latex/                    # LaTeX sources, themes, Pygments lexer/styles, cover & build scripts
│   ├── assets/               # Cover artwork
│   ├── pygments_styles/      # Custom CP C++ Pygments lexer (cp-cpp) & 8 color themes
│   ├── themes/               # LaTeX theme color definitions
│   ├── build_pdf.ps1         # Windows local PDF builder
│   ├── cpp_format.tex        # tcolorbox + minted v3 styling
│   ├── setup.py              # Editable Python package for custom Pygments styles/lexer
│   └── template.tex          # Main LaTeX document
├── LICENSE                   # MIT License
└── <topic>/                  # 17 competitive programming topic directories (*.cpp)
```

---

## Building Locally

### Prerequisites
- A TeX distribution with **`minted` v3** (e.g., MiKTeX on Windows or up-to-date TeX Live)
- Python 3.10+ with `pygments` and `latexminted`:
  ```powershell
  pip install pygments latexminted setuptools
  pip install --no-build-isolation -e ./latex
  ```

### Windows (PowerShell)
```powershell
# Build with default theme (modern_light -> template.pdf)
.\latex\build_pdf.ps1

# Build with a specific theme
.\latex\build_pdf.ps1 -Theme vscode_dark_modern

# List all available themes
.\latex\build_pdf.ps1 -Theme list
```

### Cross-Platform (Python)
```bash
# Build a single theme
python .github/scripts/build_pdf.py --theme modern_light --out dist/template.pdf

# Build all 8 themes into dist/
python .github/scripts/build_pdf.py --all-themes --out-dir dist
```

---

## Automated GitHub Releases

Pushing a version tag or running the workflow manually with a `tag` input builds all 8 themed PDFs in parallel and publishes them to **GitHub Releases**:

```bash
git tag v1.0
git push origin v1.0
```

---

## License

Released under the [MIT License](LICENSE).
