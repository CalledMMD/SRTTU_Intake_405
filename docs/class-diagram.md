

classDiagram

&#x20;   class Gender {

&#x20;       <<enumeration>>

&#x20;       M

&#x20;       F

&#x20;   }



&#x20;   class Status {

&#x20;       <<enumeration>>

&#x20;       Registered

&#x20;       Confirmed

&#x20;       Rejected

&#x20;   }



&#x20;   class Student {

&#x20;       -string nationalId

&#x20;       -string fullName

&#x20;       -Gender gender

&#x20;       -string phone

&#x20;       -int rank

&#x20;       -int majorCode

&#x20;       -Status status

&#x20;       -string studentId

&#x20;       +Student()

&#x20;       +Student(nationalId, fullName, gender, phone, rank, majorCode)

&#x20;       +getNationalId() string

&#x20;       +getFullName() string

&#x20;       +getGender() Gender

&#x20;       +getPhone() string

&#x20;       +getRank() int

&#x20;       +getMajorCode() int

&#x20;       +getStatus() Status

&#x20;       +getStudentId() string

&#x20;       +setNationalId(nationalId) void

&#x20;       +setFullName(fullName) void

&#x20;       +setGender(gender) void

&#x20;       +setPhone(phone) void

&#x20;       +setRank(rank) void

&#x20;       +setMajorCode(majorCode) void

&#x20;       +setStatus(status) void

&#x20;       +setStudentId(studentId) void

&#x20;       +operator==(other) bool

&#x20;       +operator<(other) bool

&#x20;       +operator<<(out, student) ostream

&#x20;   }



&#x20;   class Major {

&#x20;       -int code

&#x20;       -string name

&#x20;       -int capacity

&#x20;       +Major()

&#x20;       +Major(code, name, capacity)

&#x20;       +getCode() int

&#x20;       +getName() string

&#x20;       +getCapacity() int

&#x20;       +setCode(code) void

&#x20;       +setName(name) void

&#x20;       +setCapacity(capacity) void

&#x20;   }



&#x20;   class Section {

&#x20;       -int CAPACITY$

&#x20;       -string sectionId

&#x20;       -Student students\[20]

&#x20;       -int studentCount

&#x20;       +Section()

&#x20;       +Section(sectionId)

&#x20;       +getSectionId() string

&#x20;       +getStudentCount() int

&#x20;       +getCapacity() int

&#x20;       +isFull() bool

&#x20;       +getStudent(index) Student

&#x20;       +operator+=(student) Section

&#x20;   }



&#x20;   class UniversityError {

&#x20;       -string message

&#x20;       +UniversityError(message)

&#x20;       +getMessage() string

&#x20;   }



&#x20;   class UniversitySystem {

&#x20;       +int MAX\_SECTIONS$

&#x20;       -int MAX\_STUDENTS$

&#x20;       -int MAJOR\_COUNT$

&#x20;       -Major majors\[3]

&#x20;       -Student students\[100]

&#x20;       -int studentCount

&#x20;       -int nextSequence\[3]$

&#x20;       +UniversitySystem()

&#x20;       +registerStudent(...) void

&#x20;       +confirmStudent(nationalId) void

&#x20;       +rejectStudent(nationalId) void

&#x20;       +findStudent(nationalId) Student

&#x20;       +getStudentCount() int

&#x20;       +getStudent(index) Student

&#x20;       +buildSections(sections) int

&#x20;       +getConfirmedCount(majorCode) int

&#x20;       +getAverageRank(majorCode) double

&#x20;       +getBestRank(majorCode) int

&#x20;       +getMajor(index) Major

&#x20;       -findMajorIndex(majorCode) int

&#x20;       -findStudentIndex(nationalId) int

&#x20;       -countActiveStudents(majorCode) int

&#x20;       -generateStudentId(majorCode) string

&#x20;   }



&#x20;   Student --> Gender

&#x20;   Student --> Status

&#x20;   Section "1" \*-- "0..20" Student : contains

&#x20;   UniversitySystem "1" \*-- "0..100" Student : manages

&#x20;   UniversitySystem "1" \*-- "3" Major : manages

&#x20;   UniversitySystem ..> Section : builds

&#x20;   UniversitySystem ..> UniversityError : throws
