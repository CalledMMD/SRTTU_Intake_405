#include "Student.h"

#include "NationalCard.h"
#include "Diploma.h"

#include <ostream>
#include <typeinfo>
#include <stdexcept>

Student::Student()
    : Person(),
      gender(Gender::M),
      rank(0),
      majorCode(0),
      status(Status::Registered),
      studentId(""),
      wantsDorm(false),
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
      wantsDorm(false),
      docs{nullptr, nullptr} {
}

Student::Student(const Student& other)
    : Person(other),
      gender(other.gender),
      rank(other.rank),
      majorCode(other.majorCode),
      status(other.status),
      studentId(other.studentId),
      wantsDorm(other.wantsDorm),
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

Student& Student::operator=(const Student& other) {
    if (this == &other) {
        return *this;
    }

    Student temp(other);

    Person::swap(temp);

    Gender tempGender = gender;
    gender = temp.gender;
    temp.gender = tempGender;

    int tempRank = rank;
    rank = temp.rank;
    temp.rank = tempRank;

    int tempMajorCode = majorCode;
    majorCode = temp.majorCode;
    temp.majorCode = tempMajorCode;

    Status tempStatus = status;
    status = temp.status;
    temp.status = tempStatus;

    studentId.swap(temp.studentId);

    bool tempWantsDorm = wantsDorm;
    wantsDorm = temp.wantsDorm;
    temp.wantsDorm = tempWantsDorm;

    Document* tempDocument = docs[0];
    docs[0] = temp.docs[0];
    temp.docs[0] = tempDocument;

    tempDocument = docs[1];
    docs[1] = temp.docs[1];
    temp.docs[1] = tempDocument;

    return *this;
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

bool Student::getWantsDorm() const {
    return wantsDorm;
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

void Student::setWantsDorm(bool wantsDorm) {
    this->wantsDorm = wantsDorm;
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

void Student::setDocument(DocumentType type,
                          const std::string& cardNumber) {
    Document* replacement = nullptr;
    int index = -1;

    switch (type) {
        case DocumentType::NationalCard:
            replacement = new NationalCard(cardNumber);
            index = 0;
            break;

        case DocumentType::Diploma:
            throw std::invalid_argument(
                "Diploma requires average and graduation year."
            );

        default:
            throw std::invalid_argument("Invalid document type.");
    }

    delete docs[index];
    docs[index] = replacement;
}

void Student::setDocument(DocumentType type,
                          double average,
                          int graduationYear) {
    Document* replacement = nullptr;
    int index = -1;

    switch (type) {
        case DocumentType::NationalCard:
            throw std::invalid_argument(
                "NationalCard requires a card number."
            );

        case DocumentType::Diploma:
            replacement = new Diploma(average, graduationYear);
            index = 1;
            break;

        default:
            throw std::invalid_argument("Invalid document type.");
    }

    delete docs[index];
    docs[index] = replacement;
}

bool Student::areDocumentsValid() const {
    for (int i = 0; i < 2; ++i) {
        if (docs[i] == nullptr || !docs[i]->isValid(*this)) {
            return false;
        }
    }

    return true;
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
       << "Wants Dorm: "
       << (student.wantsDorm ? "Yes" : "No") << '\n'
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