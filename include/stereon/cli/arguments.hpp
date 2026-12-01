#ifndef ARGUMENTS_HPP
#define ARGUMENTS_HPP

#include <stereon/geometry/mesh_smoothing.hpp>

#include <string>

namespace stereon {

struct SmoothArguments {
    std::string inputFile;
    std::string outputFile;

    std::string method = "taubin";

    SmoothingSettings settings;
};

SmoothArguments parseSmoothArguments(int argc, char* argv[]);

}

#endif // ARGUMENTS_HPP