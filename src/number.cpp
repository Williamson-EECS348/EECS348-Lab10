#include "number.h"

bool isValid(const std::string& str) {
    if (str.empty()) return false; // Empty string is not valid

    size_t index = 0; // current index in the string
    // Check for optional sign at the beginning
    if (str[index] == '+' || str[index] == '-') {
        index++; // if the first character is a sign, move to the next character
        if (index >= str.size()) return false; // Sign alone is not valid
    }

    // we need to make sure there is at least one digit before and after the decimal point if there is one
    bool hasDigitsBeforeDot = false;
    bool hasDigitsAfterDot = false;
    bool dotSeen = false;

    // loop through the rest of the string
    for (; index < str.size(); index++) {
        char ch = str[index]; // current character
        if (std::isdigit(ch)) { // if it's a digit
            if (dotSeen) { // if we have seen a dot, these digits are after the dot
                hasDigitsAfterDot = true; // mark that we have digits after the dot
            } else { // digits before the dot
                hasDigitsBeforeDot = true; // mark that we have digits before the dot
            }
        } else if (ch == '.') { // if it's a dot
            if (dotSeen) { // if we have already seen a dot
                return false; // More than one dot
            }
            dotSeen = true; // mark that we have seen a dot
        } else { // if it's neither a digit nor a dot
            return false; // Invalid character
        }
    }

    if (dotSeen) { // if there was a dot, we need digits on both sides
        return hasDigitsBeforeDot && hasDigitsAfterDot; // both sides must have digits
    } else { // if there was no dot, we just need digits before the dot
        return hasDigitsBeforeDot; // must have digits before the dot
    }
}

Double Double::makeDouble(const std::string& dblstr) {
    Double ret = {true, "0", ""}; // default to positive zero
    std::string str{dblstr}; // copy input string

    if (!std::isdigit(str[0])) { // check for sign
        ret.positive = (str[0] != '-'); // set positivity; if the first char is '-', it's negative otherwise its positive (since it could also be a random digit)
        str = str.substr(1); // remove sign from string
    }

    size_t i = str.find('.'); // find the index to the decimal point
    if (i != std::string::npos) { // if there is a decimal point
        ret.front = str.substr(0, i); // get the substring before the decimal point
        ret.back = str.substr(i + 1); // get the substring after the decimal point (i + 1 to skip the dot)
    } else { // if there is no decimal point
        ret.front = str; // the whole string is the front part
    }

    return ret; // return the constructed Double object to caller
}

Double Double::makeDouble(const std::string& front, const std::string& back) {
    // Reuse the existing makeDouble method by constructing a string representation
    // always a front, if there is a back, add the dot and back
    return makeDouble(front + (back.empty() ? "" : "." + back));
}

/**
 * @brief Adds two numbers represented as strings.
 * 
 * @param out the string to write the sum to
 * @param num1 first number string
 * @param num2 second number string
 * @param carryFromDec if there is a carry
 * @return true if there is a carry for the next addition,
 * @return false if otherwise
 */
bool add(std::string& out, const std::string& num1, const std::string& num2, bool carry = false) {
    size_t len1 = num1.size(); // length of first number
    size_t len2 = num2.size(); // length of the second number
    size_t maxLen = std::max(len1, len2); // maximum length between the two numbers; we will iterate up to this length to ensure all digits are processed

    out.clear(); // clear the output string to prepare for the sum just in case there is already something in it

    // iterate from the least significant digit to the most significant digit
    for (size_t i = 0; i < maxLen; i++) {
        // [len1 - 1 - i] gives the index of the digit from the end of num1
        int digit1 = (i < len1) ? (num1[len1 - 1 - i] - '0') : 0; // get digit from num1 or 0 if out of range
        int digit2 = (i < len2) ? (num2[len2 - 1 - i] - '0') : 0; // get digit from num2 or 0 if out of range

        // calculate sum of digits and carry
        int sum = digit1 + digit2 + (carry ? 1 : 0);
        carry = (sum >= 10); // update carry for next iteration; if sum is 10 or more, we have a carry
        // mod by 10 to get the single digit to store
        out.insert(out.begin(), (sum % 10) + '0'); // insert the resulting digit at the beginning of the output string
    }

    return carry; // return whether there is a carry for the next addition
}

/**
 * @brief Subtracts two numbers represented as strings.
 * 
 * @param out the string to write the difference to
 * @param num1 first number string
 * @param num2 second number string
 * @param borrowed if there is a borrow
 * @return true if there is a borrow for the next subtraction,
 * @return false if otherwise
 */
bool sub(std::string& out, bool num1pos, const std::string& num1, const std::string& num2, bool borrowed = false) {
    //   num1
    // - num2
    // = out
    // only used when num1.positive != num2.positive
    // the positive number is always num1
    if (!num1pos) // if num1 is negative, swap the order
        return sub(out, !num1pos, num2, num1, borrowed); // swap num1 and num2

    size_t len1 = num1.size(); // length of first number
    size_t len2 = num2.size(); // length of the second number
    size_t maxLen = std::max(len1, len2); // maximum length between the two numbers; we will iterate up to this length to ensure all digits are processed
    out.clear(); // clear the output string to prepare for the difference just in case there is already something in it

    for (size_t i = 0; i < maxLen; ++i) { // iterate from the least significant digit to the most significant digit
        // [len1 - 1 - i] gives the index of the digit from the end of num1
        int digit1 = (i < len1) ? (num1[len1 - 1 - i] - '0') : 0; // get digit from num1 or 0 if out of range
        int digit2 = (i < len2) ? (num2[len2 - 1 - i] - '0') : 0; // get digit from num2 or 0 if out of range

        if (borrowed) { // if there was a borrow from the previous digit
            if (digit1 == 0) { // if digit1 is 0, we need to borrow from the next digit
                digit1 = 9; // borrowing 1 makes it 10, minus 1 for the borrow makes it 9
                borrowed = true; // we still need to borrow for the next digit
            } else { // otherwise, just decrease digit1 by 1
                digit1 -= 1; // decrease digit1 by 1
                borrowed = false; // no more borrow needed
            }
        }

        if (digit1 < digit2) { // if digit1 is less than digit2, we need to borrow from the next digit
            digit1 += 10; // borrow 10
            borrowed = true; // set borrowed to true for the next digit
        }

        int diff = digit1 - digit2; // calculate the difference
        out.insert(out.begin(), diff + '0'); // insert the resulting digit at the beginning of the output string
    }

    return borrowed; // return whether there is a borrow for the next subtraction
}

Double Double::operator+(const Double& other) const {
    Double result{}; // result of the addition

    if (positive == other.positive) { // if both numbers have the same sign we can treat it as simple addition
        // positive + positive or negative + negative
        // find sum
        bool carry = false; // no carry for addition yet
        // we start by adding the back parts first to handle decimal places correctly then move to the front parts with any carry from the back addition
        carry = add(result.back, back, other.back, carry); // add the back parts
        carry = add(result.front, front, other.front, carry); // add the front parts with any carry from the back addition
        result.positive = positive; // the result has the same sign as the operands
        if (carry) { // if there is a carry after adding the front parts
            result.front.insert(result.front.begin(), '1'); // insert '1' at the beginning of the front part
        }
    } else { // if the numbers have different signs we need to perform subtraction
        // positive + negative or negative + positive
        // find difference
        bool borrow = false; // no borrow for subtraction yet
        borrow = sub(result.back, positive, back, other.back, borrow); // subtract the back parts
        borrow = sub(result.front, positive, front, other.front, borrow); // subtract the front parts with any borrow from the back subtraction
        // determine the sign of the result based on which number is larger
        if (front == other.front) { // if the front parts are equal, compare the
            if (back == other.back) { // if the back parts are also equal
                result.positive = true; // the result is zero, which is positive
            } else { // if the back parts are not equal
                result.positive = (back > other.back) == positive; // the sign of the result depends on which back part is larger
            }
        } else { // if the front parts are not equal
            result.positive = (front > other.front) == positive; // the sign of the result depends on which front part is larger
        }
    }

    return result; // return the result of the addition to the caller
}

std::ostream& operator<<(std::ostream& os, const Double& d) {
    if (!d.positive) // if the number is negative
        os << '-'; // print the negative sign

    os << d.front; // always print the front part
    if (!d.back.empty()) // if there is a back part
        os << '.' << d.back; // print the decimal point and back part

    return os; // return the output stream
}