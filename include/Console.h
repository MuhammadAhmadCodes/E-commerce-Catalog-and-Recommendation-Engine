// Console.h
// Safe console input and text formatting helpers. No function here can crash on bad input.

#pragma once
#include <string>

namespace console {

// True once standard input has ended, so menu loops can stop instead of looping forever.
bool inputClosed();
// Prints the prompt and reads one trimmed line. Returns false at end of input.
bool readLine(const std::string& prompt, std::string& out);
// Asks until the user enters a whole number in range. Empty input cancels (returns false).
bool readInt(const std::string& prompt, int minimum, int maximum, int& out);
// Reads non-empty text of limited length that contains no '|' (the file separator).
bool readText(const std::string& prompt, int maxLength, std::string& out);
// Asks a yes/no question. Only y or Y counts as yes.
bool confirm(const std::string& prompt);

// Removes spaces and line endings from both ends.
std::string trim(const std::string& text);
// Upper-cases letters (SKUs are stored upper case, so lookups are not case sensitive).
std::string toUpper(std::string text);
// Strict parser: digits only, must fit in an int. Never throws.
bool parseInt(const std::string& text, int& out);
// Pads or cuts text to a fixed width so table columns line up.
std::string padRight(const std::string& text, int width);
std::string padLeft(const std::string& text, int width);

}
