#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <algorithm>

// A simple struct to hold a pair of strings
struct Line {
    std::string first;
    std::string second;
};


// A class to read lines from a file
class Reader {
public:
    // Constructor that opens the file
    Reader(const std::string& filename) : file(filename) {}

    // Destructor that closes the file
    ~Reader() {
        if (file.is_open()) // if the file is open
            file.close(); // close it
    }

    // Method to read a line from the file; needs to be called continuously until canRead() returns false to read all lines
    Line read() {
        // Check if the file is open
        if (!file.is_open()) {
            throw std::runtime_error("ERROR: file not open");
            return {};
        }
        std::string first{},
                    second{};

        std::string line{};
        std::getline(file, line); // read the line

        std::istringstream ss(line); // convert line to stream
        ss >> first >> second; // read two strings from the stream; this auto handles spaces

        return {first, second}; // return the two strings as a Line struct
    }

    // Method to check if there are more lines to read
    bool canRead() { return file.is_open() && !file.eof(); }

private:
    std::ifstream file; // file object; member variable so it stays open while the Reader object exists
};