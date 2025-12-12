#pragma once
#include <string>

class Student
{
private:
    int rollNo;
    std::string name;
    int age;
    std::string department;
    double cgpa;

public:
    Student();
    Student(int rollNo, const std::string &name, int age,
            const std::string &department, double cgpa);

    int getRollNo() const;
    void setRollNo(int rollNo);

    std::string getName() const;
    void setName(const std::string &name);

    int getAge() const;
    void setAge(int age);

    std::string getDepartment() const;
    void setDepartment(const std::string &department);

    double getCgpa() const;
    void setCgpa(double cgpa);

    void display() const;

    // Convert student to a single line string (for file saving)
    std::string toString() const;

    // Create student from a line string (for file reading)
    static bool fromString(const std::string &line, Student &outStudent);
};
