#include "menu.h"

#include <iostream>
#include <string>
#include <utility>

#include "clinic.h"
#include "model.h"

namespace {

// --- Вспомогательные функции ввода -----------------------------------------

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string s;
        std::getline(std::cin, s);
        try {
            return std::stoi(s);
        } catch (...) {
            std::cout << "  Ошибка: введите целое число.\n";
        }
    }
}

void pause() {
    std::cout << "\n[Enter — продолжить] ";
    std::string dummy;
    std::getline(std::cin, dummy);
}

// --- Вывод сущностей -------------------------------------------------------

void printPatient(const Patient& p) {
    std::cout
        << "  Рег.номер: " << p.regNumber << "\n"
        << "  ФИО:       " << p.fio << "\n"
        << "  Год рожд.: " << p.birthYear << "\n"
        << "  Адрес:     " << p.address << "\n"
        << "  Работа:    " << p.workplace << "\n";
}

void printDoctor(const Doctor& d) {
    std::cout << "  ФИО врача: " << d.fio << "\n"
              << "  Должность: " << d.position << "\n"
              << "  Кабинет:   " << d.cabinet << "\n"
              << "  График:    " << d.schedule << "\n";
}

void printReferral(const Referral& r) {
    std::cout << "  [" << r.doctorFio << "] <- больной " << r.regNumber << ", " << r.date << " "
              << r.time << "\n";
}

// =========================== Операции с больными ===========================

void registerPatient(Clinic& c) {
    Patient p;
    p.regNumber = readLine("Рег.номер (MM-NNNNNN): ");
    if (!isValidRegNumber(p.regNumber)) {
        std::cout << "  Ошибка: неверный формат рег.номера.\n";
        return;
    }
    p.fio       = readLine("ФИО: ");
    p.birthYear = readInt("Год рождения: ");
    p.address   = readLine("Адрес: ");
    p.workplace = readLine("Место работы/учёбы: ");

    if (c.registerPatient(p))
        std::cout << "  Больной зарегистрирован.\n";
    else
        std::cout << "  Ошибка: больной с таким рег.номером уже есть "
                     "(или таблица переполнена).\n";
}

void deletePatient(Clinic& c) {
    std::string reg = readLine("Рег.номер удаляемого больного: ");
    int removed     = 0;
    if (c.deletePatient(reg, removed)) {
        std::cout << "  Больной удалён.";
        if (removed > 0)
            std::cout << " Снято направлений: " << removed << ".";
        std::cout << "\n";
    } else {
        std::cout << "  Больной не найден.\n";
    }
}

void viewPatients(const Clinic& c) {
    if (c.patients().empty()) {
        std::cout << "  Больных нет.\n";
        return;
    }
    std::cout << "  Зарегистрированные больные:\n";
    for (const Patient& p : c.patients().items()) {
        std::cout << "   - " << p.regNumber << "  " << p.fio << "  (" << p.birthYear << ")\n";
    }
}

void findPatientByReg(const Clinic& c) {
    std::string reg = readLine("Рег.номер: ");
    std::vector<std::string> docFios;
    const Patient* p = c.findPatient(reg, docFios);
    if (!p) {
        std::cout << "  Больной не найден.\n";
        return;
    }
    printPatient(*p);
    if (docFios.empty()) {
        std::cout << "  Направлений к врачам нет.\n";
    } else {
        std::cout << "  Направления к врачам:\n";
        for (const auto& f : docFios)
            std::cout << "   - " << f << "\n";
    }
}

void findPatientByFio(const Clinic& c) {
    std::string fio = readLine("ФИО больного: ");
    auto found      = c.findPatientsByFio(fio);
    if (found.empty()) {
        std::cout << "  Больные не найдены.\n";
        return;
    }
    std::cout << "  Найдено: " << found.size() << "\n";
    for (const auto& p : found)
        std::cout << "   - " << p.regNumber << "  " << p.fio << "\n";
}

// =========================== Операции с врачами =============================

void addDoctor(Clinic& c) {
    Doctor d;
    d.fio = readLine("ФИО врача (до 25 симв.): ");
    if (!isValidDoctorFio(d.fio)) {
        std::cout << "  Ошибка: ФИО пустое или длиннее 25 символов.\n";
        return;
    }
    d.position = readLine("Должность: ");
    d.cabinet  = readInt("Номер кабинета: ");
    d.schedule = readLine("График приёма: ");

    if (c.addDoctor(d))
        std::cout << "  Врач добавлен.\n";
    else
        std::cout << "  Ошибка: врач с таким ФИО уже есть.\n";
}

void deleteDoctor(Clinic& c) {
    std::string fio = readLine("ФИО удаляемого врача: ");
    int removed     = 0;
    if (c.deleteDoctor(fio, removed)) {
        std::cout << "  Врач удалён.";
        if (removed > 0)
            std::cout << " Снято направлений: " << removed << ".";
        std::cout << "\n";
    } else {
        std::cout << "  Врач не найден.\n";
    }
}

void viewDoctors(const Clinic& c) {
    if (c.doctors().empty()) {
        std::cout << "  Врачей нет.\n";
        return;
    }
    std::cout << "  Врачи (симметричный обход — по возрастанию ФИО):\n";
    for (const Doctor& d : c.doctors().inorder()) {
        std::cout << "   - " << d.fio << "  | " << d.position << "  | каб. " << d.cabinet << "\n";
    }
}

void findDoctorByFio(const Clinic& c) {
    std::string fio = readLine("ФИО врача: ");
    std::vector<std::pair<std::string, std::string>> refs;
    const Doctor* d = c.findDoctor(fio, refs);
    if (!d) {
        std::cout << "  Врач не найден.\n";
        return;
    }
    printDoctor(*d);
    if (refs.empty()) {
        std::cout << "  Направленных больных нет.\n";
    } else {
        std::cout << "  Направленные больные:\n";
        for (const auto& pr : refs)
            std::cout << "   - " << pr.first << "  (" << pr.second << ")\n";
    }
}

void findDoctorByPosition(const Clinic& c) {
    std::string frag = readLine("Фрагмент должности: ");
    auto found       = c.findDoctorsByPositionFragment(frag);
    if (found.empty()) {
        std::cout << "  Врачи не найдены.\n";
        return;
    }
    std::cout << "  Найдено: " << found.size() << "\n";
    for (const auto& d : found)
        std::cout << "   - " << d.fio << "  | " << d.position << "  | каб. " << d.cabinet << "  | "
                  << d.schedule << "\n";
}

// =========================== Направления ===================================

void issueReferral(Clinic& c) {
    Referral r;
    r.regNumber = readLine("Рег.номер больного: ");
    r.doctorFio = readLine("ФИО врача: ");
    r.date      = readLine("Дата направления: ");
    r.time      = readLine("Время направления: ");

    switch (c.issueReferral(r)) {
        case ReferralResult::Ok:
            std::cout << "  Направление выдано.\n";
            break;
        case ReferralResult::PatientNotFound:
            std::cout << "  Ошибка: больной не найден.\n";
            break;
        case ReferralResult::DoctorNotFound:
            std::cout << "  Ошибка: врач не найден.\n";
            break;
        case ReferralResult::DuplicateSlot:
            std::cout << "  Ошибка: к этому врачу уже есть направление "
                         "на эту дату и время (правило 9.4.12).\n";
            break;
    }
}

void returnReferral(Clinic& c) {
    Referral r;
    r.regNumber = readLine("Рег.номер больного: ");
    r.doctorFio = readLine("ФИО врача: ");
    r.date      = readLine("Дата направления: ");
    r.time      = readLine("Время направления: ");

    if (c.returnReferral(r))
        std::cout << "  Направление возвращено (удалено).\n";
    else
        std::cout << "  Направление не найдено.\n";
}

void viewReferrals(const Clinic& c) {
    if (c.referrals().empty()) {
        std::cout << "  Направлений нет.\n";
        return;
    }
    std::cout << "  Направления (упорядочены по ФИО врача, сортировка подсчётом):\n";
    for (const Referral& r : c.referrals().items())
        printReferral(r);
}

// =========================== Тестовый набор ================================

// Загрузка демонстрационных данных для защиты проекта.
// Среди больных намеренно есть ключи, дающие коллизию в хеш-таблице, а врачи
// добавляются в порядке, вызывающем балансировку АВЛ-дерева.
void loadDemo(Clinic& c) {
    c.clearPatients();
    c.clearDoctors();

    // Больные. Первые три ключа дают одинаковое значение h1=11 — это КОЛЛИЗИЯ;
    // двойное хеширование разводит их по разным ячейкам (видно командой 7).
    c.registerPatient({"00-000020", "Иванов И.И.", 1980, "ул. Ленина, 1", "ООО Рассвет"});
    c.registerPatient({"00-000058", "Петров П.П.", 1975, "ул. Мира, 5", "Завод №2"});
    c.registerPatient({"01-000029", "Сидоров С.С.", 1990, "пр. Победы, 12", "Студент ГУАП"});
    c.registerPatient({"02-000011", "Кузнецов К.К.", 1985, "ул. Садовая, 3", "ИП Кузнецов"});
    c.registerPatient({"03-000100", "Смирнов А.А.", 2000, "ул. Речная, 7", "Школа №1"});
    c.registerPatient({"03-000101", "Попова Е.В.", 1995, "ул. Лесная, 9", "Поликлиника"});
    c.registerPatient({"04-000200", "Васильев В.В.", 1970, "ул. Горная, 2", "Пенсионер"});
    c.registerPatient({"05-000300", "Морозова О.Н.", 1988, "пр. Науки, 30", "НИИ"});

    // Врачи. Порядок вставки подобран так, чтобы сработали вращения АВЛ.
    c.addDoctor({"Орлов О.О.", "терапевт", 101, "Пн-Пт 8:00-14:00"});
    c.addDoctor({"Зайцев З.З.", "хирург", 102, "Пн-Пт 14:00-20:00"});
    c.addDoctor({"Лебедев Л.Л.", "врач-терапевт", 103, "Вт, Чт 9:00-15:00"});
    c.addDoctor({"Соколов С.С.", "ЛОР", 104, "Пн, Ср 10:00-16:00"});
    c.addDoctor({"Волков В.В.", "хирург-онколог", 105, "Пт 9:00-13:00"});
    c.addDoctor({"Медведев М.М.", "терапевт", 106, "Ежедневно 8:00-12:00"});

    // Направления (несколько больных к одному врачу в разное время).
    c.issueReferral({"00-000020", "Орлов О.О.", "12.06.2026", "09:00"});
    c.issueReferral({"01-000029", "Орлов О.О.", "12.06.2026", "09:30"});
    c.issueReferral({"00-000058", "Зайцев З.З.", "12.06.2026", "15:00"});
    c.issueReferral({"03-000100", "Лебедев Л.Л.", "13.06.2026", "10:00"});
    c.issueReferral({"05-000300", "Орлов О.О.", "13.06.2026", "08:00"});

    std::cout << "  Тестовый набор загружен: больных " << c.patients().size() << ", врачей "
              << c.doctors().size() << ", направлений " << c.referrals().size() << ".\n";
}

void printMenu() {
    std::cout <<  //
        "\n====== Регистрация больных в поликлинике ======\n"
        " Больные (хеш-таблица, двойное хеширование):\n"
        "   1. Регистрация нового больного\n"
        "   2. Удаление больного\n"
        "   3. Просмотр всех больных\n"
        "   4. Очистка данных о больных\n"
        "   5. Поиск больного по рег.номеру\n"
        "   6. Поиск больного по ФИО\n"
        "   7. Показать внутреннее устройство хеш-таблицы\n"
        " Врачи (АВЛ-дерево, симметричный обход):\n"
        "   8. Добавление врача\n"
        "   9. Удаление врача\n"
        "  10. Просмотр всех врачей\n"
        "  11. Очистка данных о врачах\n"
        "  12. Поиск врача по ФИО\n"
        "  13. Поиск врача по фрагменту должности (прямой поиск)\n"
        " Направления (циклический двунапр. список, сортировка подсчётом):\n"
        "  14. Выдать направление к врачу\n"
        "  15. Вернуть направление\n"
        "  16. Просмотр всех направлений\n"
        " Прочее:\n"
        "  17. Загрузить тестовый набор данных\n"
        "   0. Выход\n"
        "Выбор: ";
}

// Чтение номера команды меню. Возвращает -1 при нечисловом или некорректном
// вводе (попадёт в ветку default switch).
int readCommand() {
    std::string choice;
    std::getline(std::cin, choice);
    try {
        size_t pos = 0;
        int cmd    = std::stoi(choice, &pos);
        if (pos != choice.size())
            return -1;  // лишние символы после числа
        return cmd;
    } catch (...) {
        return -1;
    }
}

}  // namespace

void runMenu() {
    Clinic c;
    while (true) {
        printMenu();
        int cmd = readCommand();

        if (cmd == 0)
            break;

        switch (cmd) {
            case 1:
                registerPatient(c);
                break;
            case 2:
                deletePatient(c);
                break;
            case 3:
                viewPatients(c);
                break;
            case 4:
                c.clearPatients();
                std::cout << "  Данные о больных очищены.\n";
                break;
            case 5:
                findPatientByReg(c);
                break;
            case 6:
                findPatientByFio(c);
                break;
            case 7:
                c.patients().dump();
                break;
            case 8:
                addDoctor(c);
                break;
            case 9:
                deleteDoctor(c);
                break;
            case 10:
                viewDoctors(c);
                break;
            case 11:
                c.clearDoctors();
                std::cout << "  Данные о врачах очищены.\n";
                break;
            case 12:
                findDoctorByFio(c);
                break;
            case 13:
                findDoctorByPosition(c);
                break;
            case 14:
                issueReferral(c);
                break;
            case 15:
                returnReferral(c);
                break;
            case 16:
                viewReferrals(c);
                break;
            case 17:
                loadDemo(c);
                break;
            default:
                std::cout << "  Неизвестная команда.\n";
                break;
        }

        pause();
    }
    std::cout << "Завершение работы.\n";
}
