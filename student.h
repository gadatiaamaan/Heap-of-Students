#ifndef STUDENT_H
#define STUDENT_H

#include "address.h"
#include "date.h"

#include <istream>
#include <string>
#include <vector>

struct Student {
    std::string lastName;
    std::string firstName;
    Address address;
    Date birthday;
    Date graduation;
    double gpa;
    int creditHours;

    // Reads one line of a students file. Throws std::invalid_argument with a
    // message that names the field with the problem.
    static Student parse(const std::string& line);
};

struct StudentFile {
    std::vector<Student> students;
    std::vector<std::string> problems;  // One message for each line that was skipped
};

// Reads one student from each line, and skips any that aren't valid
StudentFile readStudents(std::istream& in);

// Splits a line at its commas, except for those inside double quotes
std::vector<std::string> splitFields(const std::string& line);

#endif
