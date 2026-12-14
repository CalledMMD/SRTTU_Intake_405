
#ifndef SECTION_H
#define SECTION_H

#include "Student.h"
#include <string>

class Section {
private:
    static constexpr int CAPACITY = 20;

    std::string sectionId;
    Student students[CAPACITY];
    int studentCount;

public:
    Section();
    explicit Section(const std::string& sectionId);

    std::string getSectionId() const;
    int getStudentCount() const;
    int getCapacity() const;
    bool isFull() const;

    const Student& getStudent(int index) const;

    Section& operator+=(const Student& student);
};

#endif
