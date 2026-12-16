#include "Validator.h"
#include <algorithm>
#include <cctype>
#include <regex>
namespace {
    std::size_t characterCount(const std::string& value) {
        std::size_t count = 0;

        for (unsigned char c : value) {
            if ((c & 0xC0) != 0x80) {
                count++;
            }
        }

        return count;
    }
}

bool Validator::isBlank(const std::string& value) {
    return std::all_of(
        value.begin(),
        value.end(),
        [](unsigned char c) {
            return std::isspace(c) != 0;
        }
    );
}
bool Validator::isValidId(const std::string& id) {
    if (isBlank(id) || id.length() > 20) {
        return false;
    }

    return std::all_of(
        id.begin(),
        id.end(),
        [](unsigned char c) {
            return std::isalnum(c) != 0;
        }
    );
}
bool Validator::isValidName(const std::string& name) {
    if (isBlank(name)) {
        return false;
    }

  static const std::regex pattern(
    R"(^(?:[A-Za-z]|Ç|Ğ|İ|Ö|Ş|Ü|ç|ğ|ı|ö|ş|ü)+(?:[ '-](?:[A-Za-z]|Ç|Ğ|İ|Ö|Ş|Ü|ç|ğ|ı|ö|ş|ü)+)*$)"
);

    return std::regex_match(name, pattern);
}
bool Validator::isValidEmail(const std::string& email) {
    if (isBlank(email) || email.length() > 255) {
        return false;
    }

    static const std::regex pattern(
        R"(^[A-Za-z0-9_%+-]+(\.[A-Za-z0-9_%+-]+)*@([A-Za-z0-9]([A-Za-z0-9-]*[A-Za-z0-9])?\.)+[A-Za-z]{2,}$)"
    );

    return std::regex_match(email, pattern);
}
std::vector<std::string> Validator::validateStudent(
    const Student& student
) {
    std::vector<std::string> errors;

    if (!isValidId(student.id)) {
        errors.push_back("Invalid student ID.");
    }

    if (!isValidName(student.name)) {
        errors.push_back("Invalid student name.");
    } else if (characterCount(student.name) > 100) {
        errors.push_back("Name is too long.");
    }

    if (!isValidName(student.surname)) {
        errors.push_back("Invalid student surname.");
    } else if (characterCount(student.surname) > 100) {
        errors.push_back("Surname is too long.");
    }

    if (isBlank(student.department)) {
        errors.push_back("Department cannot be empty.");
    } else if (characterCount(student.department) > 150) {
        errors.push_back("Department is too long.");
    }

    if (!isValidEmail(student.email)) {
        errors.push_back("Invalid email address.");
    }

    return errors;
}