#include "UniversitySystem.h"

#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

// Each major has its own student ID sequence.
int UniversitySystem::nextSequence[MAJOR_COUNT] = {1, 1, 1};

UniversitySystem::UniversitySystem()
    : students(new Student[INITIAL_CAPACITY]),
      studentCount(0),
      studentCapacity(INITIAL_CAPACITY) {

    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
}

// Deep copy constructor
UniversitySystem::UniversitySystem(const UniversitySystem& other)
    : students(new Student[other.studentCapacity]),
      studentCount(0),
      studentCapacity(other.studentCapacity) {

    try {
        for (int i = 0; i < MAJOR_COUNT; ++i) {
            majors[i] = other.majors[i];
        }

        for (int i = 0; i < other.studentCount; ++i) {
            students[i] = other.students[i];
        }

        studentCount = other.studentCount;
    }
    catch (...) {
        delete[] students;
        throw;
    }
}

// Copy assignment using copy-and-swap
UniversitySystem& UniversitySystem::operator=(
    const UniversitySystem& other
) {
    if (this != &other) {
        UniversitySystem temp(other);
        swap(temp);
    }

    return *this;
}

// Destructor
UniversitySystem::~UniversitySystem() {
    delete[] students;
}

// Swap all owned data
void UniversitySystem::swap(UniversitySystem& other) {
    for (int i = 0; i < MAJOR_COUNT; ++i) {
        std::swap(majors[i], other.majors[i]);
    }

    std::swap(students, other.students);
    std::swap(studentCount, other.studentCount);
    std::swap(studentCapacity, other.studentCapacity);
}

// Double capacity when the array becomes full
void UniversitySystem::ensureCapacity() {
    if (studentCount < studentCapacity) {
        return;
    }

    int newCapacity = studentCapacity * 2;

    Student* newStudents = new Student[newCapacity];

    try {
        for (int i = 0; i < studentCount; ++i) {
            newStudents[i] = students[i];
        }
    }
    catch (...) {
        delete[] newStudents;
        throw;
    }

    delete[] students;

    students = newStudents;
    studentCapacity = newCapacity;
}

int UniversitySystem::findMajorIndex(int majorCode) const {
    for (int i = 0; i < MAJOR_COUNT; ++i) {
        if (majors[i].getCode() == majorCode) {
            return i;
        }
    }

    return -1;
}

int UniversitySystem::findStudentIndex(
    const std::string& nationalId
) const {
    for (int i = 0; i < studentCount; ++i) {
        if (students[i].getNationalId() == nationalId) {
            return i;
        }
    }

    return -1;
}

int UniversitySystem::countActiveStudents(int majorCode) const {
    int count = 0;

    for (int i = 0; i < studentCount; ++i) {
        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() != Status::Rejected) {
            ++count;
        }
    }

    return count;
}

std::string UniversitySystem::generateStudentId(int majorCode) {
    int majorIndex = findMajorIndex(majorCode);

    if (majorIndex == -1) {
        throw UniversityError("Invalid major code.");
    }

    if (nextSequence[majorIndex] > 999) {
        throw UniversityError("Student ID sequence limit reached.");
    }

    std::ostringstream result;

    result << "405"
           << std::setw(2) << std::setfill('0') << majorCode
           << std::setw(3) << std::setfill('0')
           << nextSequence[majorIndex];

    ++nextSequence[majorIndex];

    return result.str();
}

void UniversitySystem::registerStudent(
    const std::string& nationalId,
    const std::string& fullName,
    Gender gender,
    const std::string& phone,
    int rank,
    int majorCode
) {
    if (nationalId.length() != 10) {
        throw UniversityError("National ID must contain exactly 10 digits.");
    }

    for (char digit : nationalId) {
        if (!std::isdigit(static_cast<unsigned char>(digit))) {
            throw UniversityError("National ID must contain only digits.");
        }
    }

    bool hasNonWhitespace = false;

    for (char character : fullName) {
        if (character == ',') {
            throw UniversityError("Full name must not contain a comma.");
        }

        if (!std::isspace(static_cast<unsigned char>(character))) {
            hasNonWhitespace = true;
        }
    }

    if (!hasNonWhitespace) {
        throw UniversityError("Full name must not be empty.");
    }

    if (gender != Gender::M && gender != Gender::F) {
        throw UniversityError("Invalid gender.");
    }

    if (phone.length() != 11 ||
        phone[0] != '0' ||
        phone[1] != '9') {
        throw UniversityError("Phone number must contain 11 digits and start with 09.");
    }

    for (char digit : phone) {
        if (!std::isdigit(static_cast<unsigned char>(digit))) {
            throw UniversityError("Phone number must contain only digits.");
        }
    }

    if (rank <= 0) {
        throw UniversityError("Rank must be a positive integer.");
    }

    int majorIndex = findMajorIndex(majorCode);

    if (majorIndex == -1) {
        throw UniversityError("Invalid major code.");
    }

    Student newStudent(
        nationalId,
        fullName,
        gender,
        phone,
        rank,
        majorCode
    );

    for (int i = 0; i < studentCount; ++i) {
        if (students[i] == newStudent) {
            throw UniversityError("A student with this national ID already exists.");
        }
    }

    if (countActiveStudents(majorCode) >= majors[majorIndex].getCapacity()) {
        throw UniversityError("The selected major has reached its capacity.");
    }

    ensureCapacity();

    students[studentCount] = newStudent;
    ++studentCount;
}

void UniversitySystem::confirmStudent(
    const std::string& nationalId
) {
    int index = findStudentIndex(nationalId);

    if (index == -1) {
        throw UniversityError("Student not found.");
    }

    if (students[index].getStatus() != Status::Registered) {
        throw UniversityError("Only registered students can be confirmed.");
    }

    std::string studentId =
        generateStudentId(students[index].getMajorCode());

    students[index].setStudentId(studentId);
    students[index].setStatus(Status::Confirmed);
}

void UniversitySystem::rejectStudent(
    const std::string& nationalId
) {
    int index = findStudentIndex(nationalId);

    if (index == -1) {
        throw UniversityError("Student not found.");
    }

    Status currentStatus = students[index].getStatus();

    if (currentStatus == Status::Rejected) {
        throw UniversityError("Student has already been rejected.");
    }

    students[index].setStatus(Status::Rejected);
}

const Student* UniversitySystem::findStudent(
    const std::string& nationalId
) const {
    int index = findStudentIndex(nationalId);

    if (index == -1) {
        return nullptr;
    }

    return &students[index];
}

int UniversitySystem::getStudentCount() const {
    return studentCount;
}

const Student& UniversitySystem::getStudent(int index) const {
    if (index < 0 || index >= studentCount) {
        throw UniversityError("Invalid student index.");
    }

    return students[index];
}

int UniversitySystem::buildSections(
    Section sections[MAX_SECTIONS]
) const {
    int sectionCount = 0;

    for (int majorIndex = 0; majorIndex < MAJOR_COUNT; ++majorIndex) {
        int majorCode = majors[majorIndex].getCode();

        // Maximum capacity of one major is 40.
        Student majorStudents[40];
        int confirmedCount = 0;

        for (int i = 0; i < studentCount; ++i) {
            if (students[i].getMajorCode() == majorCode &&
                students[i].getStatus() == Status::Confirmed) {
                majorStudents[confirmedCount] = students[i];
                ++confirmedCount;
            }
        }

        if (confirmedCount == 0) {
            continue;
        }

        for (int i = 0; i < confirmedCount - 1; ++i) {
            for (int j = 0; j < confirmedCount - i - 1; ++j) {
                if (majorStudents[j + 1] < majorStudents[j]) {
                    std::swap(majorStudents[j], majorStudents[j + 1]);
                }
            }
        }

        int groupsForMajor = (confirmedCount + 19) / 20;

        if (sectionCount + groupsForMajor > MAX_SECTIONS) {
            throw UniversityError("Maximum number of sections exceeded.");
        }

        int firstSectionIndex = sectionCount;

        for (int i = 0; i < groupsForMajor; ++i) {
            std::string sectionId =
                std::to_string(majorCode) + "-" +
                static_cast<char>('A' + i);

            sections[sectionCount] = Section(sectionId);
            ++sectionCount;
        }

        for (int i = 0; i < confirmedCount; ++i) {
            int targetSection =
                firstSectionIndex + (i % groupsForMajor);

            try {
                sections[targetSection] += majorStudents[i];
            }
            catch (const std::overflow_error& error) {
                throw UniversityError(error.what());
            }
        }
    }

    return sectionCount;
}

int UniversitySystem::getConfirmedCount(int majorCode) const {
    if (findMajorIndex(majorCode) == -1) {
        throw UniversityError("Invalid major code.");
    }

    int count = 0;

    for (int i = 0; i < studentCount; ++i) {
        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() == Status::Confirmed) {
            ++count;
        }
    }

    return count;
}

double UniversitySystem::getAverageRank(int majorCode) const {
    int count = getConfirmedCount(majorCode);

    if (count == 0) {
        return 0.0;
    }

    int totalRank = 0;

    for (int i = 0; i < studentCount; ++i) {
        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() == Status::Confirmed) {
            totalRank += students[i].getRank();
        }
    }

    return static_cast<double>(totalRank) / count;
}

int UniversitySystem::getBestRank(int majorCode) const {
    if (findMajorIndex(majorCode) == -1) {
        throw UniversityError("Invalid major code.");
    }

    int bestRank = 0;

    for (int i = 0; i < studentCount; ++i) {
        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() == Status::Confirmed) {

            if (bestRank == 0 || students[i].getRank() < bestRank) {
                bestRank = students[i].getRank();
            }
        }
    }

    return bestRank;
}

const Major& UniversitySystem::getMajor(int index) const {
    if (index < 0 || index >= MAJOR_COUNT) {
        throw UniversityError("Invalid major index.");
    }

    return majors[index];
}