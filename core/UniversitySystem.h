#ifndef UNIVERSITY_SYSTEM_H
#define UNIVERSITY_SYSTEM_H

#include <string>

#include "Student.h"
#include "Major.h"
#include "Section.h"
#include "Dormitory.h"
#include "UniversityError.h"

class UniversitySystem {
public:
    static constexpr int MAX_SECTIONS = 6;

    UniversitySystem();
    UniversitySystem(const UniversitySystem& other);
    UniversitySystem& operator=(const UniversitySystem& other);
    ~UniversitySystem();

    // Student registration
    void registerStudent(
        const std::string& nationalId,
        const std::string& fullName,
        Gender gender,
        const std::string& phone,
        int rank,
        int majorCode,
        bool wantsDorm = false
    );

    // Student document registration
    void addNationalCard(
        const std::string& nationalId,
        const std::string& cardNumber
    );

    void addDiploma(
        const std::string& nationalId,
        double average,
        int graduationYear
    );

    // Confirmation and rejection
    void confirmStudent(const std::string& nationalId);
    void rejectStudent(const std::string& nationalId);

    // Student search and access
    const Student* findStudent(
        const std::string& nationalId
    ) const;

    int getStudentCount() const;
    const Student& getStudent(int index) const;

    // Section grouping
    int buildSections(Section sections[MAX_SECTIONS]) const;

    // Dormitory allocation
    void allocateDormitories();

    const Dormitory& getBoysDormitory() const;
    const Dormitory& getGirlsDormitory() const;

    // Major reports
    int getConfirmedCount(int majorCode) const;
    double getAverageRank(int majorCode) const;
    int getBestRank(int majorCode) const;

    // Major access
    const Major& getMajor(int index) const;

private:
    static constexpr int INITIAL_CAPACITY = 10;
    static constexpr int MAJOR_COUNT = 3;

    Major majors[MAJOR_COUNT];

    Dormitory boysDormitory;
    Dormitory girlsDormitory;

    Student* students;
    int studentCount;
    int studentCapacity;

    static int nextSequence[MAJOR_COUNT];

    int findMajorIndex(int majorCode) const;
    int findStudentIndex(const std::string& nationalId) const;

    int countActiveStudents(int majorCode) const;

    void ensureCapacity();
    void swap(UniversitySystem& other) noexcept;

    std::string generateStudentId(int majorCode);
};

#endif