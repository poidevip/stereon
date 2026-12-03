# Stereon

**A lightweight C++20 geometry processing toolkit for triangular meshes.**

Stereon is a small geometry processing project focused on mesh analysis, topology, numerical smoothing algorithms, and performance optimization.

Built with C++20, GLM and OpenMP, it provides a command-line interface for inspecting, validating, analyzing, and smoothing 3D meshes in Wavefront OBJ format.

The project explores fundamental concepts used in computer graphics and computational geometry, including discrete differential geometry, sparse adjacency representations, numerical methods, and parallel computation.

![Mesh smoothing](./docs/images/smoothing.png)

![Mesh data](./docs/images/data.png)

---

## Features

### Mesh representation and I/O

- Indexed triangular mesh representation.
- Vertex and face access.
- Wavefront OBJ import and export.
- Mesh validation and structural checks.

### Geometry analysis

- Axis-aligned bounding boxes (AABB).
- Surface area computation.
- Signed volume computation.
- Mesh bounds and geometric statistics.
- Triangle quality analysis:
  - Minimum and maximum interior angles.
  - Average and maximum triangle aspect ratio.
  - Degenerate triangle detection.

### Topology analysis

- Vertex adjacency.
- Boundary edge detection.
- Non-manifold edge detection.
- Connected component analysis.
- Boundary vertex identification.

### Mesh smoothing

Three smoothing methods are currently implemented:

**Uniform Laplacian smoothing**

Uses uniform neighbor weights to iteratively update vertex positions.

**Taubin smoothing**

Applies alternating positive and negative Laplacian passes to reduce the shrinkage commonly associated with conventional Laplacian smoothing.

**Cotangent Laplacian smoothing**

Uses geometry-dependent cotangent weights to approximate the discrete Laplace-Beltrami operator.

The cotangent implementation uses a compressed sparse row (CSR) representation to store weighted vertex adjacency efficiently. Weights are precomputed once per smoothing operation and reused across iterations. See below for the impact of such pre-computation on performance.

Boundary preservation is supported by all smoothing methods.

### Performance

- C++20 implementation.
- OpenMP parallelization of independent vertex-update loops.
- CSR-based weighted adjacency storage.
- Repeated benchmark measurements using median execution time.
- Vertex-pass throughput reporting.

---

## Tools

| Tool | Use |
| --- | --- |
| C++20 | Core implementation |
| CMake | Build system |
| GLM | Vector and mathematical operations |
| OpenMP | Multithreaded computation |
| Catch2 | Unit testing |
| vcpkg | Dependency management |
| Doxygen | Source code documentation |

---

## Project structure

```text
stereon/
├── assets/
│   └── bunny.obj
│
├── docs/
│
├── include/
│   └── stereon/
│       ├── benchmark/
│       │   └── MeshBenchmark.hpp
│       │
│       ├── cli/
│       │   └── Arguments.hpp
│       │
│       ├── geometry/
│       │   ├── Mesh.hpp
│       │   ├── MeshAnalysis.hpp
│       │   ├── MeshQuality.hpp
│       │   ├── MeshSmoothing.hpp
│       │   ├── MeshTopology.hpp
│       │   ├── MeshValidation.hpp
│       │   ├── CotangentSmoothing.hpp
│       │   └── CotangentWeights.hpp
│       │
│       ├── io/
│       │   ├── OBJLoader.hpp
│       │   └── OBJExporter.hpp
│       │
│       └── math/
│           └── AABB.hpp
│
├── src/
│   ├── benchmark/
│   ├── cli/
│   ├── geometry/
│   ├── io/
│   ├── math/
│   └── main.cpp
│
├── tests/
│   ├── MeshTests.cpp
│   ├── MeshAnalysisTests.cpp
│   ├── MeshTopologyTests.cpp
│   ├── MeshSmoothingTests.cpp
│   ├── MeshQualityTests.cpp
│   ├── CotangentSmoothingTests.cpp
│   ├── CotangentWeightsTests.cpp
│   └── MeshIOTests.cpp
│
├── CMakeLists.txt
└── README.md
```

---

## Building

### Requirements

- C++20-compatible compiler.
- CMake 3.20 or newer.
- vcpkg.
- GLM.
- Catch2.
- OpenMP support.

NB: This project was developed using Visual Studio 2022. To add your compiler, add a new preset in the `CMakePresets.json` and select it when building.

### Dependencies

Dependencies will be automatically installed through vcpkg in manifest mode when running the build command from CMake. Additionnaly, if you want to install them globally, here's how:

powershell

```powershell
vcpkg install glm catch2
```

OpenMP is provided by the compiler toolchain rather than installed through vcpkg.

### Configuration

Configure the vcpkg environment variable (`$env{VCPKG_ROOT}` on windows) with your path before running the following cmake command:

```powershell
cmake --preset windows-debug
```

(or windows-release).

### Compilation

Debug:

powershell

```powershell
cmake --build build --config Debug
```

Release:

powershell

```powershell
cmake --build build --config Release
```

### Tests

Run the test suite:

powershell

```powershell
ctest --test-dir build -C Release --output-on-failure
```

---

## Command-line interface

Stereon provides a simple CLI for mesh inspection and processing.

### Mesh information

All examples use the Stanford Bunny obj which isn't provided. You can either download it or any other OBJ file.

Display geometric and topological information:

powershell

```powershell
stereon_cli info assets/bunny.obj
```

Reports include:

- Vertex and triangle counts.
- Surface area and signed volume.
- Axis-aligned bounding box.
- Boundary edges.
- Non-manifold edges.
- Connected components.

### Mesh validation

Check mesh validity:

powershell

```powershell
stereon_cli validate assets/bunny.obj
```

The validation system checks for:

- Non-finite vertex positions.
- Degenerate triangles.
- Repeated triangle indices.

### Mesh smoothing

Process a mesh and export the result:

powershell

```powershell
stereon_cli smooth `
    assets/bunny.obj `
    output/bunny_smoothed.obj `
    --method taubin `
    --iterations 20 `
    --lambda 0.5 `
    --mu -0.53
```

Available methods:

| Method | Description |
| --- | --- |
| `laplacian` | Uniform Laplacian smoothing |
| `taubin` | Alternating Laplacian smoothing |
| `cotangent` | Cotangent-weighted smoothing |

Available options:

| Option | Default | Description |
| --- | --- | --- |
| `--method` | `taubin` | Smoothing algorithm |
| `--iterations` | `10` | Number of iterations |
| `--lambda` | `0.5` | Positive smoothing factor |
| `--mu` | `-0.53` | Negative smoothing factor |
| `--no-preserve-boundary` | Disabled | Allow boundary vertices to move |

The output directory must exist before processing.

### Benchmarking

Benchmark the smoothing algorithms:

powershell

```powershell
stereon_cli benchmark assets/bunny.obj --iterations 20
```

The benchmark executes each algorithm five times and reports median execution time.

Reported metrics:

- Total execution time.
- Average time per iteration.
- Vertex-pass throughput.

OpenMP thread count can be controlled through `OMP_NUM_THREADS`:

powershell

```powershell
$env:OMP_NUM_THREADS = 1

stereon_cli benchmark assets/bunny.obj --iterations 20
```

For example, to test four threads:

powershell

```powershell
$env:OMP_NUM_THREADS = 4

stereon_cli benchmark assets/bunny.obj --iterations 20
```

---

## Algorithms and implementation details

### Uniform Laplacian

The uniform Laplacian updates each vertex using the average displacement towards its neighboring vertices:

$$
\Delta p_i =
\frac{1}{|N(i)|}
\sum_{j\in N(i)}(p_j-p_i)
$$

The vertex update is:

$$
p_i' = p_i + \lambda\Delta p_i
$$

This is a simple and computationally inexpensive smoothing method.

However, repeated Laplacian smoothing tends to shrink meshes, motivating the use of Taubin smoothing.

### Taubin smoothing

Taubin smoothing alternates between two Laplacian passes:

$$
p' = p + \lambda\Delta p
$$

$$
p'' = p' + \mu\Delta p'
$$

The positive and negative smoothing factors help counteract the volume shrinkage associated with conventional Laplacian smoothing.

### Cotangent Laplacian

The cotangent Laplacian uses geometric information from the triangles surrounding each vertex.

For an edge connecting vertices $i$ and $j$, its weight is:

$$
w_{ij} = \cot(\alpha_{ij})+\cot(\beta_{ij})
$$

The normalized displacement is:

$$
\Delta p_i =
\frac{
\sum_{j\in N(i)}w_{ij}(p_j-p_i)
}{
\sum_{j\in N(i)}w_{ij}
}
$$

This provides a geometry-dependent alternative to uniform neighbor averaging.

The implementation uses a fixed set of cotangent weights computed from the original mesh positions for the duration of a smoothing operation.

This avoids rebuilding the weighted adjacency at every iteration, at the cost of not updating the differential operator as the geometry changes.

Cotangent weights can be negative for obtuse triangles, so the normalized update is not guaranteed to be stable for arbitrary meshes or smoothing parameters.

### Compressed Sparse Row adjacency

The cotangent implementation initially used a collection of `std::unordered_map` instances to store weighted vertex adjacency.

This was convenient but introduced considerable allocation and hashing overhead.

The implementation was subsequently changed to use a CSR representation:

cpp

```cpp
std::vector<int> offsets;
std::vector<int> neighbors;
std::vector<float> weights;
```

The neighbors of a vertex occupy a contiguous range in the adjacency arrays:

cpp

```cpp
for (int j = offsets[i]; j < offsets[i + 1]; ++j) {
    const int neighbor = neighbors[j];
    const float weight = weights[j];
}
```

This provides:

- Contiguous adjacency storage.
- Fewer memory allocations.
- Better memory locality.
- Efficient sequential traversal.
- Reusable weighted adjacency across smoothing iterations.

### Parallel processing with OpenMP

Vertex updates are independent within a smoothing pass when reading from the previous vertex-position buffer.

This allows the computation to be distributed across CPU threads.

OpenMP is used to parallelize vertex-processing loops:

cpp

```cpp
#pragma omp parallel for schedule(static)
for (int i = 0; i < vertexCount; ++i) {
    // Compute the new position of vertex i.
}
```

Each thread writes to a separate position in the output buffer.

The updated positions are applied to the mesh after the parallel loop completes.

This avoids concurrent modifications to the mesh itself.

---

## Performance measurements

The Stanford Bunny mesh was used as an initial benchmark:

| Property | Value |
| --- | --- |
| Vertices | 34,817 |
| Triangles | 69,630 |
| Iterations | 5 or 20 depending on test |
| Benchmark runs | 5 |
| Measurement | Median execution time |

### Cotangent adjacency optimization

An initial implementation using per-vertex hash maps was compared against the CSR implementation.

Results with five iterations:

| Implementation | Execution time |
| --- | --- |
| Hash-map adjacency | 1,468.66 ms |
| CSR adjacency | 381.87 ms |

This corresponds to approximately **3.85× faster execution**, or a 74% reduction in measured time.

The optimization combines contiguous adjacency storage with reuse of precomputed cotangent weights.

### Initial OpenMP measurements

The following measurements were obtained using a Debug executable, with 20 iterations and five benchmark runs.

| Algorithm | Four threads | One thread |
| --- | --- | --- |
| Laplacian | 513.58 ms | 291.73 ms |
| Taubin | 1,025.53 ms | 588.00 ms |
| Cotangent | 960.29 ms | 1,158.33 ms |

These results are preliminary.

The measurements do not yet demonstrate a consistent parallel speedup. Debug-build overhead, memory bandwidth, thread scheduling, and the relatively small workload may affect the results.

A proper performance evaluation should be conducted with an optimized Release build, using identical compiler settings and controlled thread counts.

No parallel speedup is claimed at this stage.

---

## Tests

The project uses Catch2 for unit testing.

The test suite covers:

- Mesh construction and access.
- Geometry analysis.
- Topology analysis.
- Mesh validation.
- Smoothing algorithms.
- Cotangent adjacency construction.
- Mesh quality metrics.
- OBJ import/export.

Run all tests with:

powershell

```powershell
ctest --test-dir build -C Release --output-on-failure
```

---

## Current limitations

Stereon is an experimental geometry processing toolkit rather than a production-ready mesh processing library.

Current limitations include:

- Wavefront OBJ is the only supported mesh format.
- Only triangular faces are supported by the processing pipeline.
- No self-intersection detection.
- No automatic mesh repair.
- No GPU-based processing.
- Cotangent weights remain fixed during each smoothing operation.
- Cotangent smoothing does not guarantee numerical stability for arbitrary meshes.
- Parallel performance has not yet been systematically evaluated in Release mode.

These limitations are useful directions for future development.

---

## Roadmap

Potential future improvements:

- [ ]More robust cotangent Laplacian discretization.
- [ ]Improved mesh quality and topology diagnostics.
- [ ]Release-mode performance evaluation.
- [ ]Benchmark preprocessing and execution separately.
- [ ]Parallel performance scaling analysis.
- [ ]Further optimization of CSR construction.
- [ ]GPU-based geometry processing.
- [ ]Interactive mesh visualization.
- [ ]Additional geometry processing algorithms.

---

## References

A few useful references for the mathematical foundations:

- Taubin, G. (1995). _A Signal Processing Approach to Fair Surface Design_. SIGGRAPH.
- Meyer, M., Desbrun, M., Schröder, P., and Barr, A. H. (2003). _Discrete Differential-Geometry Operators for Triangulated 2-Manifolds_.
- Botsch, M., Kobbelt, L., Pauly, M., Alliez, P., and Lévy, B. (2010). _Polygon Mesh Processing_. AK Peters.

---

## License

MIT License
