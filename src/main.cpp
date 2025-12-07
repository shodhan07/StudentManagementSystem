#include <iostream>
#include <limits>
#include "StudentManager.hpp"

static void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

Student readStudentFromUser() {
    int rollNo;
    std::string name;
    int age;
    std::string department;
    double cgpa;

    std::cout << "Enter roll number: ";
    while (!(std::cin >> rollNo)) {
        std::cout << "Invalid roll number. Try again: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    std::cout << "Enter name: ";
    std::getline(std::cin, name);

    std::cout << "Enter age: ";
    while (!(std::cin >> age) || age <= 0) {
        std::cout << "Invalid age. Enter a positive integer: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    std::cout << "Enter department: ";
    std::getline(std::cin, department);

    std::cout << "Enter CGPA: ";
    while (!(std::cin >> cgpa) || cgpa < 0.0 || cgpa > 10.0) {
        std::cout << "Invalid CGPA. Enter value between 0 and 10: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    Student s(rollNo, name, age, department, cgpa);
    return s;
}

int main() {
    // data/students.txt is relative to where you run the program (project root)
    StudentManager manager("data/students.txt");

    manager.loadFromFile();

    int choice;
    do {
        std::cout << "\n===== Student Management System =====\n";
        std::cout << "1. Add Student\n";
        std::cout << "2. View All Students\n";
        std::cout << "3. Search Student\n";
        std::cout << "4. Update Student\n";
        std::cout << "5. Delete Student\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: {
                Student s = readStudentFromUser();
                if (manager.addStudent(s)) {
                    manager.saveToFile();
                }
                break;
            }
            case 2:
                manager.displayAllStudents();
                break;

            case 3: {
                int roll;
                std::cout << "Enter roll number to search: ";
                if (!(std::cin >> roll)) {
                    std::cout << "Invalid roll number.\n";
                    clearInputBuffer();
                    break;
                }
                Student* s = manager.searchStudent(roll);
                if (s == 0) {
                    std::cout << "Student not found.\n";
                } else {
                    std::cout << "Student found:\n";
                    s->display();
                }
                break;
            }

            case 4: {
                int roll;
                std::cout << "Enter roll number to update: ";
                if (!(std::cin >> roll)) {
                    std::cout << "Invalid roll number.\n";
                    clearInputBuffer();
                    break;
                }
                if (manager.updateStudent(roll)) {
                    manager.saveToFile();
                }
                break;
            }

            case 5: {
                int roll;
                std::cout << "Enter roll number to delete: ";
                if (!(std::cin >> roll)) {
                    std::cout << "Invalid roll number.\n";
                    clearInputBuffer();
                    break;
                }
                if (manager.deleteStudent(roll)) {
                    manager.saveToFile();
                }
                break;
            }

            case 0:
                std::cout << "Exiting...\n";
                break;

            default:
                std::cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}
