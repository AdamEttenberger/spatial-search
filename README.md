# Spatial Search Algorithms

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
