
#ifndef STUDENT_H
#define STUDENT_H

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

class Student {
private:
    std::string nationalId;
    std::string fullName;
    Gender gender;
    std::string phone;
    int rank;
    int majorCode;
    Status status;
    std::string studentId;

public:
    // Constructors
    Student();

    Student(const std::string& nationalId,
            const std::string& fullName,
            Gender gender,
            const std::string& phone,
            int rank,
            int majorCode);

    // Getters
    std::string getNationalId() const;
    std::string getFullName() const;
    Gender getGender() const;
    std::string getPhone() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentId() const;

    // Setters
    void setNationalId(const std::string& nationalId);
    void setFullName(const std::string& fullName);
    void setGender(Gender gender);
    void setPhone(const std::string& phone);
    void setRank(int rank);
    void setMajorCode(int majorCode);
    void setStatus(Status status);
    void setStudentId(const std::string& studentId);

    // Operators
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(std::ostream& out,
                                    const Student& student);
};

#endif
