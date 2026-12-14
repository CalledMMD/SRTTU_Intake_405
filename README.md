# SRTTU Intake 405

## University Student Registration and Dormitory Management System

A C++ project developed for the Advanced Programming course at Shahid Rajaee Teacher Training University.

The project is developed in four phases. This repository currently contains the Phase 1 implementation: student registration, admission management, section grouping, and major reports through a console interface.

## Project Information

- **University:** Shahid Rajaee Teacher Training University
- **Course:** Advanced Programming
- **Programming Language:** C++
- **C++ Standard:** C++11
- **Academic Year:** 1405
- **Current Phase:** Phase 1

## Team Members

| Name | Student ID |
|---|---|
| Mohammad Shahpasand | 4041231080 |
| Farzad Hatami | 4041231103 |

## Phase 1 Features

- Student registration and input validation
- National ID uniqueness validation
- Major capacity management
- Student confirmation and rejection
- Automatic student ID generation
- Student search and listing
- Grouping confirmed students into sections
- Sorting students by rank
- Major reports, including confirmed student count, average rank, and best rank
- Exception-based error handling
- Console-based user interface

## Phase 1 Design Constraints

The Phase 1 implementation uses the required basic object-oriented programming concepts, including classes, encapsulation, constructors, const member functions, static members, enumerations, operator overloading, and exception handling.

The following topics are outside the scope of Phase 1 and are not implemented in this version:

- Inheritance and polymorphism
- Dynamic memory allocation using `new` and `delete`
- Templates
- Qt or graphical user interfaces
- File-based data storage

## Repository Structure

```text
SRTTU_Intake_405/
├── console/
│   └── main.cpp
├── core/
│   ├── Major.h
│   ├── Major.cpp
│   ├── Section.h
│   ├── Section.cpp
│   ├── Student.h
│   ├── Student.cpp
│   ├── UniversityError.h
│   ├── UniversityError.cpp
│   ├── UniversitySystem.h
│   └── UniversitySystem.cpp
├── data/
├── docs/
├── gui/
├── .gitignore
└── README.md
```

## Build and Run

Make sure a C++ compiler with C++11 support, such as `g++`, is installed and available in your terminal.

Run the following command from the repository root directory to compile the project:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -Icore console/main.cpp core/Student.cpp core/Major.cpp core/Section.cpp core/UniversityError.cpp core/UniversitySystem.cpp -o SRTTU_Intake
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

Responsible for the data model:

- `Student`
- `Major`
- `Section`
- Related operator overloading
- Independent testing of the data model

### Farzad Hatami

Responsible for system management and console interface:

- `UniversityError`
- `UniversitySystem`
- Registration validation
- Student confirmation and rejection
- Student ID generation
- Section grouping and major reports
- `main.cpp` and console menu

### Joint Responsibilities

- Integration and final review
- README documentation
- UML class diagram
- Final project packaging

## Documentation

The `docs/` directory contains the project's UML class diagram and related documentation.

## Version Control

Git and GitHub are used to manage the source code and development history. Work is organized through feature branches and commits.

---

**Project:** SRTTU Intake 405  
**Course:** Advanced Programming  
**University:** Shahid Rajaee Teacher Training University