# SRTTU Intake 405

## University Student Registration and Dormitory Management System

A C++ project developed for the Advanced Programming course at Shahid Rajaee Teacher Training University.

The project is developed in four phases. The current repository contains the Phase 2 implementation, extending the initial student registration and admission system with document management, dynamic memory management, and dormitory allocation.

## Project Information

- **University:** Shahid Rajaee Teacher Training University
- **Course:** Advanced Programming
- **Programming Language:** C++
- **C++ Standard:** C++11
- **Academic Year:** 1405
- **Current Phase:** Phase 2

## Team Members

| Name | Student ID |
|---|---|
| Mohammad Shahpasand | 4041231080 |
| Farzad Hatami | 4041231103 |

## Features

### Student Registration and Admission

- Student registration with input validation
- National ID uniqueness validation
- Phone number and personal information validation
- Major capacity management
- Student confirmation and rejection
- Automatic student ID generation based on major
- Student search and listing

### Document Management

- National card registration
- Diploma registration
- National card number validation against the student's national ID
- Diploma average validation (12 to 20)
- Graduation year validation (1404 or 1405)
- Student confirmation only after required documents are valid

### Dormitory Management

- Separate boys' and girls' dormitories
- Lavizan boys' and girls' dormitories
- Capacity of 20 students for each dormitory
- Dormitory accommodation preference during student registration
- Allocation limited to confirmed students who requested accommodation
- Gender-based allocation
- Priority based on entrance examination rank (lower rank has higher priority)
- Waiting lists for students exceeding dormitory capacity
- Recalculable allocation without duplicate entries

### Sections and Reports

- Grouping confirmed students into sections
- Sorting students by entrance examination rank
- Major reports, including confirmed student count, average rank, and best rank

### Object-Oriented Design and Error Handling

- Classes and encapsulation
- Constructors and copy constructors
- Operator overloading
- Inheritance and polymorphism
- Dynamic memory allocation and management
- Deep copying and copy assignment
- Exception-based error handling
- Typed university errors

### User Interface

- Console-based menu
- Input validation and error handling
- Student registration, document management, admission operations, reports, and dormitory allocation

## Repository Structure

```text
SRTTU_Intake_405/
|-- console/
|   `-- main.cpp
|-- core/
|   |-- Person.h
|   |-- Person.cpp
|   |-- Employee.h
|   |-- Employee.cpp
|   |-- Student.h
|   |-- Student.cpp
|   |-- Document.h
|   |-- Document.cpp
|   |-- NationalCard.h
|   |-- NationalCard.cpp
|   |-- Diploma.h
|   |-- Diploma.cpp
|   |-- Major.h
|   |-- Major.cpp
|   |-- Section.h
|   |-- Section.cpp
|   |-- Dormitory.h
|   |-- Dormitory.cpp
|   |-- UniversityError.h
|   |-- UniversityError.cpp
|   |-- UniversitySystem.h
|   `-- UniversitySystem.cpp
|-- data/
|-- docs/
|-- gui/
|-- .gitignore
`-- README.md
```

## Build and Run

Make sure a C++ compiler with C++11 support, such as `g++`, is installed and available in your terminal.

Run the following command from the repository root directory to compile the console application:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -Icore console/main.cpp core/Student.cpp core/Person.cpp core/Document.cpp core/NationalCard.cpp core/Diploma.cpp core/Major.cpp core/Section.cpp core/UniversityError.cpp core/UniversitySystem.cpp core/Dormitory.cpp -o SRTTU_Intake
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

The `docs/` directory is intended for the project's UML class diagram and related documentation.

## Version Control

Git and GitHub are used to manage the source code and development history.

Development work is organized through feature branches and meaningful commits. Changes are integrated into the main branch through pull requests.

---

**Project:** SRTTU Intake 405  
**Course:** Advanced Programming  
**University:** Shahid Rajaee Teacher Training University