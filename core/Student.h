
#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"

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

class Student : public Person {
private:
    Gender gender;
    int rank;
    int majorCode;
    Status status;
    std::string studentId;

public:
    Student();

    Student(const std::string& nationalId,
            const std::string& fullName,
            Gender gender,
            const std::string& phone,
            int rank,
            int majorCode);

    // Getters
    Gender getGender() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentId() const;

    // Setters
    void setGender(Gender gender);
    void setRank(int rank);
    void setMajorCode(int majorCode);
    void setStatus(Status status);
    void setStudentId(const std::string& studentId);

    std::string getRole() const override;

    // Operators
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(std::ostream& out,
                                    const Student& student);
};

#endif
