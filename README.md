# Spatial Search Algorithms

Collection of C++ spatial query algorithms.

## Packages

| Libraries     | Description |
| ------------- | ----------- |
| `core`          | Common data structures, math and geometry types, and other utilities. |
| `api`           | API bindings for `benchmark` to run algorithms interchangeably via Liskov Substitution Principle. |
| `brute_force`   | Brute force algorithm which considers all points. |
| `quad_tree`     | Groups points into cells which subdivide once they contain more points than their capacity, up-to a maximum depth . |
| `uniform_grid`  | Groups points into equally sized grid cells. |

| Executables   | Description |
| ------------- | ----------- |
| `benchmark`     | Builds and links all of the libraries above to compare relative performance via `google/benchmark`. |

## Third-Party Dependencies

| Project Name      | Reason      |
| ----------------- | ----------- |
| Google Benchmark  | For measuring relative algorithm performance, and producing JSON files used to generate graphs. |

## Recommended IDE Setup

* C++26
* MSVC cl (Visual Studio 18 2026), clang (22+)
* [CMake](https://cmake.org/) (4.5+)
* [VS Code](https://code.visualstudio.com/)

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
  <img alt="UML Build Architecture Diagram" src="docs/images/build-architecture-dark.png">
</picture>


## Setup Time

<details><summary>[Windows] BruteForceAlgorithm/BM_Setup</summary>

![Brute Force Algorithm setup time, 100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BruteForceAlgorithm-BM_Setup-100K.png)

![Brute Force Algorithm setup time, 1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BruteForceAlgorithm-BM_Setup-1M.png)

![Brute Force Algorithm setup time, 10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BruteForceAlgorithm-BM_Setup-10M.png)

</details>

<details><summary>[Linux] BruteForceAlgorithm/BM_Setup</summary>

![Brute Force Algorithm setup time, 100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BruteForceAlgorithm-BM_Setup-100K.png)

![Brute Force Algorithm setup time, 1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BruteForceAlgorithm-BM_Setup-1M.png)

![Brute Force Algorithm setup time, 10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BruteForceAlgorithm-BM_Setup-10M.png)

</details>

<details><summary>[Windows] UniformGridAlgorithm/BM_Setup</summary>

![Uniform Grid Algorithm setup time, 100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/UniformGridAlgorithm-BM_Setup-100K.png)

![Uniform Grid Algorithm setup time, 1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/UniformGridAlgorithm-BM_Setup-1M.png)

![Uniform Grid Algorithm setup time, 10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/UniformGridAlgorithm-BM_Setup-10M.png)

</details>

<details><summary>[Linux] UniformGridAlgorithm/BM_Setup</summary>

![Uniform Grid Algorithm setup time, 100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/UniformGridAlgorithm-BM_Setup-100K.png)

![Uniform Grid Algorithm setup time, 1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/UniformGridAlgorithm-BM_Setup-1M.png)

![Uniform Grid Algorithm setup time, 10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/UniformGridAlgorithm-BM_Setup-10M.png)

</details>

## Query Time

<details><summary>[Windows] BruteForceAlgorithm/BM_Query</summary>

![Brute Force Algorithm query time, 100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BruteForceAlgorithm-BM_Query-100K.png)

![Brute Force Algorithm query time, 1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BruteForceAlgorithm-BM_Query-1M.png)

![Brute Force Algorithm query time, 10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/BruteForceAlgorithm-BM_Query-10M.png)

</details>

<details><summary>[Linux] BruteForceAlgorithm/BM_Query</summary>

![Brute Force Algorithm query time, 100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BruteForceAlgorithm-BM_Query-100K.png)

![Brute Force Algorithm query time, 1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BruteForceAlgorithm-BM_Query-1M.png)

![Brute Force Algorithm query time, 10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/BruteForceAlgorithm-BM_Query-10M.png)

</details>

<details><summary>[Windows] UniformGridAlgorithm/BM_Query</summary>

![Uniform Grid Algorithm query time, 100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/UniformGridAlgorithm-BM_Query-100K.png)

![Uniform Grid Algorithm query time, 1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/UniformGridAlgorithm-BM_Query-1M.png)

![Uniform Grid Algorithm query time, 10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-win-release/UniformGridAlgorithm-BM_Query-10M.png)

</details>

<details><summary>[Linux] UniformGridAlgorithm/BM_Query</summary>

![Uniform Grid Algorithm query time, 100K points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/UniformGridAlgorithm-BM_Query-100K.png)

![Uniform Grid Algorithm query time, 1M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/UniformGridAlgorithm-BM_Query-1M.png)

![Uniform Grid Algorithm query time, 10M points](https://AdamEttenberger.github.io/spatial-search/benchmark-linux-clang-release/UniformGridAlgorithm-BM_Query-10M.png)

</details>
