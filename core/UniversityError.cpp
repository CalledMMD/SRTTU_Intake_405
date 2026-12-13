#include "UniversityError.h"

UniversityError::UniversityError(const std::string& message)
    : message(message) {
}

const std::string& UniversityError::getMessage() const {
    return message;
}