// Console.cpp
// Implementation of the input validation helpers declared in Console.h.

#include "../include/Console.h"
#include <iostream>

namespace console {

// Set when getline fails, which means the input has ended.
static bool closed = false;

bool inputClosed() {
    return closed;
}

std::string trim(const std::string& text) {
    std::size_t start = text.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    std::size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

std::string toUpper(std::string text) {
    for (char& c : text) {
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    }
    return text;
}

// Accepts only digits (no sign, no spaces, no letters) and rejects values that do not fit in an int.
// The value is accumulated in a long long so it cannot overflow before the check.
bool parseInt(const std::string& text, int& out) {
    if (text.empty() || text.size() > 10) return false;
    long long value = 0;
    for (char c : text) {
        if (c < '0' || c > '9') return false;
        value = value * 10 + (c - '0');
    }
    if (value > 2147483647LL) return false;
    out = static_cast<int>(value);
    return true;
}

std::string padRight(const std::string& text, int width) {
    if (static_cast<int>(text.size()) >= width) return text.substr(0, width - 1) + " ";
    return text + std::string(width - text.size(), ' ');
}

std::string padLeft(const std::string& text, int width) {
    if (static_cast<int>(text.size()) >= width) return text;
    return std::string(width - text.size(), ' ') + text;
}

bool readLine(const std::string& prompt, std::string& out) {
    if (closed) return false;
    std::cout << prompt << std::flush;
    if (!std::getline(std::cin, out)) {
        closed = true;
        std::cout << "\n";
        return false;
    }
    out = trim(out);
    return true;
}

// Keeps asking until the input is a valid number in range. Empty input cancels.
bool readInt(const std::string& prompt, int minimum, int maximum, int& out) {
    std::string line;
    while (readLine(prompt, line)) {
        if (line.empty()) {
            std::cout << "  Empty input, cancelled.\n";
            return false;
        }
        int value = 0;
        if (parseInt(line, value) && value >= minimum && value <= maximum) {
            out = value;
            return true;
        }
        std::cout << "  Invalid. Enter a whole number from " << minimum << " to " << maximum
                  << " (or press Enter to cancel).\n";
    }
    return false;
}

// Rejects empty text, text that is too long, control characters and the '|' separator.
bool readText(const std::string& prompt, int maxLength, std::string& out) {
    std::string line;
    while (readLine(prompt, line)) {
        if (line.empty()) {
            std::cout << "  Empty input, cancelled.\n";
            return false;
        }
        bool valid = static_cast<int>(line.size()) <= maxLength;
        for (char c : line) {
            if (c == '|' || static_cast<unsigned char>(c) < 32) valid = false;
        }
        if (valid) {
            out = line;
            return true;
        }
        std::cout << "  Invalid. Use at most " << maxLength << " characters and no '|'.\n";
    }
    return false;
}

bool confirm(const std::string& prompt) {
    std::string line;
    if (!readLine(prompt + " (y/n): ", line)) return false;
    return line == "y" || line == "Y";
}

}
