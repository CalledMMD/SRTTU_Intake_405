
#include "Student.h"

#include "NationalCard.h"
#include "Diploma.h"

#include <ostream>

Student::Student()
    : Person(),
      gender(Gender::M),
      rank(0),
      majorCode(0),
      status(Status::Registered),
      studentId(""),
      docs{nullptr, nullptr} {
}

Student::Student(const std::string& nationalId,
                 const std::string& fullName,
                 Gender gender,
                 const std::string& phone,
                 int rank,
                 int majorCode)
    : Person(nationalId, fullName, phone),
      gender(gender),
      rank(rank),
      majorCode(majorCode),
      status(Status::Registered),
      studentId(""),
      docs{nullptr, nullptr} {
}

Student::Student(const Student& other)
    : Person(other),
      gender(other.gender),
      rank(other.rank),
      majorCode(other.majorCode),
      status(other.status),
      studentId(other.studentId),
      docs{nullptr, nullptr} {

    try {
        if (other.docs[0] != nullptr) {
            const NationalCard* card =
                dynamic_cast<const NationalCard*>(other.docs[0]);

            if (card == nullptr) {
                throw std::bad_cast();
            }

            docs[0] = new NationalCard(*card);
        }

        if (other.docs[1] != nullptr) {
            const Diploma* diploma =
                dynamic_cast<const Diploma*>(other.docs[1]);

            if (diploma == nullptr) {
                throw std::bad_cast();
            }

            docs[1] = new Diploma(*diploma);
        }
    }
    catch (...) {
        delete docs[0];
        delete docs[1];

        docs[0] = nullptr;
        docs[1] = nullptr;

        throw;
    }
}

Student::~Student() {
    delete docs[0];
    delete docs[1];
}

Gender Student::getGender() const {
    return gender;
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

void Student::setGender(Gender gender) {
    this->gender = gender;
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

Document* Student::getDocument(int index) const {
    if (index < 0 || index >= 2) {
        return nullptr;
    }

    return docs[index];
}

bool Student::hasDocument(int index) const {
    return getDocument(index) != nullptr;
}

std::string Student::getRole() const {
    return "Student";
}

bool Student::operator==(const Student& other) const {
    return getNationalId() == other.getNationalId();
}

bool Student::operator<(const Student& other) const {
    return rank < other.rank;
}

std::ostream& operator<<(std::ostream& os,
                         const Student& student) {
    os << "Student ID: " << student.studentId << '\n'
       << "National ID: " << student.getNationalId() << '\n'
       << "Name: " << student.getFullName() << '\n'
       << "Gender: "
       << (student.gender == Gender::M ? "Male" : "Female") << '\n'
       << "Major Code: " << student.majorCode << '\n'
       << "Rank: " << student.rank << '\n'
       << "Status: ";

    switch (student.status) {
        case Status::Registered:
            os << "Registered";
            break;

        case Status::Confirmed:
            os << "Confirmed";
            break;

        case Status::Rejected:
            os << "Rejected";
            break;
    }

    return os;
}
