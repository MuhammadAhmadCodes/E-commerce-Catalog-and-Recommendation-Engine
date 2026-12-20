#pragma once
#include <string>

namespace console {

bool inputClosed();
bool readLine(const std::string& prompt, std::string& out);
bool readInt(const std::string& prompt, int minimum, int maximum, int& out);
bool readText(const std::string& prompt, int maxLength, std::string& out);
bool confirm(const std::string& prompt);

std::string trim(const std::string& text);
std::string toUpper(std::string text);
bool parseInt(const std::string& text, int& out);
std::string padRight(const std::string& text, int width);
std::string padLeft(const std::string& text, int width);

}
