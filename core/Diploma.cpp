#include "Diploma.h"

#include "Student.h"

#include <string>

Diploma::Diploma(double average, int graduationYear)
    : average(average),
      graduationYear(graduationYear) {
}

double Diploma::getAverage() const {
    return average;
}

int Diploma::getGraduationYear() const {
    return graduationYear;
}

std::string Diploma::getType() const {
    return "Diploma";
}

std::string Diploma::describe() const {
    return "Diploma Average: " + std::to_string(average) +
           ", Graduation Year: " + std::to_string(graduationYear);
}

bool Diploma::isValid(const Student& student) const {
    return average >= 12.0 &&
           average <= 20.0 &&
           (graduationYear == 1404 || graduationYear == 1405);
}