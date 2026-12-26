#include "UniversitySystem.h"

#include <iostream>
#include <string>
#include <sstream>
#include <exception>
#include <ios>

// Read an integer safely without leaving cin in a failed state.
int readInt(const std::string& prompt) {
    std::string input;

    while (true) {
        std::cout << prompt;

        if (!std::getline(std::cin, input)) {
            throw std::ios_base::failure("Input stream closed.");
        }

        std::stringstream stream(input);
        int value;
        char extra;

        if (stream >> value && !(stream >> extra)) {
            return value;
        }

        std::cout << "Invalid input. Please enter an integer.\n";
    }
}

// Read a floating-point number safely.
double readDouble(const std::string& prompt) {
    std::string input;

    while (true) {
        std::cout << prompt;

        if (!std::getline(std::cin, input)) {
            throw std::ios_base::failure("Input stream closed.");
        }

        std::stringstream stream(input);
        double value;
        char extra;

        if (stream >> value && !(stream >> extra)) {
            return value;
        }

        std::cout << "Invalid input. Please enter a number.\n";
    }
}

std::string readLine(const std::string& prompt) {
    std::string value;

    std::cout << prompt;

    if (!std::getline(std::cin, value)) {
        throw std::ios_base::failure("Input stream closed.");
    }

    return value;
}

Gender readGender() {
    while (true) {
        std::string input = readLine("Gender (M/F): ");

        if (input == "M" || input == "m") {
            return Gender::M;
        }

        if (input == "F" || input == "f") {
            return Gender::F;
        }

        std::cout << "Invalid gender. Enter M or F.\n";
    }
}

bool readYesNo(const std::string& prompt) {
    while (true) {
        std::string input = readLine(prompt);

        if (input == "Y" || input == "y") {
            return true;
        }

        if (input == "N" || input == "n") {
            return false;
        }

        std::cout << "Invalid input. Enter Y or N.\n";
    }
}

void showMenu() {
    std::cout << "\n============================================\n";
    std::cout << " SRTTU University Intake System (405)\n";
    std::cout << "============================================\n";
    std::cout << "1. Register Student\n";
    std::cout << "2. Confirm / Reject Student\n";
    std::cout << "3. Search & List Students\n";
    std::cout << "4. Build & Show Sections\n";
    std::cout << "5. Major Report\n";
    std::cout << "6. Add Student Document\n";
    std::cout << "7. Allocate Lavizan Dorms\n";
    std::cout << "0. Exit\n";
    std::cout << "--------------------------------------------\n";
}

void registerStudent(UniversitySystem& system) {
    std::cout << "\n--- Register Student ---\n";

    std::string nationalId = readLine("National ID: ");
    std::string fullName = readLine("Full name: ");
    Gender gender = readGender();
    std::string phone = readLine("Phone number: ");
    int rank = readInt("Entrance exam rank: ");
    int majorCode = readInt("Major code (11, 12, 13): ");

    bool wantsDorm = readYesNo(
        "Do you want dormitory accommodation? (Y/N): "
    );

    system.registerStudent(
        nationalId,
        fullName,
        gender,
        phone,
        rank,
        majorCode,
        wantsDorm
    );

    std::cout << "Student registered successfully.\n";
}

void confirmOrRejectStudent(UniversitySystem& system) {
    std::cout << "\n--- Confirm / Reject Student ---\n";

    std::string nationalId = readLine("National ID: ");

    const Student* student = system.findStudent(nationalId);

    if (student == nullptr) {
        std::cout << "Student not found.\n";
        return;
    }

    std::cout << "\nStudent information:\n";
    std::cout << *student << '\n';

    std::cout << "\n1. Confirm Student\n";
    std::cout << "2. Reject Student\n";

    int choice = readInt("Select operation: ");

    if (choice == 1) {
        system.confirmStudent(nationalId);

        const Student* updatedStudent =
            system.findStudent(nationalId);

        std::cout << "Student confirmed successfully.\n";
        std::cout << "Student ID: "
                  << updatedStudent->getStudentId() << '\n';
    }
    else if (choice == 2) {
        system.rejectStudent(nationalId);
        std::cout << "Student rejected successfully.\n";
    }
    else {
        std::cout << "Invalid operation.\n";
    }
}

void addStudentDocument(UniversitySystem& system) {
    std::cout << "\n--- Add Student Document ---\n";

    std::string nationalId = readLine("Student National ID: ");

    const Student* student = system.findStudent(nationalId);

    if (student == nullptr) {
        std::cout << "Student not found.\n";
        return;
    }

    std::cout << "\nStudent information:\n";
    std::cout << *student << '\n';

    std::cout << "\n1. Add National Card\n";
    std::cout << "2. Add Diploma\n";

    int choice = readInt("Select document type: ");

    if (choice == 1) {
        std::string cardNumber =
            readLine("National Card Number: ");

        system.addNationalCard(nationalId, cardNumber);

        std::cout << "National card registered successfully.\n";
    }
    else if (choice == 2) {
        double average = readDouble("Diploma Average: ");
        int graduationYear = readInt("Graduation Year: ");

        system.addDiploma(
            nationalId,
            average,
            graduationYear
        );

        std::cout << "Diploma registered successfully.\n";
    }
    else {
        std::cout << "Invalid document type.\n";
    }
}

void searchStudent(UniversitySystem& system) {
    std::cout << "\n--- Search Student ---\n";

    std::string nationalId = readLine("Enter National ID: ");

    const Student* student = system.findStudent(nationalId);

    if (student == nullptr) {
        std::cout << "Student not found.\n";
        return;
    }

    std::cout << "\nStudent information:\n";
    std::cout << *student << '\n';
}

void listStudents(const UniversitySystem& system) {
    std::cout << "\n--- Student List ---\n";

    if (system.getStudentCount() == 0) {
        std::cout << "No students registered.\n";
        return;
    }

    for (int i = 0; i < system.getStudentCount(); ++i) {
        std::cout << i + 1 << ". "
                  << system.getStudent(i) << '\n';
    }

    std::cout << "\nTotal students: "
              << system.getStudentCount() << '\n';
}

void searchAndListStudents(UniversitySystem& system) {
    std::cout << "\n--- Search & List Students ---\n";
    std::cout << "1. Search by National ID\n";
    std::cout << "2. List All Students\n";

    int choice = readInt("Select operation: ");

    if (choice == 1) {
        searchStudent(system);
    }
    else if (choice == 2) {
        listStudents(system);
    }
    else {
        std::cout << "Invalid operation.\n";
    }
}

void buildAndShowSections(const UniversitySystem& system) {
    std::cout << "\n--- Build & Show Sections ---\n";

    Section sections[UniversitySystem::MAX_SECTIONS];

    int sectionCount = system.buildSections(sections);

    if (sectionCount == 0) {
        std::cout << "No confirmed students available for grouping.\n";
        return;
    }

    for (int i = 0; i < sectionCount; ++i) {
        std::cout << "\nSection: "
                  << sections[i].getSectionId()
                  << " ("
                  << sections[i].getStudentCount()
                  << "/"
                  << sections[i].getCapacity()
                  << ")\n";

        for (int j = 0;
             j < sections[i].getStudentCount();
             ++j) {
            std::cout << "  "
                      << sections[i].getStudent(j)
                      << '\n';
        }
    }

    std::cout << "\nTotal sections created: "
              << sectionCount << '\n';
}

void showDormitory(
    const UniversitySystem& system,
    const Dormitory& dormitory
) {
    std::cout << "\n============================================\n";
    std::cout << dormitory.getName() << '\n';
    std::cout << "============================================\n";

    std::cout << "Capacity: "
              << dormitory.getCapacity() << '\n';

    std::cout << "Accepted students: "
              << dormitory.getResidentCount() << '\n';

    const std::vector<std::string>& residentIds =
        dormitory.getResidentIds();

    if (residentIds.empty()) {
        std::cout << "No students accepted.\n";
    }
    else {
        std::cout << "\n--- Accepted Students ---\n";

        for (std::size_t i = 0; i < residentIds.size(); ++i) {
            const Student* student =
                system.findStudent(residentIds[i]);

            if (student != nullptr) {
                std::cout << i + 1 << ". "
                          << student->getFullName()
                          << " | National ID: "
                          << student->getNationalId()
                          << " | Rank: "
                          << student->getRank()
                          << " | Student ID: "
                          << student->getStudentId()
                          << '\n';
            }
        }
    }

    std::cout << "\nWaitlist students: "
              << dormitory.getWaitlistCount() << '\n';

    const std::vector<std::string>& waitlistIds =
        dormitory.getWaitlistIds();

    if (waitlistIds.empty()) {
        std::cout << "No students on the waitlist.\n";
    }
    else {
        std::cout << "\n--- Waiting List ---\n";

        for (std::size_t i = 0; i < waitlistIds.size(); ++i) {
            const Student* student =
                system.findStudent(waitlistIds[i]);

            if (student != nullptr) {
                std::cout << i + 1 << ". "
                          << student->getFullName()
                          << " | National ID: "
                          << student->getNationalId()
                          << " | Rank: "
                          << student->getRank()
                          << '\n';
            }
        }
    }
}

void allocateLavizanDorms(UniversitySystem& system) {
    std::cout << "\n--- Lavizan Dormitory Allocation ---\n";

    system.allocateDormitories();

    std::cout << "\nDormitory allocation completed.\n";

    showDormitory(system, system.getBoysDormitory());
    showDormitory(system, system.getGirlsDormitory());
}

void showMajorReport(const UniversitySystem& system) {
    std::cout << "\n--- Major Report ---\n";

    for (int i = 0; i < 3; ++i) {
        const Major& major = system.getMajor(i);

        int confirmedCount =
            system.getConfirmedCount(major.getCode());

        double averageRank =
            system.getAverageRank(major.getCode());

        int bestRank =
            system.getBestRank(major.getCode());

        std::cout << "\nMajor: "
                  << major.getName()
                  << " ("
                  << major.getCode()
                  << ")\n";

        std::cout << "Confirmed students: "
                  << confirmedCount << '\n';

        if (confirmedCount == 0) {
            std::cout << "Average rank: N/A\n";
            std::cout << "Best rank: N/A\n";
        }
        else {
            std::cout << "Average rank: "
                      << averageRank << '\n';

            std::cout << "Best rank: "
                      << bestRank << '\n';
        }
    }
}

int main() {
    UniversitySystem system;

    bool running = true;

    std::cout << "=== SRTTU University Intake System (405) ===\n";

    while (running) {
        showMenu();

        try {
            int choice = readInt("Enter your choice: ");

            switch (choice) {
                case 1:
                    registerStudent(system);
                    break;

                case 2:
                    confirmOrRejectStudent(system);
                    break;

                case 3:
                    searchAndListStudents(system);
                    break;

                case 4:
                    buildAndShowSections(system);
                    break;

                case 5:
                    showMajorReport(system);
                    break;

                case 6:
                    addStudentDocument(system);
                    break;

                case 7:
                    allocateLavizanDorms(system);
                    break;

                case 0:
                    running = false;
                    std::cout << "Exiting the system. Goodbye!\n";
                    break;

                default:
                    std::cout << "Invalid menu option. Try again.\n";
                    break;
            }
        }
        catch (const UniversityError& error) {
            std::cout << "\nOperation failed: "
                      << error.getMessage() << '\n';
        }
        catch (const std::ios_base::failure&) {
            std::cout << "\nInput stream closed. Exiting...\n";
            running = false;
        }
        catch (const std::exception& error) {
            std::cout << "\nUnexpected error: "
                      << error.what() << '\n';
        }
    }

    return 0;
}