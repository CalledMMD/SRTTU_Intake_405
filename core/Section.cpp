
#include "Section.h"

#include <stdexcept>

Section::Section()
    : sectionId(""), studentCount(0) {
}

Section::Section(const std::string& sectionId)
    : sectionId(sectionId), studentCount(0) {
}

std::string Section::getSectionId() const {
    return sectionId;
}

int Section::getStudentCount() const {
    return studentCount;
}

int Section::getCapacity() const {
    return CAPACITY;
}

bool Section::isFull() const {
    return studentCount >= CAPACITY;
}

const Student& Section::getStudent(int index) const {
    if (index < 0 || index >= studentCount) {
        throw std::out_of_range("Invalid student index.");
    }

    return students[index];
}

Section& Section::operator+=(const Student& student) {
    if (isFull()) {
        throw std::overflow_error("Section capacity is full.");
    }

    students[studentCount] = student;
    ++studentCount;

    return *this;
}
