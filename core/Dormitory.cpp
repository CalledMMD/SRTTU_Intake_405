
#include "Dormitory.h"

#include <stdexcept>

Dormitory::Dormitory()
    : name(""),
      gender(Gender::M),
      capacity(20),
      residentIds(nullptr),
      residentCount(0),
      waitlistIds(nullptr),
      waitlistCount(0) {
}

Dormitory::Dormitory(
    const std::string& name,
    Gender gender,
    int capacity
)
    : name(name),
      gender(gender),
      capacity(capacity),
      residentIds(nullptr),
      residentCount(0),
      waitlistIds(nullptr),
      waitlistCount(0) {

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

// Deep copy constructor
Dormitory::Dormitory(const Dormitory& other)
    : name(other.name),
      gender(other.gender),
      capacity(other.capacity),
      residentIds(nullptr),
      residentCount(other.residentCount),
      waitlistIds(nullptr),
      waitlistCount(other.waitlistCount) {

    try {
        if (residentCount > 0) {
            residentIds = new std::string[residentCount];

            for (int i = 0; i < residentCount; ++i) {
                residentIds[i] = other.residentIds[i];
            }
        }

        if (waitlistCount > 0) {
            waitlistIds = new std::string[waitlistCount];

            for (int i = 0; i < waitlistCount; ++i) {
                waitlistIds[i] = other.waitlistIds[i];
            }
        }
    }
    catch (...) {
        delete[] residentIds;
        delete[] waitlistIds;
        throw;
    }
}

// Copy assignment using copy-and-swap
Dormitory& Dormitory::operator=(const Dormitory& other) {
    if (this != &other) {
        Dormitory temp(other);
        swap(temp);
    }

    return *this;
}

// Destructor
Dormitory::~Dormitory() {
    delete[] residentIds;
    delete[] waitlistIds;
}

// Exchange all data without using std::swap
void Dormitory::swap(Dormitory& other) noexcept {
    name.swap(other.name);

    Gender tempGender = gender;
    gender = other.gender;
    other.gender = tempGender;

    int tempCapacity = capacity;
    capacity = other.capacity;
    other.capacity = tempCapacity;

    std::string* tempResidentIds = residentIds;
    residentIds = other.residentIds;
    other.residentIds = tempResidentIds;

    int tempResidentCount = residentCount;
    residentCount = other.residentCount;
    other.residentCount = tempResidentCount;

    std::string* tempWaitlistIds = waitlistIds;
    waitlistIds = other.waitlistIds;
    other.waitlistIds = tempWaitlistIds;

    int tempWaitlistCount = waitlistCount;
    waitlistCount = other.waitlistCount;
    other.waitlistCount = tempWaitlistCount;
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

    std::string* eligibleIds = nullptr;
    int* eligibleRanks = nullptr;

    std::string* newResidentIds = nullptr;
    std::string* newWaitlistIds = nullptr;

    int eligibleCount = 0;
    int newResidentCount = 0;
    int newWaitlistCount = 0;

    try {
        if (studentCount > 0) {
            eligibleIds = new std::string[studentCount];
            eligibleRanks = new int[studentCount];
        }

        // Collect eligible students.
        // Only confirmed students requesting accommodation
        // and matching the dormitory gender are considered.
        for (int i = 0; i < studentCount; ++i) {
            if (students[i].getStatus() == Status::Confirmed &&
                students[i].getWantsDorm() &&
                students[i].getGender() == gender) {

                eligibleIds[eligibleCount] =
                    students[i].getNationalId();

                eligibleRanks[eligibleCount] =
                    students[i].getRank();

                ++eligibleCount;
            }
        }

        // Stable insertion sort by entrance examination rank.
        // A lower rank number has higher priority.
        // Equal ranks preserve their original registration order.
        for (int i = 1; i < eligibleCount; ++i) {
            std::string currentId = eligibleIds[i];
            int currentRank = eligibleRanks[i];

            int j = i - 1;

            while (j >= 0 &&
                   eligibleRanks[j] > currentRank) {

                eligibleIds[j + 1] = eligibleIds[j];
                eligibleRanks[j + 1] = eligibleRanks[j];

                --j;
            }

            eligibleIds[j + 1] = currentId;
            eligibleRanks[j + 1] = currentRank;
        }

        // Calculate resident and waitlist sizes.
        newResidentCount = eligibleCount;

        if (newResidentCount > capacity) {
            newResidentCount = capacity;
        }

        newWaitlistCount = eligibleCount - newResidentCount;

        // Allocate exact-size result arrays.
        if (newResidentCount > 0) {
            newResidentIds =
                new std::string[newResidentCount];

            for (int i = 0; i < newResidentCount; ++i) {
                newResidentIds[i] = eligibleIds[i];
            }
        }

        if (newWaitlistCount > 0) {
            newWaitlistIds =
                new std::string[newWaitlistCount];

            for (int i = 0; i < newWaitlistCount; ++i) {
                newWaitlistIds[i] =
                    eligibleIds[newResidentCount + i];
            }
        }
    }
    catch (...) {
        delete[] eligibleIds;
        delete[] eligibleRanks;
        delete[] newResidentIds;
        delete[] newWaitlistIds;
        throw;
    }

    // Replace old allocation only after the new result is ready.
    delete[] residentIds;
    delete[] waitlistIds;

    residentIds = newResidentIds;
    residentCount = newResidentCount;

    waitlistIds = newWaitlistIds;
    waitlistCount = newWaitlistCount;

    delete[] eligibleIds;
    delete[] eligibleRanks;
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
    return residentCount;
}

int Dormitory::getWaitlistCount() const {
    return waitlistCount;
}

const std::string& Dormitory::getResidentId(int index) const {
    if (index < 0 || index >= residentCount) {
        throw std::out_of_range(
            "Resident index is out of range."
        );
    }

    return residentIds[index];
}

const std::string& Dormitory::getWaitlistId(int index) const {
    if (index < 0 || index >= waitlistCount) {
        throw std::out_of_range(
            "Waitlist index is out of range."
        );
    }

    return waitlistIds[index];
}
