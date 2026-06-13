#pragma once

#include <string>

// true, если pattern встречается в text как подстрока.
// Пустой образец считается найденным в любом тексте.
bool directSearch(const std::string& text, const std::string& pattern);
