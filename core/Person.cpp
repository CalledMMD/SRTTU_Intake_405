
#include "Person.h"

#include <utility>

Person::Person() = default;

Person::Person(const std::string& nationalId,
               const std::string& fullName,
               const std::string& phone)
    : nationalId(nationalId),
      fullName(fullName),
      phone(phone) {
}

Person::~Person() = default;

std::string Person::getNationalId() const {
    return nationalId;
}

std::string Person::getFullName() const {
    return fullName;
}

std::string Person::getPhone() const {
    return phone;
}

void Person::setNationalId(const std::string& nationalId) {
    this->nationalId = nationalId;
}

void Person::setFullName(const std::string& fullName) {
    this->fullName = fullName;
}

void Person::setPhone(const std::string& phone) {
    this->phone = phone;
}

void Person::swap(Person& other) noexcept {
    using std::swap;

    swap(nationalId, other.nationalId);
    swap(fullName, other.fullName);
    swap(phone, other.phone);
}
