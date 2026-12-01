# Stereon — README and project presentation

Absolutely. Before adding more algorithms, documenting Stereon properly is a good move. A well-presented repository makes a significant difference when a recruiter or graphics engineer evaluates your work.

One important observation about your benchmarks first: your four-thread run was slower than your one-thread run for Laplacian and Taubin. That's not necessarily evidence that OpenMP is ineffective. You're using a Debug executable, and parallel overhead, compiler optimizations, and memory access patterns can all affect the result.

We'll document the benchmark environment accurately rather than claim a speedup we haven't demonstrated.

I'd position Stereon as a C++20 mesh geometry processing toolkit, with an emphasis on numerical methods, topology, and performance engineering.

Below is a complete README you can put at the root of your repository.

Écriture

# Stereon

**A lightweight C++20 geometry processing toolkit for triangular meshes.**

Stereon is a small geometry processing project focused on mesh analysis, topology, numerical smoothing algorithms, and performance optimization.

Built with C++20, GLM and OpenMP, it provides a command-line interface for inspecting, validating, analyzing, and processing 3D meshes in Wavefront OBJ format.

The project explores fundamental concepts used in computer graphics and computational geometry, including discrete differential geometry, sparse adjacency representations, numerical methods, and parallel computation.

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

The cotangent implementation uses a compressed sparse row (CSR) representation to store weighted vertex adjacency efficiently. Weights are precomputed once per smoothing operation and reused across iterations.

Boundary preservation is supported by all smoothing methods.

### Performance

- C++20 implementation.
- OpenMP parallelization of independent vertex-update loops.
- CSR-based weighted adjacency storage.
- Repeated benchmark measurements using median execution time.
- Vertex-pass throughput reporting.

---

## Technologies

| Technology | Purpose |
| --- | --- |
| C++20 | Core implementation |
| CMake | Build system |
| GLM | Vector and mathematical operations |
| OpenMP | Multithreaded computation |
| Catch2 | Unit testing |
| vcpkg | Dependency management |

---

## Project structure

text

```text
stereon/
├── assets/
│   └── bunny.obj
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

### Dependencies

Install the dependencies through vcpkg:

powershell

```powershell
vcpkg install glm catch2
```

OpenMP is provided by the compiler toolchain rather than installed through vcpkg.

### Configuration

Configure the project using your vcpkg toolchain file:

powershell

```powershell
cmake -B build `
    -DCMAKE_TOOLCHAIN_FILE="C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake"
```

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

- Wavefront OBJ is the supported mesh format.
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

\[Add your chosen license here.\]

## Images I'd add to the repository

I strongly recommend adding visuals. Geometry-processing projects are inherently visual, and a recruiter should be able to understand what Stereon does without reading the entire README.

I'd aim for four images, stored in `docs/images/`.

### 1. Main project showcase

What is a Mesh? — PyVista 0.47.0 documentation

Computer Graphics: Triangle Meshes

Roblox to Present 3D Motion and Rendering Research at SIGGRAPH 2023 | Roblox

This should be the first image in the README.

Create a side-by-side comparison:

- Original Stanford Bunny.
- Smoothed Stanford Bunny.
- Optionally show the wireframe on one of them.

Use Blender to render it with a neutral background and good lighting.

Suggested filename: `bunny_showcase.png`

### 2. Smoothing algorithm comparison

CENG 789 – Digital Geometry Processing - online presentation

PPT - Geometric Modeling using Polygonal Meshes Lecture 2: Mesh data structures PowerPoint Presentation - ID:4294889

HC laplacian filter · Issue #510 · cnr-isti-vclab/meshlab · GitHub

Show the same mesh processed with:

- Original geometry.
- Uniform Laplacian.
- Taubin.
- Cotangent.

Use identical camera angles and lighting. This is particularly valuable because it demonstrates that the algorithms produce different geometric results.

Suggested filename: `smoothing_comparison.png`

### 3\. Topology visualization

polydata surface border as polyline - Support - VTK

[discourse.vtk.org](<https://discourse.vtk.org/t/polydata-surface-border-as-polyline/5451?utm_source=chatgpt.com>)

Create a visualization showing:

- Triangle wireframe.
- Boundary edges in red.
- Non-manifold edges in another color, if you have a suitable test mesh.

This communicates that Stereon does more than just move vertices around.

Suggested filename: `mesh_topology.png`

### 4\. Benchmark visualization

Use your actual benchmark results to generate a chart.

Cotangent smoothing optimization

Stanford Bunny, 5 iterations, Debug build. Lower is better.

Développer le graphique

|  | Execution time |
| --- | --- |
| Hash maps | 1,5 k ms |
| CSR | 381,9 ms |

Suggested filename: `cotangent_benchmark.png`

This is probably the most important technical image because it demonstrates an actual engineering improvement.

## My recommended README layout

I'd arrange the visuals like this:

1. Project title and short description.
2. Main project showcase.
3. Features.
4. Smoothing algorithm comparison.
5. Build instructions.
6. CLI usage.
7. Implementation details.
8. Topology visualization.
9. Benchmark chart and measurements.
10. Roadmap and references.

Don't overload the README with images. Four well-produced images are better than fifteen mediocre screenshots.

One final suggestion: make a short GIF showing the Bunny being processed by Stereon and the resulting OBJ being loaded into Blender. That would make an excellent opening visual for a geometry-processing portfolio project.

And before publishing the performance section, rerun the benchmarks in Release mode. The Debug measurements are useful development data, but Release measurements will be much more meaningful to a graphics engineering recruiter.