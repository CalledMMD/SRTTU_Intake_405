#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "Person.h"

#include <string>

class Employee : public Person {
private:
    std::string employeeCode;
    std::string password;

public:
    Employee();

    Employee(const std::string& employeeCode,
             const std::string& nationalId,
             const std::string& fullName,
             const std::string& phone,
             const std::string& password = "admin");

    std::string getEmployeeCode() const;
    void setEmployeeCode(const std::string& employeeCode);

    void setPassword(const std::string& password);

    bool authenticate(const std::string& employeeCode,
                      const std::string& password) const;

    std::string getRole() const override;
};

#endif
