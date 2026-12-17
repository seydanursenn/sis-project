#include "Database.h"
#include "StudentRepository.h"
#include "Validator.h"
#include "Logger.h"
#include <iostream>
#include <string>
#include <exception>

using namespace std;

int main() {
    Logger::info("Application started");
    try {
        Database db("");
        StudentRepository repository(db);

        cout << "Database connection successful!" << endl;
        Logger::info("Database connection successful");

        string choice;

        while (true) {
            cout << "\n================================" << endl;
            cout << "   Student Information System" << endl;
            cout << "================================" << endl;

            cout << "1. Add Student" << endl;
            cout << "2. List Students" << endl;
            cout << "3. Search Student" << endl;
            cout << "4. Update Student" << endl;
            cout << "5. Delete Student" << endl;
            cout << "0. Exit" << endl;

            cout << "Enter your choice: ";

            if (!getline(cin, choice)) {
                return 0;
            }

            if (choice == "1") {
                Student student;

                cout << "Enter student ID: ";
                if (!getline(cin, student.id))
                    return 0;

                cout << "Enter name: ";
                if (!getline(cin, student.name))
                    return 0;

                cout << "Enter surname: ";
                if (!getline(cin, student.surname))
                    return 0;

                cout << "Enter department: ";
                if (!getline(cin, student.department))
                    return 0;

                cout << "Enter email: ";
                if (!getline(cin, student.email))
                    return 0;

                try {
                    auto errors = Validator::validateStudent(student);

                    if (!errors.empty()) {
                        Logger::warning(
                            "Student creation rejected: invalid input");
                        cout << "\nValidation errors:\n";
                        for (const auto &error : errors) {
                            cout << "- " << error << endl;
                        }

                        continue;
                    }

                    repository.addStudent(student);
                    Logger::info("Student added successfully");
                    cout << "Student added successfully!" << endl;
                } catch (const pqxx::unique_violation &) {
                    Logger::warning(
                        "Student creation rejected: duplicate ID or email");
                    cout << "Student ID or email already exists." << endl;
                } catch (const exception &) {
                    Logger::error("Failed to add student");
                    cout << "Failed to add student." << endl;
                }
            } else if (choice == "2") {
                try {
                    auto students = repository.listStudents();
                    Logger::info("Student list retrieved successfully");

                    if (students.empty()) {
                        cout << "No students found." << endl;
                    } else {
                        cout << "\n--- Student List ---" << endl;

                        for (const auto &student : students) {
                            cout << "ID: " << student.id << endl;
                            cout << "Name: " << student.name << endl;
                            cout << "Surname: " << student.surname << endl;
                            cout << "Department: " << student.department
                                 << endl;
                            cout << "Email: " << student.email << endl;
                            cout << "------------------------" << endl;
                        }

                        cout << "Total students: " << students.size() << endl;
                    }
                } catch (const exception &) {
                    Logger::error("Failed to list students");
                    cout << "Failed to list students." << endl;
                }
            } else if (choice == "3") {
                string id;

                cout << "Enter student ID: ";
                if (!getline(cin, id))
                    return 0;

                try {
                    if (!Validator::isValidId(id)) {
                        Logger::warning("Student search rejected: invalid ID");
                        cout << "Invalid student ID." << endl;
                        continue;
                    }

                    auto student = repository.findStudent(id);

                    if (student.has_value()) {
                        Logger::info("Student found successfully");
                        cout << "\n--- Student Found ---" << endl;
                        cout << "ID: " << student->id << endl;
                        cout << "Name: " << student->name << endl;
                        cout << "Surname: " << student->surname << endl;
                        cout << "Department: " << student->department << endl;
                        cout << "Email: " << student->email << endl;
                    } else {
                        Logger::warning("Student search: student not found");
                        cout << "Student not found." << endl;
                    }
                } catch (const exception &) {
                    Logger::error("Failed to search for student");
                    cout << "Failed to search for student." << endl;
                }
            } else if (choice == "4") {
                Student student;

                cout << "Enter student ID: ";
                if (!getline(cin, student.id))
                    return 0;

                try {
                    if (!Validator::isValidId(student.id)) {
                        Logger::warning("Student update rejected: invalid ID");
                        cout << "Invalid student ID." << endl;
                        continue;
                    }
                    if (!repository.findStudent(student.id).has_value()) {
                        Logger::warning("Student update: student not found");
                        cout << "Student not found." << endl;
                        continue;
                    }

                    cout << "Enter new name: ";
                    if (!getline(cin, student.name))
                        return 0;

                    cout << "Enter new surname: ";
                    if (!getline(cin, student.surname))
                        return 0;

                    cout << "Enter new department: ";
                    if (!getline(cin, student.department))
                        return 0;

                    cout << "Enter new email: ";
                    if (!getline(cin, student.email))
                        return 0;

                    auto errors = Validator::validateStudent(student);

                    if (!errors.empty()) {
                        Logger::warning(
                            "Student update rejected: invalid input");
                        cout << "\nValidation errors:\n";

                        for (const auto &error : errors) {
                            cout << "- " << error << endl;
                        }

                        continue;
                    }
                    if (repository.updateStudent(student)) {
                        Logger::info("Student updated successfully");
                        cout << "Student updated successfully!" << endl;
                    } else {
                        Logger::warning("Student update: student not found");
                        cout << "Student not found." << endl;
                    }
                } catch (const pqxx::unique_violation &) {
                    Logger::warning("Student update rejected: duplicate email");
                    cout << "Email already exists." << endl;
                } catch (const exception &) {
                    Logger::error("Failed to update student");
                    cout << "Failed to update student." << endl;
                }
            } else if (choice == "5") {
                string id;

                cout << "Enter student ID: ";
                if (!getline(cin, id))
                    return 0;

                try {
                    if (!Validator::isValidId(id)) {
                        Logger::warning(
                            "Student deletion rejected: invalid ID");
                        cout << "Invalid student ID." << endl;
                        continue;
                    }
                    auto student = repository.findStudent(id);
                    if (!student.has_value()) {
                        Logger::warning("Student deletion: student not found");
                        cout << "Student not found." << endl;
                        continue;
                    }

                    cout << "Student: " << student->name << " "
                         << student->surname << endl;

                    string confirmation;

                    cout << "Are you sure you want to delete this student? "
                            "(y/n): ";
                    if (!getline(cin, confirmation))
                        return 0;

                    if (confirmation == "y" || confirmation == "Y") {
                        if (repository.deleteStudent(id)) {
                            Logger::info("Student deleted successfully");
                            cout << "Student deleted successfully!" << endl;
                        } else {
                            Logger::warning(
                                "Student deletion: student not found");
                            cout << "Student not found." << endl;
                        }
                    } else {
                        Logger::info("Student deletion cancelled by user");
                        cout << "Deletion cancelled." << endl;
                    }
                } catch (const exception &) {
                    Logger::error("Failed to delete student");
                    cout << "Failed to delete student." << endl;
                }
            } else if (choice == "0") {
                Logger::info("Application closed normally");
                cout << "Goodbye!" << endl;
                return 0;
            } else {
                Logger::warning("Invalid menu choice");
                cout << "Invalid choice. Try again." << endl;
            }
        }

    } catch (const exception &) {
        Logger::error("Database connection or application error");
        cerr << "Database connection or application error!" << endl;
        return 1;
    }
}