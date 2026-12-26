#include "UniversityError.h"

UniversityError::UniversityError(const std::string& message)
    : message(message) {
}

UniversityError::~UniversityError() {
}

const std::string& UniversityError::getMessage() const {
    return message;
}

InvalidInputError::InvalidInputError(const std::string& message)
    : UniversityError(message) {
}

NotFoundError::NotFoundError(const std::string& message)
    : UniversityError(message) {
}

OperationError::OperationError(const std::string& message)
    : UniversityError(message) {
}
