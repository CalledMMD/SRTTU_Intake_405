#ifndef MAJOR_H
#define MAJOR_H

#include <string>

class UniversitySystem;

class Major {
private:
    int code;
    std::string name;
    int capacity;

    void swap(Major& other) noexcept;

    friend class UniversitySystem;

public:
    Major();
    Major(int code, const std::string& name, int capacity);

    int getCode() const;
    std::string getName() const;
    int getCapacity() const;

    void setCode(int code);
    void setName(const std::string& name);
    void setCapacity(int capacity);
};

#endif