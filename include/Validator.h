#ifndef VALIDATOR_H
#define VALIDATOR_H

#include "Student.h"
#include <string>
#include <vector>

class Validator {
public:
    static bool isBlank(const std::string& value);

    static bool isValidId(const std::string& id);

    static bool isValidName(const std::string& name);

    static bool isValidEmail(const std::string& email);

    static std::vector<std::string> validateStudent(
        const Student& student
    );
};

#endif