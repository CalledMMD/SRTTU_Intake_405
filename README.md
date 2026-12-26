# SRTTU Intake 405

## University Student Registration and Dormitory Management System

A C++ project developed for the Advanced Programming course at Shahid Rajaee Teacher Training University.

The project is planned in four phases. This repository currently contains the Phase 2 implementation, extending the initial student registration and admission system with object-oriented design, document management, dynamic memory management, and dormitory allocation.

## Project Information

- **Project:** SRTTU Intake 405
- **Course:** Advanced Programming
- **University:** Shahid Rajaee Teacher Training University
- **Academic Year:** 1405
- **Current Phase:** Phase 2
- **Programming Language:** C++
- **C++ Standard:** C++11

## Team Members

| Name | Student Number | GitHub Username |
|---|---|---|
| Farzad Hatami | 4041231103 | `farzadhatami` |
| Mohammad Shahpasand | 4041231080 | `CalledMMD` |

## Implemented Features

### 1. Student Registration and Admission

- Student registration with input validation.
- National ID validation and uniqueness checking.
- Personal information and phone number validation.
- Major capacity management.
- Student confirmation and rejection.
- Automatic student ID generation based on major.
- Student search and information retrieval.
- Confirmation only after required documents are valid.

### 2. Document Management

- Abstract `Document` base class.
- Polymorphic `NationalCard` and `Diploma` classes.
- National card number validation against the student's national ID.
- Diploma average validation (12 to 20).
- Graduation year validation (1404 or 1405).
- Document registration and validation through the university system.
- Dynamic document ownership and memory management.

### 3. Dormitory Management

- Separate Lavizan boys' and girls' dormitories.
- Capacity of 20 students for each dormitory.
- Accommodation preference during student registration.
- Allocation only to confirmed students who requested accommodation.
- Gender-based student allocation.
- Priority based on entrance examination rank (lower rank has higher priority).
- Waiting lists for eligible students exceeding dormitory capacity.
- Recalculable allocation without duplicate entries.

### 4. Sections and Major Reports

- Grouping confirmed students into sections.
- Maximum capacity of 20 students per section.
- Sorting students by entrance examination rank.
- Major reports, including:
  - Confirmed student count.
  - Average entrance examination rank.
  - Best entrance examination rank.

### 5. Object-Oriented Design and Error Handling

- Encapsulation and class-based design.
- Abstract `Person` base class.
- `Student` and `Employee` derived classes.
- Abstract `Document` base class.
- Polymorphism through document classes.
- Typed university error hierarchy.
- Constructors, copy constructors, and operator overloading.
- Dynamic student storage.
- Deep copying and copy assignment.
- Rule of Three for classes managing dynamic memory.
- Exception-based error handling.

### 6. User Interface

- Console-based menu.
- Input validation and error handling.
- Student registration and document management.
- Admission operations.
- Section building and major reports.
- Dormitory allocation.

## Repository Structure

```text
SRTTU_Intake_405/
|
|-- console/
|   `-- main.cpp
|
|-- core/
|   |-- Person.h / Person.cpp
|   |-- Employee.h / Employee.cpp
|   |-- Student.h / Student.cpp
|   |-- Document.h / Document.cpp
|   |-- NationalCard.h / NationalCard.cpp
|   |-- Diploma.h / Diploma.cpp
|   |-- Major.h / Major.cpp
|   |-- Section.h / Section.cpp
|   |-- Dormitory.h / Dormitory.cpp
|   |-- UniversityError.h / UniversityError.cpp
|   `-- UniversitySystem.h / UniversitySystem.cpp
|
|-- data/
|
|-- docs/
|   `-- class-diagram.md
|
|-- gui/
|
|-- .gitignore
`-- README.md
```

## Build and Run

Make sure a C++ compiler with C++11 support, such as `g++`, is installed and available in your terminal.

Run the following command from the repository root directory to compile the console application:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -Icore console/main.cpp core/Person.cpp core/Employee.cpp core/Student.cpp core/Document.cpp core/NationalCard.cpp core/Diploma.cpp core/Major.cpp core/Section.cpp core/UniversityError.cpp core/UniversitySystem.cpp core/Dormitory.cpp -o SRTTU_Intake
```

On Windows, run:

```powershell
.\SRTTU_Intake.exe
```

On Linux or macOS, run:

```bash
./SRTTU_Intake
```

## Task Division

### Mohammad Shahpasand

Responsible for the data model and related implementation:

- `Student`
- `Major`
- `Section`
- Related document and data model components
- Operator overloading
- Independent testing of the data model

### Farzad Hatami

Responsible for system management and console integration:

- `Person` and `Employee`
- `Document`, `NationalCard`, and `Diploma` integration
- `UniversityError`
- `UniversitySystem`
- Student registration and validation
- Student confirmation and rejection
- Student ID generation
- Dynamic student storage and deep copying
- Dormitory allocation
- Section grouping and major reports
- `main.cpp` and console menu

### Joint Responsibilities

- Integration and final review
- README documentation
- UML class diagram
- Final project packaging

## Documentation

The `docs/` directory contains the Phase 2 UML class diagram, illustrating the main classes, inheritance relationships, and associations.

## Version Control

Git and GitHub are used to manage the source code and development history.

Development work is organized through feature branches and meaningful commits. Changes are integrated into the main branch through pull requests.

---

**Project:** SRTTU Intake 405  
**Course:** Advanced Programming  
**University:** Shahid Rajaee Teacher Training University