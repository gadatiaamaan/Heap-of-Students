#include "student.h"

#include <cstddef>
#include <stdexcept>

namespace {

constexpr std::size_t kFieldCount = 11;

// Runs one of the functions that read a field, and adds its name to any error
template <typename Parse>
auto readField(const std::string& name, const std::string& text, Parse parse) {
    try {
        return parse(text);
    } catch (const std::invalid_argument& error) {
        throw std::invalid_argument(name + " \"" + text + "\" is " + error.what());
    }
}

std::string parseRequired(const std::string& text) {
    if (text.empty()) {
        throw std::invalid_argument("missing");
    }
    return text;
}

double parseGpa(const std::string& text) {
    const std::string message = "not a number from 0 to 4";
    const bool hasDigit = text.find_first_of("0123456789") != std::string::npos;
    const bool hasOther = text.find_first_not_of("0123456789.") != std::string::npos;
    if (!hasDigit || hasOther || text.size() > 10 || text.find('.') != text.rfind('.')) {
        throw std::invalid_argument(message);
    }
    const double gpa = std::stod(text);
    if (gpa > 4) {
        throw std::invalid_argument(message);
    }
    return gpa;
}

int parseCreditHours(const std::string& text) {
    if (text.empty() || text.size() > 3 || text.find_first_not_of("0123456789") != std::string::npos) {
        throw std::invalid_argument("not a whole number from 0 to 999");
    }
    return std::stoi(text);
}

}  // namespace

std::vector<std::string> splitFields(const std::string& line) {
    std::vector<std::string> fields(1);
    bool isQuoted = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] == '"' && isQuoted && i + 1 < line.size() && line[i + 1] == '"') {
            fields.back() += '"';  // Two quotes in a row stand for one
            ++i;
        } else if (line[i] == '"') {
            isQuoted = !isQuoted;
        } else if (line[i] == ',' && !isQuoted) {
            fields.emplace_back();
        } else {
            fields.back() += line[i];
        }
    }
    return fields;
}

Student Student::parse(const std::string& line) {
    const std::vector<std::string> fields = splitFields(line);
    if (fields.size() != kFieldCount) {
        throw std::invalid_argument("expected " + std::to_string(kFieldCount) + " fields, but found " +
                                    std::to_string(fields.size()));
    }
    Student student{
        readField("last name", fields[0], parseRequired),
        readField("first name", fields[1], parseRequired),
        Address{readField("address", fields[2], parseRequired), fields[3], readField("city", fields[4], parseRequired),
                readField("state", fields[5], parseRequired), readField("ZIP code", fields[6], parseZip)},
        readField("birthday", fields[7], Date::parse),
        readField("graduation date", fields[8], Date::parse),
        readField("GPA", fields[9], parseGpa),
        readField("credit hours", fields[10], parseCreditHours),
    };
    if (!(student.birthday < student.graduation)) {
        throw std::invalid_argument("the graduation date isn't after the birthday");
    }
    return student;
}

StudentFile readStudents(std::istream& in) {
    StudentFile file;
    std::string line;
    for (std::size_t number = 1; std::getline(in, line); ++number) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();  // Files from Windows end each line with \r\n
        }
        if (line.empty()) {
            continue;
        }
        try {
            file.students.push_back(Student::parse(line));
        } catch (const std::invalid_argument& error) {
            file.problems.push_back("Line " + std::to_string(number) + ": " + error.what());
        }
    }
    return file;
}
