#include "Major.h"

Major::Major()
    : code(0), name(""), capacity(0) {
}

Major::Major(int code, const std::string& name, int capacity)
    : code(code), name(name), capacity(capacity) {
}

int Major::getCode() const {
    return code;
}

std::string Major::getName() const {
    return name;
}

int Major::getCapacity() const {
    return capacity;
}

void Major::setCode(int code) {
    this->code = code;
}

void Major::setName(const std::string& name) {
    this->name = name;
}

void Major::setCapacity(int capacity) {
    this->capacity = capacity;
}

// Exchange all data without copying the string.
void Major::swap(Major& other) noexcept {
    name.swap(other.name);

    int tempCode = code;
    code = other.code;
    other.code = tempCode;

    int tempCapacity = capacity;
    capacity = other.capacity;
    other.capacity = tempCapacity;
}