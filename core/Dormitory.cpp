#include "Dormitory.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

Dormitory::Dormitory()
    : name(""),
      gender(Gender::M),
      capacity(20) {
}

Dormitory::Dormitory(
    const std::string& name,
    Gender gender,
    int capacity
)
    : name(name),
      gender(gender),
      capacity(capacity) {

    if (name.empty()) {
        throw std::invalid_argument(
            "Dormitory name cannot be empty."
        );
    }

    if (gender != Gender::M && gender != Gender::F) {
        throw std::invalid_argument(
            "Invalid dormitory gender."
        );
    }

    if (capacity <= 0) {
        throw std::invalid_argument(
            "Dormitory capacity must be positive."
        );
    }
}

void Dormitory::allocate(
    const Student students[],
    int studentCount
) {
    if (studentCount < 0 ||
        (studentCount > 0 && students == nullptr)) {
        throw std::invalid_argument(
            "Invalid student collection."
        );
    }

    residentIds.clear();
    waitlistIds.clear();

    // Store rank and national ID, not student pointers.
    std::vector<std::pair<int, std::string> > eligibleStudents;

    for (int i = 0; i < studentCount; ++i) {
        if (students[i].getStatus() == Status::Confirmed &&
            students[i].getWantsDorm() &&
            students[i].getGender() == gender) {

            eligibleStudents.push_back(
                std::make_pair(
                    students[i].getRank(),
                    students[i].getNationalId()
                )
            );
        }
    }

    // Lower entrance-exam rank has higher priority.
    // Stable sorting preserves registration order for equal ranks.
    std::stable_sort(
        eligibleStudents.begin(),
        eligibleStudents.end(),
        [](const std::pair<int, std::string>& first,
           const std::pair<int, std::string>& second) {
            return first.first < second.first;
        }
    );

    for (std::size_t i = 0; i < eligibleStudents.size(); ++i) {
        if (static_cast<int>(i) < capacity) {
            residentIds.push_back(eligibleStudents[i].second);
        }
        else {
            waitlistIds.push_back(eligibleStudents[i].second);
        }
    }
}

std::string Dormitory::getName() const {
    return name;
}

Gender Dormitory::getGender() const {
    return gender;
}

int Dormitory::getCapacity() const {
    return capacity;
}

int Dormitory::getResidentCount() const {
    return static_cast<int>(residentIds.size());
}

int Dormitory::getWaitlistCount() const {
    return static_cast<int>(waitlistIds.size());
}

const std::vector<std::string>& Dormitory::getResidentIds() const {
    return residentIds;
}

const std::vector<std::string>& Dormitory::getWaitlistIds() const {
    return waitlistIds;
}
