#include "Employee.h"

Employee::Employee()
    : Person(),
      employeeCode(""),
      password("admin") {
}

Employee::Employee(const std::string& employeeCode,
                   const std::string& nationalId,
                   const std::string& fullName,
                   const std::string& phone,
                   const std::string& password)
    : Person(nationalId, fullName, phone),
      employeeCode(employeeCode),
      password(password) {
}

std::string Employee::getEmployeeCode() const {
    return employeeCode;
}

void Employee::setEmployeeCode(const std::string& employeeCode) {
    this->employeeCode = employeeCode;
}

void Employee::setPassword(const std::string& password) {
    this->password = password;
}

bool Employee::authenticate(const std::string& employeeCode,
                            const std::string& password) const {
    return this->employeeCode == employeeCode &&
           this->password == password;
}

std::string Employee::getRole() const {
    return "Employee";
}
