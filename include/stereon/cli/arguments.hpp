
#ifndef ARGUMENTS_HPP
#define ARGUMENTS_HPP

#include <stereon/geometry/mesh_smoothing.hpp>

#include <string>

namespace stereon {

/**
 * @brief Stores the command-line arguments for a mesh smoothing operation.
 *
 * Contains the input and output file paths, the selected smoothing
 * algorithm, and the configuration parameters used by the algorithm.
 */
struct SmoothArguments {
    /// @brief Path to the input mesh file.
    std::string inputFile;

    /// @brief Path to the output mesh file.
    std::string outputFile;

    /// @brief Name of the smoothing algorithm to use.
    ///
    /// Defaults to "taubin".
    std::string method = "taubin";

    /// @brief Configuration parameters for the smoothing algorithm.
    SmoothingSettings settings;
};

/**
 * @brief Parses command-line arguments for a mesh smoothing operation.
 *
 * Extracts the input and output file paths, smoothing method,
 * and optional smoothing parameters from the command line.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array containing the command-line argument strings.
 *
 * @return SmoothArguments structure containing the parsed arguments
 *         and smoothing configuration.
 *
 * @throws std::invalid_argument If required arguments are missing,
 *         an unknown option is provided, or an invalid smoothing
 *         method is specified.
 */
SmoothArguments parseSmoothArguments(int argc, char* argv[]);

}

#endif // ARGUMENTS_HPP
