#pragma once
#include <vector>
#include <string>
#include "Student.hpp"

class StudentManager {
private:
    std::vector<Student> students;
    std::string dataFilePath;

    int findIndexByRoll(int rollNo) const;

public:
    StudentManager(const std::string &filePath);

    void loadFromFile();
    void saveToFile() const;

    bool addStudent(const Student &student);
    Student* searchStudent(int rollNo);
    bool deleteStudent(int rollNo);
    bool updateStudent(int rollNo);

    void displayAllStudents() const;
};
