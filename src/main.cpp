#include <iostream>
#include <limits>

using namespace std;

int main() {
    int choice;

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

        if (!(cin >> choice)) {
            if (cin.eof()) {
                return 0;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Add Student selected." << endl;
                break;

            case 2:
                cout << "List Students selected." << endl;
                break;

            case 3:
                cout << "Search Student selected." << endl;
                break;

            case 4:
                cout << "Update Student selected." << endl;
                break;

            case 5:
                cout << "Delete Student selected." << endl;
                break;

            case 0:
                cout << "Goodbye!" << endl;
                return 0;

            default:
                cout << "Invalid choice. Try again." << endl;
        }
    }
}