#include "model.h"

#include <cctype>

bool isValidRegNumber(const std::string& s) {
    // Ожидаемый формат: "MM-NNNNNN" — ровно 9 символов.
    if (s.size() != 9)
        return false;
    for (int i = 0; i < 2; ++i)
        if (!std::isdigit(static_cast<unsigned char>(s[i])))
            return false;
    if (s[2] != '-')
        return false;
    for (int i = 3; i < 9; ++i)
        if (!std::isdigit(static_cast<unsigned char>(s[i])))
            return false;
    return true;
}

bool isValidDoctorFio(const std::string& s) {
    // Непустая строка не длиннее 25 символов (требование 9.4.4).
    return !s.empty() && s.size() <= 25;
}
