# Spatial Search Algorithms

Collection of C++ spatial query algorithms.

## Packages

| Libraries       | Description |
| --------------- | ----------- |
| `core`          | Common data structures, math and geometry types, and other utilities. |
| `api`           | API bindings for `benchmark` to run algorithms interchangeably via Liskov Substitution Principle. |
| `brute_force`   | Brute force algorithm which considers all points. |
| `kd_tree`       | Binary space partition where nodes are grouped into "lower" and "upper" regions using the median axis value, alternating the partitioning axis with tree depth. |
| `quad_tree`     | Groups points into cells which subdivide once they contain more points than their capacity, up-to a maximum depth . |
| `uniform_grid`  | Groups points into equally sized grid cells. |

| Executables     | Description |
| --------------- | ----------- |
| `benchmark`     | Builds and links all of the libraries above to compare relative performance via [google/benchmark](https://github.com/google/benchmark). |
| `test`          | Builds and links all of the libraries above to run unit tests via [google/googletest](https://github.com/google/googletest). |

## Third-Party Dependencies

| Project Name                                            | Reason |
| ------------------------------------------------------- | ------ |
| [Google Benchmark](https://github.com/google/benchmark) | Measuring relative algorithm performance, and producing JSON files used to generate graphs. |
| [Google Test](https://github.com/google/googletest)     | Testing algorithm edge cases. |
| [Matplotlib](https://matplotlib.org/)                   | Generating graph images from benchmark results during GitHub Actions CI Pipeline. |

## Recommended IDE Setup

* C++26
* MSVC cl ([Visual Studio 18 2026](https://visualstudio.microsoft.com/)), [clang](https://clang.llvm.org/) (21+)
* [CMake](https://cmake.org/) (4.5+)
* [VS Code](https://code.visualstudio.com/)
* (Optional, GitHub Actions) [Python](https://www.python.org/) (3+)
* (Optional, GitHub Actions) [Matplotlib](https://matplotlib.org/) (3.11+)

## Supported Platforms

* Windows 11
* Linux (ubuntu-latest)

## Build

```sh
# Configure
cmake --preset win-release

# Build & Install
cmake --build --preset win-release

# Run Benchmark
out/install/release/bin/benchmark.exe
```

## UML Build Architecture Diagram

<picture>
  <source media="(prefers-color-scheme: light)" srcset="docs/images/build-architecture-light.png">
  <img alt="UML Build Architecture Diagram" width="800" src="docs/images/build-architecture-dark.png">
</picture>

## CI Pipeline

<picture>
  <source media="(prefers-color-scheme: light)" srcset="docs/images/ci-pipeline-light.png">
  <img alt="CI Pipeline Diagram" width="800" src="docs/images/ci-pipeline-dark.png">
</picture>

When executed, the CI Pipeline:

* Builds the CMake project.
* Runs the benchmark suite and archives the results.

Upon successfully building and running the benchmark suite:

* Collects the benchmark results for the current run.
* Collets the rolling benchmark history from GitHub Pages.
* Normalizes the artifact results and merges them into the rolling history.
* Generates performance graphs.
* Publishes the benchmark results and graphs to GitHub Pages.

# Results

## Setup Time

<details><summary>Windows</summary><ul>
<li><details><summary>*/BM_Setup/100K</summary>

![100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BM_Setup-100K.png)

</details></li>
<li><details><summary>*/BM_Setup/1M</summary>

![1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BM_Setup-1M.png)

</details></li>
<li><details><summary>*/BM_Setup/10M</summary>

![10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BM_Setup-10M.png)

</details></li>
</ul></details>

<!-- -->

<details><summary>Linux</summary><ul>
<li><details><summary>*/BM_Setup/100K</summary>

![100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BM_Setup-100K.png)

</details></li>
<li><details><summary>*/BM_Setup/1M</summary>

![1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BM_Setup-1M.png)

</details></li>
<li><details><summary>*/BM_Setup/10M</summary>

![10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BM_Setup-10M.png)

</details></li>
</ul></details>

## Query Time

<details><summary>Windows</summary><ul>
<li><details><summary>*/BM_Query/100K</summary>

![100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BM_Query-100K.png)

</details></li>
<li><details><summary>*/BM_Query/1M</summary>

![1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BM_Query-1M.png)

</details></li>
<li><details><summary>*/BM_Query/10M</summary>

![10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BM_Query-10M.png)

</details></li>
</ul></details>

<!-- -->

<details><summary>Linux</summary><ul>
<li><details><summary>*/BM_Query/100K</summary>

![100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BM_Query-100K.png)

</details></li>
<li><details><summary>*/BM_Query/1M</summary>

![1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BM_Query-1M.png)

</details></li>
<li><details><summary>*/BM_Query/10M</summary>

![10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BM_Query-10M.png)

</details></li>
</ul></details>
