#include "Student.hpp"
#include <iostream>
#include <sstream>

Student::Student()
    : rollNo(0), age(0), cgpa(0.0) {}

Student::Student(int rollNo, const std::string &name, int age,
                 const std::string &department, double cgpa)
    : rollNo(rollNo), name(name), age(age), department(department), cgpa(cgpa) {}

int Student::getRollNo() const
{
    return rollNo;
}

void Student::setRollNo(int rollNo)
{
    this->rollNo = rollNo;
}

std::string Student::getName() const
{
    return name;
}

void Student::setName(const std::string &name)
{
    this->name = name;
}

int Student::getAge() const
{
    return age;
}

void Student::setAge(int age)
{
    this->age = age;
}

std::string Student::getDepartment() const
{
    return department;
}

void Student::setDepartment(const std::string &department)
{
    this->department = department;
}

double Student::getCgpa() const
{
    return cgpa;
}

void Student::setCgpa(double cgpa)
{
    this->cgpa = cgpa;
}

void Student::display() const
{
    std::cout << "Roll No : " << rollNo << "\n"
              << "Name    : " << name << "\n"
              << "Age     : " << age << "\n"
              << "Dept    : " << department << "\n"
              << "CGPA    : " << cgpa << "\n";
}

std::string Student::toString() const
{
    std::ostringstream oss;
    oss << rollNo << "|"
        << name << "|"
        << age << "|"
        << department << "|"
        << cgpa;
    return oss.str();
}

bool Student::fromString(const std::string &line, Student &outStudent)
{
    std::stringstream ss(line);
    std::string token;

    int roll;
    std::string name;
    int age;
    std::string dept;
    double cgpa;

    if (!std::getline(ss, token, '|'))
        return false;
    try
    {
        roll = std::stoi(token);
    }
    catch (...)
    {
        return false;
    }

    if (!std::getline(ss, name, '|'))
        return false;

    if (!std::getline(ss, token, '|'))
        return false;
    try
    {
        age = std::stoi(token);
    }
    catch (...)
    {
        return false;
    }

    if (!std::getline(ss, dept, '|'))
        return false;

    if (!std::getline(ss, token, '|'))
        return false;
    try
    {
        cgpa = std::stod(token);
    }
    catch (...)
    {
        return false;
    }

    outStudent = Student(roll, name, age, dept, cgpa);
    return true;
}
