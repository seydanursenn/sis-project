#include "Validator.h"
#include <iostream>
#include <string>

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << std::endl;
        passed++;
    } else {
        std::cerr << "[FAIL] " << testName << std::endl;
        failed++;
    }
}

int main() {
    // Blank field tests
    check(Validator::isBlank(""), "Empty field");
    check(Validator::isBlank("   "), "Whitespace-only field");
    check(!Validator::isBlank("Student"), "Non-empty field");

    // Student ID tests
    check(Validator::isValidId("250304502"), "Numeric ID");
    check(Validator::isValidId("TEST002"), "Alphanumeric ID");
    check(!Validator::isValidId(""), "Empty ID");
    check(!Validator::isValidId("123 456"), "ID with spaces");
    check(!Validator::isValidId("ABC@123"), "ID with special characters");
    check(Validator::isValidId(std::string(20, '1')), "Maximum ID length");
    check(!Validator::isValidId(std::string(21, '1')), "ID too long");

    // Name tests
    check(Validator::isValidName("Seyda"), "Valid name");
    check(Validator::isValidName("Seyda Nur"), "Multiple names");
    check(Validator::isValidName("Çağla"), "Turkish name");
    check(Validator::isValidName("Şen"), "Turkish surname");
    check(!Validator::isValidName("Ahmet123"), "Name with numbers");
    check(!Validator::isValidName("Ayse@"), "Name with special characters");
    check(!Validator::isValidName(""), "Empty name");
    check(!Validator::isValidName("😀"), "Name with emoji");

        check(Validator::isValidName("Özge"), "Turkish name with uppercase letter");
    check(Validator::isValidName("Işıl"), "Turkish name with lowercase letters");
    check(Validator::isValidName("Anne-Marie"), "Hyphenated name");
    check(Validator::isValidName("O'Connor"), "Name with apostrophe");
    check(!Validator::isValidName("×"), "Invalid multiplication symbol");
    check(!Validator::isValidName("÷"), "Invalid division symbol");
    check(!Validator::isValidName("Ali  Can"), "Repeated spaces in name");
    check(!Validator::isValidName("-Ali"), "Name starting with hyphen");
    // Email tests
    check(Validator::isValidEmail("student@example.com"), "Valid email");
    check(Validator::isValidEmail("student@stu.fbu.edu.tr"), "University email");
    check(!Validator::isValidEmail("student.com"), "Missing @ symbol");
    check(!Validator::isValidEmail("student@gmail"), "Missing domain extension");
    check(!Validator::isValidEmail("student@@gmail.com"), "Multiple @ symbols");
    check(!Validator::isValidEmail("student name@gmail.com"), "Email with spaces");
    check(!Validator::isValidEmail(""), "Empty email");
    check(!Validator::isValidEmail(std::string(250, 'a') + "@example.com"),
          "Email too long");

    // Complete student validation tests
    Student validStudent{
        "TEST001",
        "Seyda",
        "Sen",
        "Computer Engineering",
        "student@example.com"
    };

    check(Validator::validateStudent(validStudent).empty(),
          "Valid student information");

    Student invalidStudent{"", "", "", "", ""};

    check(Validator::validateStudent(invalidStudent).size() == 5,
          "Multiple invalid fields");

    Student longName = validStudent;
    longName.name = std::string(101, 'A');

    check(!Validator::validateStudent(longName).empty(),
          "Name too long");

    Student longSurname = validStudent;
    longSurname.surname = std::string(101, 'A');

    check(!Validator::validateStudent(longSurname).empty(),
          "Surname too long");

    Student emptyDepartment = validStudent;
    emptyDepartment.department = "   ";

    check(!Validator::validateStudent(emptyDepartment).empty(),
          "Empty department");

    Student longDepartment = validStudent;
    longDepartment.department = std::string(151, 'A');

    check(!Validator::validateStudent(longDepartment).empty(),
          "Department too long");

    Student turkishStudent = validStudent;
    turkishStudent.name = std::string();

    for (int i = 0; i < 100; i++) {
        turkishStudent.name += "Ş";
    }

    check(Validator::validateStudent(turkishStudent).empty(),
          "100-character Turkish name");

    // Test summary
    std::cout << "\n--- Test Summary ---" << std::endl;
    std::cout << "Passed: " << passed << std::endl;
    std::cout << "Failed: " << failed << std::endl;
    std::cout << "Total: " << passed + failed << std::endl;

    return failed == 0 ? 0 : 1;
}