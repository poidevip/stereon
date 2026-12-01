#include <stereon/cli/Arguments.hpp>

#include <stereon/benchmark/mesh_benchmark.hpp>

#include <stereon/geometry/Mesh_Analysis.hpp>
#include <stereon/geometry/Mesh_Smoothing.hpp>
#include <stereon/geometry/Mesh_Topology.hpp>
#include <stereon/geometry/Mesh_Validation.hpp>
#include <stereon/geometry/cotangent_smoothing.hpp>
#include <stereon/geometry/mesh_quality.hpp>

#include <stereon/io/OBJ_Loader.hpp>
#include <stereon/io/OBJ_Exporter.hpp>

#include <chrono>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace stereon;

static void printUsage() {
    std::cout
        << "Stereon - Geometry Processing Toolkit\n\n"
        << "Usage:\n"
        << "  stereon_cli info <input.obj>\n"
        << "  stereon_cli validate <input.obj>\n"
        << "  stereon_cli smooth <input.obj> <output.obj> [options]\n\n"
        << "Options:\n"
        << "  --method <taubin|laplacian|cotangent>\n"
        << "  --iterations <count>\n"
        << "  --lambda <value>\n"
        << "  --mu <value>\n"
        << "  --no-preserve-boundary\n"
        << "  stereon_cli benchmark <input.obj> --iterations <count>\n";
}

static void printAnalysis(const Mesh& mesh) {
    const auto analysis = analyzeMesh(mesh);
    const MeshTopology topology(mesh);

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "\nGeometry\n"
              << "--------\n";

    std::cout << "Vertices:       " << mesh.getVertexCount() << '\n';
    std::cout << "Triangles:      " << mesh.getTriangleCount() << '\n';
    std::cout << "Surface area:   " << analysis.surfaceArea << '\n';
    std::cout << "Signed volume:  " << analysis.signedVolume << '\n';

    if (analysis.bounds.isValid()) {
        const auto& min = analysis.bounds.getMin();
        const auto& max = analysis.bounds.getMax();

        std::cout << "Bounds min:     "
                  << min.x << ", " << min.y << ", " << min.z << '\n';

        std::cout << "Bounds max:     "
                  << max.x << ", " << max.y << ", " << max.z << '\n';
    }

    std::cout << "\nTopology\n"
              << "--------\n";

    std::cout << "Boundary edges:     "
              << topology.getBoundaryEdgeCount() << '\n';

    std::cout << "Non-manifold edges: "
              << topology.getNonManifoldEdgeCount() << '\n';

    std::cout << "Components:         "
              << topology.getConnectedComponentCount() << '\n';
}

static int runInfo(const std::string& filepath) {
    const Mesh mesh = OBJLoader::load(filepath);

    printAnalysis(mesh);

    return 0;
}

static int runValidation(const std::string& filepath) {
    const Mesh mesh = OBJLoader::load(filepath);

    const auto report = validateMesh(mesh);

    std::cout << "\nValidation report\n"
              << "-----------------\n";

    std::cout << "Non-finite vertices:      "
              << report.nonFiniteVertices << '\n';

    std::cout << "Degenerate triangles:     "
              << report.degenerateTriangles << '\n';

    std::cout << "Repeated-index triangles: "
              << report.repeatedIndexTriangles << '\n';

    std::cout << "\nResult: "
              << (report.isValid() ? "VALID" : "INVALID")
              << '\n';

    return report.isValid() ? 0 : 2;
}

static int runSmooth(const SmoothArguments& args) {
    namespace fs = std::filesystem;

    // Avoid accidentally overwriting the input.
    if (fs::absolute(args.inputFile).lexically_normal() ==
        fs::absolute(args.outputFile).lexically_normal()) {
        throw std::invalid_argument(
            "Input and output files must be different"
        );
    }

    Mesh mesh = OBJLoader::load(args.inputFile);

    // Refuse to process invalid geometry.
    const auto validation = validateMesh(mesh);

    if (!validation.isValid()) {
        throw std::runtime_error(
            "Input mesh is invalid. Run the validate command for details."
        );
    }

    std::cout << "Input mesh:\n";
    printAnalysis(mesh);

    const auto before = analyzeMesh(mesh);

    // Build topology once; connectivity doesn't change during smoothing.
    const MeshTopology topology(mesh);

    const auto start = std::chrono::steady_clock::now();

    if (args.method == "taubin") {
        taubinSmooth(mesh, topology, args.settings);
    }
    else if (args.method == "laplacian") {
        laplacianSmooth(mesh, topology, args.settings);
    }
    else if (args.method == "cotangent") {
        cotangentSmooth(mesh, topology, args.settings);
    }

    const auto end = std::chrono::steady_clock::now();

    const auto elapsed =
        std::chrono::duration<double, std::milli>(end - start).count();

    const auto after = analyzeMesh(mesh);

    const auto qualityBefore = analyzeMeshQuality(
        OBJLoader::load(args.inputFile)
    );

    const auto qualityAfter = analyzeMeshQuality(mesh);

    OBJExporter::save(mesh, args.outputFile);

    std::cout << "\nProcessing\n"
              << "----------\n";

    std::cout << "Method:      " << args.method << '\n';
    std::cout << "Iterations:  " << args.settings.iterations << '\n';
    std::cout << "Time:        " << elapsed << " ms\n";

    std::cout << "\nComparison\n"
              << "----------\n";

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "Surface area: "
              << before.surfaceArea << " -> "
              << after.surfaceArea << '\n';

    std::cout << "Signed volume: "
              << before.signedVolume << " -> "
              << after.signedVolume << '\n';

    std::cout << "\nMesh quality\n"
              << "------------\n";

    std::cout << "Average aspect ratio: "
              << qualityBefore.averageAspectRatio << " -> "
              << qualityAfter.averageAspectRatio << '\n';

    std::cout << "Maximum aspect ratio: "
              << qualityBefore.maxAspectRatio << " -> "
              << qualityAfter.maxAspectRatio << '\n';

    std::cout << "Minimum angle: "
              << qualityBefore.minAngle << " -> "
             << qualityAfter.minAngle << " degrees\n";

    std::cout << "Maximum angle: "
              << qualityBefore.maxAngle << " -> "
              << qualityAfter.maxAngle << " degrees\n";

    std::cout << "\nOutput written to: "
              << args.outputFile << '\n';

    return 0;
}

static int runBenchmark(
    const std::string& filepath,
    int iterations
) {
    Mesh mesh = OBJLoader::load(filepath);

    const auto validation = validateMesh(mesh);

    if (!validation.isValid()) {
        throw std::runtime_error("Cannot benchmark invalid mesh");
    }

    SmoothingSettings settings;
    settings.iterations = iterations;

    const auto results = benchmarkSmoothing(mesh, settings);

    std::cout << "\nBenchmark results\n"
              << "-----------------\n";

    std::cout << "Vertices:   " << mesh.getVertexCount() << '\n';
    std::cout << "Triangles:  " << mesh.getTriangleCount() << '\n';
    std::cout << "Iterations: " << iterations << '\n';
    std::cout << "Runs:       5 (median)\n\n";

    std::cout << std::left
              << std::setw(15) << "Algorithm"
              << std::right
              << std::setw(15) << "Total (ms)"
              << std::setw(18) << "Per iteration"
              << std::setw(22) << "Vertex-passes/s"
              << '\n';

    std::cout << std::string(70, '-') << '\n';

    for (const auto& result : results) {
        std::cout << std::left
                  << std::setw(15) << result.algorithm
                  << std::right
                  << std::setw(15) << std::fixed
                  << std::setprecision(3)
                  << result.totalTimeMs
                  << std::setw(18)
                  << result.averageIterationTimeMs
                  << std::setw(22)
                  << std::setprecision(0)
                  << result.verticesPerSecond
                  << '\n';
    }

    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }

    const std::string command = argv[1];

    try {
        if (command == "info" && argc == 3) {
            return runInfo(argv[2]);
        }

        if (command == "validate" && argc == 3) {
            return runValidation(argv[2]);
        }

        if (command == "smooth" && argc >= 4) {
            const auto args = parseSmoothArguments(argc, argv);
            return runSmooth(args);
        }

        if (command == "benchmark" && argc >= 3) {
            int iterations = 20;

            for (int i = 3; i < argc; ++i) {
                const std::string option = argv[i];

                if (option == "--iterations" && i + 1 < argc) {
                    iterations = std::stoi(argv[++i]);
                }
                else {
                    throw std::invalid_argument(
                        "Unknown benchmark option: " + option
                    );
                }
            }

            if (iterations < 0) {
                throw std::invalid_argument(
                    "Iterations cannot be negative"
                );
            }

            return runBenchmark(argv[2], iterations);
        }

        printUsage();
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "\nError: " << e.what() << '\n';
        return 1;
    }
}