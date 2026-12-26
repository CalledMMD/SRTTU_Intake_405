#ifndef DORMITORY_H
#define DORMITORY_H

#include "Student.h"

#include <string>

class UniversitySystem;

class Dormitory {
private:
    std::string name;
    Gender gender;
    int capacity;

    std::string* residentIds;
    int residentCount;

    std::string* waitlistIds;
    int waitlistCount;

    void swap(Dormitory& other) noexcept;

    friend class UniversitySystem;

public:
    Dormitory();

    Dormitory(
        const std::string& name,
        Gender gender,
        int capacity = 20
    );

    Dormitory(const Dormitory& other);
    Dormitory& operator=(const Dormitory& other);

    ~Dormitory();

    void allocate(const Student students[], int studentCount);

    std::string getName() const;
    Gender getGender() const;
    int getCapacity() const;

    int getResidentCount() const;
    int getWaitlistCount() const;

    const std::string& getResidentId(int index) const;
    const std::string& getWaitlistId(int index) const;
};

#endif