
#include "Student.h"

#include <iostream>

// Default constructor
Student::Student()
    : nationalId(""),
      fullName(""),
      gender(Gender::M),
      phone(""),
      rank(0),
      majorCode(0),
      status(Status::Registered),
      studentId("") {
}

// Parameterized constructor
Student::Student(const std::string& nationalId,
                 const std::string& fullName,
                 Gender gender,
                 const std::string& phone,
                 int rank,
                 int majorCode)
    : nationalId(nationalId),
      fullName(fullName),
      gender(gender),
      phone(phone),
      rank(rank),
      majorCode(majorCode),
      status(Status::Registered),
      studentId("") {
}

// Getters
std::string Student::getNationalId() const {
    return nationalId;
}

std::string Student::getFullName() const {
    return fullName;
}

Gender Student::getGender() const {
    return gender;
}

std::string Student::getPhone() const {
    return phone;
}

int Student::getRank() const {
    return rank;
}

int Student::getMajorCode() const {
    return majorCode;
}

Status Student::getStatus() const {
    return status;
}

std::string Student::getStudentId() const {
    return studentId;
}

// Setters
void Student::setNationalId(const std::string& nationalId) {
    this->nationalId = nationalId;
}

void Student::setFullName(const std::string& fullName) {
    this->fullName = fullName;
}

void Student::setGender(Gender gender) {
    this->gender = gender;
}

void Student::setPhone(const std::string& phone) {
    this->phone = phone;
}

void Student::setRank(int rank) {
    this->rank = rank;
}

void Student::setMajorCode(int majorCode) {
    this->majorCode = majorCode;
}

void Student::setStatus(Status status) {
    this->status = status;
}

void Student::setStudentId(const std::string& studentId) {
    this->studentId = studentId;
}

// Compare students by national ID
bool Student::operator==(const Student& other) const {
    return nationalId == other.nationalId;
}

// Compare students by entrance exam rank
bool Student::operator<(const Student& other) const {
    return rank < other.rank;
}

// Print student information
std::ostream& operator<<(std::ostream& out, const Student& student) {
    std::string genderText =
        (student.gender == Gender::M) ? "M" : "F";

    std::string statusText;

    switch (student.status) {
        case Status::Registered:
            statusText = "Registered";
            break;

        case Status::Confirmed:
            statusText = "Confirmed";
            break;

        case Status::Rejected:
            statusText = "Rejected";
            break;
    }

    if (student.studentId.empty()) {
        out << "[--------]";
    } else {
        out << "[" << student.studentId << "]";
    }

    out << " " << student.fullName
        << " (" << genderText << ")"
        << " | Major: " << student.majorCode
        << " | Rank: " << student.rank
        << " | " << statusText;

    return out;
}
