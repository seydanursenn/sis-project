#include "Database.h"
#include "StudentRepository.h"
#include <iostream>
#include <string>
#include <exception>

using namespace std;

int main() {
    try {
        Database db("");
        StudentRepository repository(db);

        cout << "Database connection successful!" << endl;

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
                cout << "Add Student selected." << endl;
            }
            else if (choice == "2") {
                cout << "List Students selected." << endl;
            }
            else if (choice == "3") {
                cout << "Search Student selected." << endl;
            }
            else if (choice == "4") {
                cout << "Update Student selected." << endl;
            }
            else if (choice == "5") {
                cout << "Delete Student selected." << endl;
            }
            else if (choice == "0") {
                cout << "Goodbye!" << endl;
                return 0;
            }
            else {
                cout << "Invalid choice. Try again." << endl;
            }
        }

    } catch (const exception&) {
        cerr << "Database connection or application error!" << endl;
        return 1;
    }
}