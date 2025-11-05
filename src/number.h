#pragma once

#include <iostream>
#include <string>
#include <cctype>

/**
 * Check if string is a valid number format. Only valid if:
 *  1. no more than one + or - sign (or none) appear at the beginning
 *  2. A sequence of digits follows, which may include leading zeros
 *  3. An optional decimal point may appear; if it does, there must be at least one digit on both sides of it
 */
bool isValid(const std::string& str);

// A struct to represent a double number
struct Double {
    bool positive; // true if positive, false if negative
    std::string front{}; // digits before the decimal point
    std::string back{}; // digits after the decimal point

    // Factory methods to create Double objects
    // From a single string representation
    static Double makeDouble(const std::string& dblstr);

    // From separate front and back strings
    static Double makeDouble(const std::string& front, const std::string& back);

    // Overloaded addition operator that adds two Double objects
    Double operator+(const Double& other) const;

    // Overloaded output stream operator for printing Double objects
    friend std::ostream& operator<<(std::ostream& os, const Double& d);
};
