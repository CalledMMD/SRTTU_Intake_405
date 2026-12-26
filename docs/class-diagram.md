# Phase 2 - UML Class Diagram

```mermaid
classDiagram
    direction TB

    class Gender {
        <<enumeration>>
        M
        F
    }

    class Status {
        <<enumeration>>
        Registered
        Confirmed
        Rejected
    }

    class DocumentType {
        <<enumeration>>
        NationalCard
        Diploma
    }

    class Person {
        <<abstract>>
        -string nationalId
        -string fullName
        -string phone
        +Person()
        +virtual ~Person()
        +getNationalId() string
        +getFullName() string
        +getPhone() string
        +getRole()* string
    }

    class Student {
        -Gender gender
        -int rank
        -int majorCode
        -Status status
        -string studentId
        -bool wantsDorm
        -Document* docs[2]
        +Student()
        +Student(const Student&)
        +operator=(const Student&) Student&
        +~Student()
        +getGender() Gender
        +getRank() int
        +getMajorCode() int
        +getStatus() Status
        +getStudentId() string
        +getWantsDorm() bool
        +getDocument(int) Document*
        +hasDocument(int) bool
        +setDocument(DocumentType, string)
        +setDocument(DocumentType, double, int)
        +areDocumentsValid() bool
        +getRole() string
        +operator==(const Student&) bool
        +operator<(const Student&) bool
    }

    class Employee {
        -string employeeCode
        -string password
        +Employee()
        +getEmployeeCode() string
        +setEmployeeCode(string)
        +setPassword(string)
        +authenticate(string, string) bool
        +getRole() string
    }

    class Document {
        <<abstract>>
        +virtual ~Document()
        +getType()* string
        +describe()* string
        +isValid(const Student&)* bool
    }

    class NationalCard {
        -string cardNumber
        +NationalCard(string)
        +getCardNumber() string
        +getType() string
        +describe() string
        +isValid(const Student&) bool
    }

    class Diploma {
        -double average
        -int graduationYear
        +Diploma(double, int)
        +getAverage() double
        +getGraduationYear() int
        +getType() string
        +describe() string
        +isValid(const Student&) bool
    }

    class Major {
        -int code
        -string name
        -int capacity
        +Major()
        +Major(int, string, int)
        +getCode() int
        +getName() string
        +getCapacity() int
    }

    class Section {
        -string sectionId
        -Student students[20]
        -int studentCount
        +Section()
        +Section(string)
        +getSectionId() string
        +getStudentCount() int
        +getCapacity() int
        +isFull() bool
        +getStudent(int) const Student&
        +operator+=(const Student&) Section&
    }

    class Dormitory {
        -string name
        -Gender gender
        -int capacity
        -vector~string~ residentIds
        -vector~string~ waitlistIds
        +Dormitory()
        +Dormitory(string, Gender, int)
        +allocate(const Student[], int)
        +getName() string
        +getGender() Gender
        +getCapacity() int
        +getResidentCount() int
        +getWaitlistCount() int
    }

    class UniversitySystem {
        +static constexpr int MAX_SECTIONS
        -Major majors[3]
        -Dormitory boysDormitory
        -Dormitory girlsDormitory
        -Student* students
        -int studentCount
        -int studentCapacity
        +UniversitySystem()
        +UniversitySystem(const UniversitySystem&)
        +operator=(const UniversitySystem&) UniversitySystem&
        +~UniversitySystem()
        +registerStudent(string, string, Gender, string, int, int, bool)
        +addNationalCard(string, string)
        +addDiploma(string, double, int)
        +confirmStudent(string)
        +rejectStudent(string)
        +findStudent(string) const Student*
        +getStudentCount() int
        +getStudent(int) const Student&
        +buildSections(Section[]) int
        +allocateDormitories()
        +getBoysDormitory() const Dormitory&
        +getGirlsDormitory() const Dormitory&
        +getConfirmedCount(int) int
        +getAverageRank(int) double
        +getBestRank(int) int
        +getMajor(int) const Major&
        -ensureCapacity()
        -generateStudentId(int) string
    }

    class UniversityError {
        -string message
        +UniversityError(string)
        +virtual ~UniversityError()
        +getMessage() const string&
    }

    class InvalidInputError
    class NotFoundError
    class OperationError

    Person <|-- Student
    Person <|-- Employee

    Document <|-- NationalCard
    Document <|-- Diploma

    Student *-- Document : owns documents
    Student --> Gender
    Student --> Status
    Student --> DocumentType

    UniversitySystem *-- Student : dynamic storage
    UniversitySystem *-- Major : manages
    UniversitySystem *-- Dormitory : manages
    UniversitySystem ..> Section : builds

    Section *-- Student : stores students
    Dormitory ..> Student : allocates by rank

    UniversityError <|-- InvalidInputError
    UniversityError <|-- NotFoundError
    UniversityError <|-- OperationError
```