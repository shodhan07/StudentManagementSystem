#include "StudentManager.hpp"
#include <fstream>
#include <iostream>
#include <sstream>


StudentManager::StudentManager(const std::string &filePath)
    : dataFilePath(filePath) {
}

int StudentManager::findIndexByRoll(int rollNo) const {
    for (std::size_t i = 0; i < students.size(); ++i) {
        if (students[i].getRollNo() == rollNo) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void StudentManager::loadFromFile() {
    students.clear();
    std::ifstream in(dataFilePath.c_str());
    if (!in.is_open()) {
        // No file yet, that's okay
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        Student s;
        if (Student::fromString(line, s)) {
            students.push_back(s);
        }
    }
}

void StudentManager::saveToFile() const {
    std::ofstream out(dataFilePath.c_str());
    if (!out.is_open()) {
        std::cout << "Error: Could not open file for writing: " << dataFilePath << "\n";
        return;
    }

    for (std::size_t i = 0; i < students.size(); ++i) {
        out << students[i].toString() << "\n";
    }
}

bool StudentManager::addStudent(const Student &student) {
    if (findIndexByRoll(student.getRollNo()) != -1) {
        std::cout << "A student with this roll number already exists.\n";
        return false;
    }
    students.push_back(student);
    std::cout << "Student added successfully.\n";
    return true;
}

Student* StudentManager::searchStudent(int rollNo) {
    int index = findIndexByRoll(rollNo);
    if (index == -1) {
        return 0;
    }
    return &students[index];
}

bool StudentManager::deleteStudent(int rollNo) {
    int index = findIndexByRoll(rollNo);
    if (index == -1) {
        std::cout << "Student not found.\n";
        return false;
    }
    students.erase(students.begin() + index);
    std::cout << "Student deleted successfully.\n";
    return true;
}

bool StudentManager::updateStudent(int rollNo) {
    Student* s = searchStudent(rollNo);
    if (s == 0) {
        std::cout << "Student not found.\n";
        return false;
    }

    std::cout << "Current details:\n";
    s->display();

    std::cout << "\nEnter new details (leave -1 or empty to keep old value).\n";

    int newAge;
    double newCgpa;
    std::string newName, newDept;
    std::string input;

    std::cin.ignore();

    std::cout << "New name (press Enter to keep \"" << s->getName() << "\"): ";
    std::getline(std::cin, newName);
    if (!newName.empty()) {
        s->setName(newName);
    }

    std::cout << "New department (press Enter to keep \"" << s->getDepartment() << "\"): ";
    std::getline(std::cin, newDept);
    if (!newDept.empty()) {
        s->setDepartment(newDept);
    }

    std::cout << "New age (enter -1 to keep " << s->getAge() << "): ";
    std::getline(std::cin, input);
    if (!input.empty()) {
        std::stringstream ss(input);
        if (ss >> newAge && newAge != -1) {
            s->setAge(newAge);
        }
    }

    std::cout << "New CGPA (enter -1 to keep " << s->getCgpa() << "): ";
    std::getline(std::cin, input);
    if (!input.empty()) {
        std::stringstream ss2(input);
        if (ss2 >> newCgpa && newCgpa != -1.0) {
            s->setCgpa(newCgpa);
        }
    }

    std::cout << "Student updated successfully.\n";
    return true;
}

void StudentManager::displayAllStudents() const {
    if (students.empty()) {
        std::cout << "No students available.\n";
        return;
    }

    std::cout << "\n===== Student List =====\n";
    for (std::size_t i = 0; i < students.size(); ++i) {
        std::cout << "--------------------------\n";
        students[i].display();
    }
    std::cout << "--------------------------\n";
}
