#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include "Document.h"

#include <string>
#include <iosfwd>

enum class Gender {
    M,
    F
};

enum class Status {
    Registered,
    Confirmed,
    Rejected
};

enum class DocumentType {
    NationalCard,
    Diploma
};

class Student : public Person {
private:
    Gender gender;
    int rank;
    int majorCode;
    Status status;
    std::string studentId;
    bool wantsDorm;

    Document* docs[2];

public:
    Student();

    Student(const std::string& nationalId,
            const std::string& fullName,
            Gender gender,
            const std::string& phone,
            int rank,
            int majorCode);

    Student(const Student& other);
    Student& operator=(const Student& other);

    ~Student();

    Gender getGender() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentId() const;
    bool getWantsDorm() const;

    void setGender(Gender gender);
    void setRank(int rank);
    void setMajorCode(int majorCode);
    void setStatus(Status status);
    void setStudentId(const std::string& studentId);
    void setWantsDorm(bool wantsDorm);

    Document* getDocument(int index) const;
    bool hasDocument(int index) const;

    void setDocument(DocumentType type, const std::string& cardNumber);
    void setDocument(DocumentType type, double average, int graduationYear);

    bool areDocumentsValid() const;

    std::string getRole() const override;

    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(std::ostream& os,
                                    const Student& student);
};

#endif