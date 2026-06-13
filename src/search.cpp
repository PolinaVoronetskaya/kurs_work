#include "search.h"

bool directSearch(const std::string& text, const std::string& pattern) {
    const int n = static_cast<int>(text.size());
    const int m = static_cast<int>(pattern.size());

    if (m == 0)
        return true;  // пустой образец всегда найден
    if (m > n)
        return false;

    // Перебираем все возможные позиции начала образца в тексте.
    for (int i = 0; i <= n - m; ++i) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j])  // прямое посимвольное сравнение
            ++j;
        if (j == m)
            return true;  // образец полностью совпал
    }
    return false;
}
