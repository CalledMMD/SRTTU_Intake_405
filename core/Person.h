
#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person {
private:
    std::string nationalId;
    std::string fullName;
    std::string phone;

protected:
    void swap(Person& other) noexcept;

public:
    Person();

    Person(const std::string& nationalId,
           const std::string& fullName,
           const std::string& phone);

    virtual ~Person();

    std::string getNationalId() const;
    std::string getFullName() const;
    std::string getPhone() const;

    void setNationalId(const std::string& nationalId);
    void setFullName(const std::string& fullName);
    void setPhone(const std::string& phone);

    virtual std::string getRole() const = 0;
};

#endif
