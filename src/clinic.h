#pragma once

#include <string>
#include <vector>

#include "avl_tree.h"
#include "hash_table.h"
#include "list.h"
#include "model.h"

// Результат регистрации направления.
enum class ReferralResult {
    Ok,
    PatientNotFound,
    DoctorNotFound,
    DuplicateSlot,  // к этому врачу уже есть направление на ту же дату и время
};

class Clinic {
public:
    // --- Больные ---
    bool registerPatient(const Patient& p);  // false — дубликат ключа
    bool deletePatient(const std::string& regNumber, int& removedReferrals);
    void clearPatients();
    const HashTable& patients() const {
        return patients_;
    }

    // Поиск больного по рег. номеру + ФИО врачей, к которым есть направления.
    const Patient* findPatient(
        const std::string& regNumber, std::vector<std::string>& doctorFios
    ) const;

    // Поиск больных по точному совпадению ФИО.
    std::vector<Patient> findPatientsByFio(const std::string& fio) const;

    // --- Врачи ---
    bool addDoctor(const Doctor& d);  // false — дубликат ключа
    bool deleteDoctor(const std::string& fio, int& removedReferrals);
    void clearDoctors();
    const AvlTree& doctors() const {
        return doctors_;
    }

    // Поиск врача по ФИО + список (ФИО, рег.номер) направленных к нему больных.
    const Doctor* findDoctor(
        const std::string& fio, std::vector<std::pair<std::string, std::string>>& patientsRef
    ) const;

    // Поиск врачей по фрагменту должности (симметричный обход + прямой поиск).
    std::vector<Doctor> findDoctorsByPositionFragment(const std::string& fragment) const;

    // --- Направления ---
    ReferralResult issueReferral(const Referral& r);
    bool returnReferral(const Referral& r);  // false — не найдено
    const ReferralList& referrals() const {
        return referrals_;
    }

private:
    HashTable patients_;
    AvlTree doctors_;
    ReferralList referrals_;
};
