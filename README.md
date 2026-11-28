<div align="center">

# Competitive Programming Template

**A comprehensive C++ & LaTeX ICPC reference notebook — *Tired But Not Retired***

<p>
  <a href="https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/01-template.pdf">
    <img src="https://img.shields.io/badge/Download_Full_Edition-01--template.pdf-2ea44f?style=for-the-badge&logo=adobeacrobatreader&logoColor=white" alt="Download Full Edition PDF">
  </a>
  <a href="https://github.com/AbdoSleem552/competitive-programming-template/releases?q=contest">
    <img src="https://img.shields.io/badge/Download_Contest_Edition-2--Column_PDFs-0969da?style=for-the-badge&logo=adobeacrobatreader&logoColor=white" alt="Download Contest Edition PDFs">
  </a>
</p>

<p>
  <a href="https://github.com/AbdoSleem552/competitive-programming-template/releases/latest">
    <img src="https://img.shields.io/badge/Latest_Release-All_8_Themes-6e40c9?style=flat-square&logo=github" alt="Latest Release">
  </a>
  <a href="https://github.com/AbdoSleem552/competitive-programming-template/actions/workflows/release.yml">
    <img src="https://img.shields.io/badge/Build_%26_Release_PDFs-CI-blue?style=flat-square&logo=githubactions&logoColor=white" alt="Build & Release PDFs">
  </a>
  <a href="CONTRIBUTING.md">
    <img src="https://img.shields.io/badge/PRs-Welcome-brightgreen?style=flat-square&logo=git&logoColor=white" alt="Contributing Guide">
  </a>
  <a href="AGENTS.md">
    <img src="https://img.shields.io/badge/AI_Workflow-AGENTS.md-8957e5?style=flat-square&logo=openai&logoColor=white" alt="AI Agent Guide">
  </a>
  <a href="LICENSE">
    <img src="https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square" alt="License: MIT">
  </a>
</p>

<p>
  <b>264 C++ files</b> &middot; <b>17 topic folders</b> &middot; <b>19 notebook sections</b> &middot; <b>8 Light &amp; Dark themes</b> &middot; <b>2 editions</b>
</p>

<p>
  <a href="#quick-downloads">Quick Downloads</a> &bull;
  <a href="#theme-gallery">Theme Gallery</a> &bull;
  <a href="#contents">Contents</a> &bull;
  <a href="#building-locally">Build Locally</a> &bull;
  <a href="CONTRIBUTING.md">Contribute</a>
</p>

</div>

---

## Quick Downloads

Every release tag (e.g., `v1.0`) is compiled automatically by GitHub Actions into **two separate GitHub Releases** driven by [build/catalog.yaml](build/catalog.yaml) and [build/editions.yaml](build/editions.yaml). Pick the edition that fits your workflow:

<table>
  <thead>
    <tr>
      <th width="50%">Full Reference Edition</th>
      <th width="50%">Contest Edition (2-Column Compact)</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>
        <strong>Best for:</strong> Study, practice, and deep math reference<br><br>
        &bull; <b>Layout:</b> 1-column A4, cover page &amp; detailed TOC<br>
        &bull; <b>Content:</b> All <b>231</b> catalog items, <b>61</b> LaTeX notes, derivations &amp; usage examples<br>
        &bull; <b>Channel:</b> Latest Release (<code>releases/latest</code>)
      </td>
      <td>
        <strong>Best for:</strong> Live ICPC / team contests &amp; compact printing<br><br>
        &bull; <b>Layout:</b> 2-column A4, tight margins (<code>0.4in</code>), compact <code>\scriptsize</code> code<br>
        &bull; <b>Content:</b> <b>137</b> core contest algorithms &amp; math formulas (no cover or examples)<br>
        &bull; <b>Channel:</b> Dedicated Contest Release (<code>&lt;tag&gt;-contest</code>)
      </td>
    </tr>
    <tr>
      <td align="center">
        <a href="https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/01-template.pdf">
          <img src="https://img.shields.io/badge/Get_Default_Full_PDF-Modern_Light-2ea44f?style=for-the-badge&logo=adobeacrobatreader&logoColor=white" alt="Download Full Edition">
        </a>
        <br>
        <sub>Direct download: <code>01-template.pdf</code> &bull; <a href="#theme-gallery">Pick another theme &darr;</a></sub>
      </td>
      <td align="center">
        <a href="https://github.com/AbdoSleem552/competitive-programming-template/releases?q=contest">
          <img src="https://img.shields.io/badge/Get_Contest_PDFs-2--Column_Releases-0969da?style=for-the-badge&logo=adobeacrobatreader&logoColor=white" alt="Open Contest Releases">
        </a>
        <br>
        <sub>Includes <code>01-template-contest.pdf</code> + 7 themes &bull; <a href="#contest-edition-assets">See all files &darr;</a></sub>
      </td>
    </tr>
  </tbody>
</table>

---

## Theme Gallery

All **8 syntax-highlighted themes** are powered by custom Pygments styles ([build/pygments_styles/](build/pygments_styles)) and `minted` v3, complete with indent guides and bracket-pair colorization.

### Full Edition — Direct 1-Click Downloads (`releases/latest`)

#### Light Themes (Print-Friendly)

| # | Theme | Description | Asset Name | Direct Download |
| :---: | :--- | :--- | :--- | :---: |
| `01` | **Modern Light** *(Default)* | VS Code accent colors on crisp white | `01-template.pdf` | [![Download Modern Light](https://img.shields.io/badge/Download-Default_PDF-2ea44f?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/01-template.pdf) |
| `02` | **GitHub Light** | Classic GitHub light syntax palette | `02-template-github-light.pdf` | [![Download GitHub Light](https://img.shields.io/badge/Download-Light_PDF-0969da?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/02-template-github-light.pdf) |
| `03` | **Solarized Light** | Warm low-glare Solarized Light palette | `03-template-solarized-light.pdf` | [![Download Solarized Light](https://img.shields.io/badge/Download-Light_PDF-0969da?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/03-template-solarized-light.pdf) |
| `04` | **High Contrast Light** | Maximum contrast for clean laser printing | `04-template-light-high-contrast.pdf` | [![Download High Contrast Light](https://img.shields.io/badge/Download-Light_PDF-0969da?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/04-template-light-high-contrast.pdf) |

#### Dark Themes (Screen Reading)

| # | Theme | Description | Asset Name | Direct Download |
| :---: | :--- | :--- | :--- | :---: |
| `05` | **VS Code Dark Modern** | Exact VS Code Dark Modern palette | `05-template-vscode-dark-modern.pdf` | [![Download VS Code Dark Modern](https://img.shields.io/badge/Download-Dark_PDF-6e40c9?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/05-template-vscode-dark-modern.pdf) |
| `06` | **One Dark Pro** | Classic VS Code One Dark Pro palette | `06-template-one-dark-pro.pdf` | [![Download One Dark Pro](https://img.shields.io/badge/Download-Dark_PDF-6e40c9?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/06-template-one-dark-pro.pdf) |
| `07` | **Monokai** | Vibrant Monokai dark color scheme | `07-template-monokai.pdf` | [![Download Monokai](https://img.shields.io/badge/Download-Dark_PDF-6e40c9?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/07-template-monokai.pdf) |
| `08` | **High Contrast Dark** | Maximum contrast dark theme | `08-template-dark-high-contrast.pdf` | [![Download High Contrast Dark](https://img.shields.io/badge/Download-Dark_PDF-6e40c9?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases/latest/download/08-template-dark-high-contrast.pdf) |

<a id="contest-edition-assets"></a>
<details>
<summary><b>Contest Edition Assets (2-Column Compact — All 8 Themes)</b></summary>
<br>

Contest builds are published under dedicated `<tag>-contest` releases (separate from `/releases/latest` so `/releases/latest` always resolves to the Full Edition). Open the latest Contest release below and download your preferred theme:

[![Browse Contest Releases](https://img.shields.io/badge/Open_Contest_Releases-Choose_Any_Theme-0969da?style=for-the-badge&logo=github&logoColor=white)](https://github.com/AbdoSleem552/competitive-programming-template/releases?q=contest)

| # | Theme | Mode | Contest Release Asset |
| :---: | :--- | :--- | :--- |
| `01` | **Modern Light** *(Default)* | Light / Print | `01-template-contest.pdf` |
| `02` | **GitHub Light** | Light / Print | `02-template-contest-github-light.pdf` |
| `03` | **Solarized Light** | Light / Print | `03-template-contest-solarized-light.pdf` |
| `04` | **High Contrast Light** | Light / Print | `04-template-contest-light-high-contrast.pdf` |
| `05` | **VS Code Dark Modern** | Dark / Screen | `05-template-contest-vscode-dark-modern.pdf` |
| `06` | **One Dark Pro** | Dark / Screen | `06-template-contest-one-dark-pro.pdf` |
| `07` | **Monokai** | Dark / Screen | `07-template-contest-monokai.pdf` |
| `08` | **High Contrast Dark** | Dark / Screen | `08-template-contest-dark-high-contrast.pdf` |

</details>

---

## Contents

**17 Topic Folders · 264 C++ Files**

| Topic | Files | Highlights |
| :--- | :---: | :--- |
| [content/string_algorithms/](content/string_algorithms) | 38 | KMP, Z, Manacher, Suffix Array V2, Suffix Automaton V2, Suffix Tree, Eertree, Aho-Corasick, Duval, Main-Lorentz, FFT Matching |
| [content/data_structures/](content/data_structures) | 39 | DSU (Rollback, Persistent, Partially Persistent), Dynamic Connectivity, Segment Tree (Lazy, Beats, Persistent, 2D, Sparse), Wavelet Tree, Li-Chao, Link-Cut Tree, KD-Tree, PBDS |
| [content/geometry/](content/geometry) | 27 | Points/Lines/Segments, Triangles, Circles, Polygon Area/PIP/Convexity, Convex Hull, Polygon Clipping, Max Manhattan Distance |
| [content/number_theory/](content/number_theory) | 24 | Miller-Rabin, Sieve / Segmented Sieve / SPF, Pollard's Rho (Big Numbers), BSGS, Tonelli-Shanks, K-th Roots Mod P, Mobius, Euler's Phi (Du-Sieve), Power Tower |
| [content/graph_algorithms/](content/graph_algorithms) | 22 | Dijkstra, Bellman-Ford, Floyd, Dinic Max Flow, MCMF, Hopcroft-Karp, Randomized General Graph Matching, Tarjan/Kosaraju SCC, Bridges, 2-SAT, Bron-Kerbosch |
| [content/tricks/](content/tricks) | 16 | Bitwise Range XOR/AND, Cyclic Median, Lehmer Code / K-th Permutation, Harmonic Lemma (`sum_of_remainders`, `total_divisors`), Pragmas |
| [content/range_queries/](content/range_queries) | 15 | 2D Prefix & Partial Sums, Higher-Order Difference Array, Mo's Algorithm (Hilbert Curve, 3D Updates, On Trees), Sqrt Decomposition, Online MEX |
| [content/dynamic_programming/](content/dynamic_programming) | 12 | LIS/LNDS, Divide & Conquer DP, SOS DP, Digit DP, Bitset Binary Splitting, Alien's Trick (WQS), Deque CHT, Knuth Optimization |
| [content/math/](content/math) | 12 | Dinkelbach's Algorithm, Floor Sum, Barrett Reduction, Modular Arithmetic, Recursive Mod Inverse, Base Conversion, Exact K-th Roots |
| [content/fibonacci_tricks/](content/fibonacci_tricks) | 11 | Fast Doubling, Matrix Form, Pisano Period, Sum & GCD Identities, Cassini Identity, Modulo Prime Properties |
| [content/trees/](content/trees) | 11 | Centroid Decomposition, LCA (`O(1)` & Binary Lifting), HLD, DSU on Trees (Sack), Tree Path Hash, Rooted/Unrooted Tree Isomorphism |
| [content/linear_algebra/](content/linear_algebra) | 10 | XOR Basis Vector, Berlekamp-Massey, Matrix Exponentiation, Gaussian Elimination (Real & `GF(2)`) |
| [content/big_numbers/](content/big_numbers) | 8 | Arbitrary-Precision Add, Subtract, Compare, Multiply, Divide, Modulo, Big Numeric Base |
| [content/convolution/](content/convolution) | 7 | FFT, NTT with Mod, FWHT (AND/OR/XOR), LCM/GCD Convolution, Subset Sum Convolution, Min-Plus Convolution, Online Convolution |
| [content/combinatorics/](content/combinatorics) | 6 | `nCr`/`nPr` (with Precompute & Overflow Handling), Lucas's Theorem, Stars and Bars, Catalan Numbers |
| [content/miscellaneous/](content/miscellaneous) | 5 | Fast I/O, Knight Move Distance, Josephus Problem, Random in Range, Halazona |
| [content/game_theory/](content/game_theory) | 1 | Grundy Numbers with Fixed Moves |

Plus dedicated LaTeX reference sections in [content/descriptions/](content/descriptions): **Divisibility Rules**, **Summation Formulas**, and **Binomial Coefficients & Lucas's Theorem**.

---

## Contributing

Want to add a new algorithm, optimize an existing implementation, or add LaTeX complexity notes?

1. Add or update the `.cpp` file inside [`content/<topic>/`](content) (4-space indentation).
2. *(Optional)* Add modular LaTeX notes in [`content/descriptions/`](content/descriptions).
3. Register or update the entry in [build/catalog.yaml](build/catalog.yaml) with `editions: [contest, full]` or `[full]`.
4. Update counts/highlights in `README.md` if applicable and validate before opening a PR:
   ```bash
   python build/scripts/generate_tex.py --check
   ```

Read **[CONTRIBUTING.md](CONTRIBUTING.md)** for the full contributor walkthrough (`catalog.yaml` schema, `\fn{}` / `\cpx{}` LaTeX macros, edition tagging rules, and local testing). For AI coding assistants, see **[AGENTS.md](AGENTS.md)** for full-repository synchronization rules.

---

## Repository Structure

```text
.
├── .github/workflows/release.yml   # GitHub Actions matrix PDF builds & split releases
├── content/                        # KACTL-style notebook content
│   ├── <17 topic folders>/         # 264 competitive programming C++ files (*.cpp)
│   └── descriptions/               # 61 modular LaTeX descriptions & math sections
├── build/                          # Single-source PDF engine, config, themes & tooling
│   ├── assets/                     # Cover artwork
│   ├── pygments_styles/            # Custom CP C++ Pygments lexer (cp-cpp) & 8 styles
│   ├── scripts/                    # generate_tex.py, build_pdf.py, build_pdf.ps1, rename_files.py
│   ├── themes/                     # 8 LaTeX theme color definitions
│   ├── catalog.yaml                # Single source of truth for sections, ordering & editions
│   ├── cpp_format.tex              # tcolorbox + minted v3 styling & helper macros
│   ├── editions.yaml               # Edition definitions (full, contest)
│   ├── pyproject.toml              # Editable Python package config (cp-pygments-styles)
│   └── template_base.tex           # LaTeX preamble & layout shell
├── AGENTS.md                       # AI assistant guide & repo sync contract
├── CONTRIBUTING.md                 # Human contributor guide
└── LICENSE                         # MIT License
```

---

## Building Locally

### Prerequisites
- A TeX distribution with **`minted` v3** (e.g., MiKTeX on Windows or up-to-date TeX Live)
- Python 3.10+ with `pygments`, `latexminted`, `setuptools`, and `pyyaml`:
  ```bash
  pip install pygments latexminted setuptools pyyaml
  pip install --no-build-isolation -e ./build
  ```

<details>
<summary><b>Cross-Platform (Python) &amp; Windows (PowerShell) Build Commands</b></summary>
<br>

**Cross-Platform (Python — Windows, Linux & macOS):**
```bash
# Validate catalog, content files, and descriptions
python build/scripts/generate_tex.py --check

# Build default Full / Contest PDFs in repo root
python build/scripts/build_pdf.py
python build/scripts/build_pdf.py --edition contest

# Build with a specific theme or custom output path
python build/scripts/build_pdf.py --edition full --theme vscode_dark_modern --out dist/template-vscode-dark-modern.pdf

# Build all 8 themes for an edition into dist/
python build/scripts/build_pdf.py --edition full --all-themes --out-dir dist
python build/scripts/build_pdf.py --edition contest --all-themes --out-dir dist

# List all available themes
python build/scripts/build_pdf.py --list-themes
```

**Windows (PowerShell wrapper):**
```powershell
.\build\scripts\build_pdf.ps1
.\build\scripts\build_pdf.ps1 -Edition contest
.\build\scripts\build_pdf.ps1 -Theme vscode_dark_modern
.\build\scripts\build_pdf.ps1 -Theme list
```

</details>

---

## License

Released under the [MIT License](LICENSE).
