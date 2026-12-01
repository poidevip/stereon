#include "stereon/cli/Arguments.hpp"

#include <stdexcept>
#include <string>

namespace stereon {

static std::string getValue(
    int& index,
    int argc,
    char* argv[]
) {
    if (index + 1 >= argc) {
        throw std::invalid_argument(
            "Missing value for argument: " + std::string(argv[index])
        );
    }

    return argv[++index];
}

SmoothArguments parseSmoothArguments(int argc, char* argv[]) {
    if (argc < 4) {
        throw std::invalid_argument("Missing input or output file");
    }

    SmoothArguments args;

    args.inputFile = argv[2];
    args.outputFile = argv[3];

    for (int i = 4; i < argc; ++i) {
        const std::string option = argv[i];

        if (option == "--method") {
            args.method = getValue(i, argc, argv);
        }
        else if (option == "--iterations") {
            args.settings.iterations =
                std::stoi(getValue(i, argc, argv));
        }
        else if (option == "--lambda") {
            args.settings.lambda =
                std::stof(getValue(i, argc, argv));
        }
        else if (option == "--mu") {
            args.settings.mu =
                std::stof(getValue(i, argc, argv));
        }
        else if (option == "--no-preserve-boundary") {
            args.settings.preserveBoundary = false;
        }
        else {
            throw std::invalid_argument(
                "Unknown option: " + option
            );
        }
    }

    if (
        args.method != "taubin"
        && args.method != "laplacian"
        && args.method != "cotangent"
    ) {
    throw std::invalid_argument(
        "Method must be 'taubin', 'laplacian' or 'cotangent'"
    );
}

    return args;
}

}
