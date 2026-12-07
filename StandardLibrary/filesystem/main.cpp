#include <filesystem>
#include <fstream>
#include <iostream>

// This namespace statement allows us to write "fs::..." instead of "std::filesystem::..."
namespace fs = std::filesystem;

int main() {
    // Relative paths start at the program's working directory. CMake copies
    // the data folder into the build directory so we can run from there too.
    const fs::path directory {"data"};
    if (!fs::is_directory(directory)) {
        std::cerr << "Could not find the data directory. Run from the source or build directory.\n";
        return 1;
    }

    // A directory_iterator visits the immediate entries in a directory.
    // The order is unspecified, and it does not descend into subdirectories.
    std::cout << "Entries in " << directory << '\n';
    for (const fs::directory_entry& entry : fs::directory_iterator(directory)) {
        // A path object represents the path to a file in the filesystem.
        const fs::path& path {entry.path()};
        // Path objects have helper methods to retrieve the name of the file, and
        // various other attributes.
        std::cout << "  " << path.filename();

        // Check for a regular file before asking for its size in bytes.
        if (fs::is_regular_file(path)) {
            // A regular file is not a symlink, a shell, or various other OS tricks.
            // It's just a regular old file.

            std::cout << "  extension " << path.extension()
                      << "  size " << fs::file_size(path) << " bytes";
        }
        std::cout << '\n';
    }

    // The / operator can join two paths together.
    const fs::path subdirectory {"more"};
    const fs::path searchPath {directory / subdirectory};
    std::cout << "Searching " << searchPath << " for .txt files:" << std::endl;
    for (const fs::directory_entry& entry : fs::directory_iterator(searchPath)) {
        const fs::path& path {entry.path()};
        if (path.extension() == ".txt") {
            std::cout << "  " << path.filename() << std::endl;
        }
    }


    const fs::path filename {"numbers.txt"};
    const fs::path numbersPath {directory / subdirectory / filename};

    // An ifstream accepts a path directly and opens in text mode by default.
    std::ifstream input {numbersPath};
    if (!input) {
        std::cerr << "Could not open " << numbersPath << '\n';
        return 1;
    }

    std::cout << "\nIntegers from " << numbersPath << '\n';
    int value {};
    // >> skips whitespace. The loop ends when it cannot extract another int.
    while (input >> value) {
        std::cout << "  " << value << '\n';
    }
}
