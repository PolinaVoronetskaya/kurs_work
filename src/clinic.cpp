#include "clinic.h"

#include "search.h"

// === Больные ===

bool Clinic::registerPatient(const Patient& p) {
    return patients_.insert(p);
}

bool Clinic::deletePatient(const std::string& regNumber, int& removedReferrals) {
    if (!patients_.find(regNumber)) {
        removedReferrals = 0;
        return false;
    }
    removedReferrals = referrals_.removeByPatient(regNumber);
    patients_.remove(regNumber);
    return true;
}

void Clinic::clearPatients() {
    patients_.clear();
}

const Patient* Clinic::findPatient(
    const std::string& regNumber, std::vector<std::string>& doctorFios
) const {
    const Patient* p = patients_.find(regNumber);
    if (!p)
        return nullptr;

    // Собираем ФИО врачей, к которым у больного есть направления.
    doctorFios.clear();
    for (const Referral& r : referrals_.items()) {
        if (r.regNumber == regNumber)
            doctorFios.push_back(r.doctorFio);
    }
    return p;
}

std::vector<Patient> Clinic::findPatientsByFio(const std::string& fio) const {
    // Поиск по ФИО — точное совпадение, линейным перебором хеш-таблицы.
    std::vector<Patient> result;
    for (const Patient& p : patients_.items()) {
        if (p.fio == fio)
            result.push_back(p);
    }
    return result;
}

// === Врачи ===

bool Clinic::addDoctor(const Doctor& d) {
    return doctors_.insert(d);
}

bool Clinic::deleteDoctor(const std::string& fio, int& removedReferrals) {
    if (!doctors_.find(fio)) {
        removedReferrals = 0;
        return false;
    }
    removedReferrals = referrals_.removeByDoctor(fio);
    doctors_.remove(fio);
    return true;
}

void Clinic::clearDoctors() {
    doctors_.clear();
}

const Doctor* Clinic::findDoctor(
    const std::string& fio, std::vector<std::pair<std::string, std::string>>& patientsRef
) const {
    const Doctor* d = doctors_.find(fio);
    if (!d)
        return nullptr;

    // Для каждого направления к врачу находим ФИО больного по его рег. номеру.
    patientsRef.clear();
    for (const Referral& r : referrals_.items()) {
        if (r.doctorFio == fio) {
            const Patient* p = patients_.find(r.regNumber);
            std::string pf   = p ? p->fio : std::string("<нет данных>");
            patientsRef.emplace_back(pf, r.regNumber);
        }
    }
    return d;
}

std::vector<Doctor> Clinic::findDoctorsByPositionFragment(const std::string& fragment) const {
    // Систематический СИММЕТРИЧНЫЙ обход дерева; для каждого врача проверяем
    // наличие фрагмента в должности ПРЯМЫМ поиском слова в тексте.
    std::vector<Doctor> result;
    for (const Doctor& d : doctors_.inorder()) {
        if (directSearch(d.position, fragment))
            result.push_back(d);
    }
    return result;
}

// === Направления ===

ReferralResult Clinic::issueReferral(const Referral& r) {
    if (!patients_.find(r.regNumber))
        return ReferralResult::PatientNotFound;
    if (!doctors_.find(r.doctorFio))
        return ReferralResult::DoctorNotFound;
    if (referrals_.existsForDoctorAt(r.doctorFio, r.date, r.time))
        return ReferralResult::DuplicateSlot;

    referrals_.addOrdered(r);
    return ReferralResult::Ok;
}

bool Clinic::returnReferral(const Referral& r) {
    return referrals_.removeOne(r);
}
