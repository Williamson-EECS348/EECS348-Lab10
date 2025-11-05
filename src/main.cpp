#include <iostream>

#include "reader.h"
#include "number.h"

/**
 * 1. read values
 *      formatted like:
 *          (+|-|)[num1] (+|-|)[num2]
 *
 * 2. Validate num1 and num2
 *
 * 3. Sum values
 */
int main() {
    Reader r{"file.txt"}; // open the file for reading
    while (r.canRead()) { // while there are more lines to read
        Line l = r.read(); // read a line

        // validate numbers
        if (!isValid(l.first) || !isValid(l.second)) {
            // if not valid, print error and continue to next line
            std::cerr << "ERROR: invalid number format: " << l.first << " " << l.second << std::endl;
            continue;
        }

        auto num1 = Double::makeDouble(l.first); // create Double object from first string
        auto num2 = Double::makeDouble(l.second); // create Double object from second string
        // print the sum
        std::cout << num1 << " + " << num2 << " = " << (num1 + num2) << '\n';
    }
}