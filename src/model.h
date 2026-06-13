#pragma once

#include <string>

// --- Основные структуры данных ---

// Больной. Первичный ключ — регистрационный номер формата "MM-NNNNNN",
// где MM — номер участка (2 цифры), NNNNNN — порядковый номер (6 цифр).
struct Patient {
    std::string regNumber;  // ключ "MM-NNNNNN"
    std::string fio;        // ФИО больного
    int birthYear{};        // год рождения
    std::string address;    // адрес
    std::string workplace;  // место работы (учёбы)
};

// Врач. Первичный ключ — ФИО врача (до 25 символов, фамилия + инициалы).
struct Doctor {
    std::string fio;       // ключ "Фамилия И.О."
    std::string position;  // должность
    int cabinet{};         // номер кабинета
    std::string schedule;  // график приёма
};

// Направление к врачу (запись «выдача/возврат направления»).
// Связывает больного и врача. Первичный ключ списка — ФИО врача.
struct Referral {
    std::string regNumber;  // регистрационный номер больного
    std::string doctorFio;  // ФИО врача
    std::string date;       // дата направления
    std::string time;       // время направления
};

// --- Проверка форматов ключей ---

// Регистрационный номер больного: "MM-NNNNNN" (2 цифры, дефис, 6 цифр).
bool isValidRegNumber(const std::string& s);

// ФИО врача: непустая строка длиной не более 25 символов.
bool isValidDoctorFio(const std::string& s);
