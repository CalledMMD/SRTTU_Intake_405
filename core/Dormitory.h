#ifndef DORMITORY_H
#define DORMITORY_H

#include "Student.h"

#include <string>
#include <vector>

class Dormitory {
private:
    std::string name;
    Gender gender;
    int capacity;

    std::vector<std::string> residentIds;
    std::vector<std::string> waitlistIds;

public:
    Dormitory();

    Dormitory(
        const std::string& name,
        Gender gender,
        int capacity = 20
    );

    void allocate(const Student students[], int studentCount);

    std::string getName() const;
    Gender getGender() const;
    int getCapacity() const;

    int getResidentCount() const;
    int getWaitlistCount() const;

    const std::vector<std::string>& getResidentIds() const;
    const std::vector<std::string>& getWaitlistIds() const;
};

#endif
