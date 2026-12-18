#include "reports.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iterator>
#include <map>
#include <queue>
#include <string>
#include <utility>

namespace {

constexpr std::size_t kTopCount = 10;

std::string lowercase(std::string text) {
    for (char& letter : text) {
        letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
    }
    return text;
}

bool isBeforeByName(const Student& left, const Student& right) {
    return std::make_pair(lowercase(left.lastName), lowercase(left.firstName)) <
           std::make_pair(lowercase(right.lastName), lowercase(right.firstName));
}

bool ranksHigher(const Student* left, const Student* right) {
    return left->gpa > right->gpa || (!(right->gpa > left->gpa) && isBeforeByName(*left, *right));
}

}  // namespace

// Keeps the best students so far in a heap with the lowest of them on top, so
// it's quick to find which one to drop. This never sorts the whole list.
std::vector<Student> topStudents(const std::vector<Student>& students, std::size_t count) {
    std::priority_queue<const Student*, std::vector<const Student*>, decltype(&ranksHigher)> best(ranksHigher);
    for (const Student& student : students) {
        best.push(&student);
        if (best.size() > count) {
            best.pop();
        }
    }
    std::vector<Student> result;
    while (!best.empty()) {
        result.push_back(*best.top());
        best.pop();
    }
    std::reverse(result.begin(), result.end());
    return result;
}

std::vector<Student> sortedByName(std::vector<Student> students) {
    std::stable_sort(students.begin(), students.end(), isBeforeByName);
    return students;
}

void writeFullReport(std::ostream& out, const std::vector<Student>& students) {
    out << std::fixed << std::setprecision(3);
    for (const Student& student : students) {
        out << student.lastName << ", " << student.firstName << "\n"
            << "  Address:       " << student.address << "\n"
            << "  Born:          " << student.birthday << "\n"
            << "  Graduation:    " << student.graduation << "\n"
            << "  GPA:           " << student.gpa << "\n"
            << "  Credit hours:  " << student.creditHours << "\n\n";
    }
}

void writeShortReport(std::ostream& out, const std::vector<Student>& students) {
    for (const Student& student : students) {
        out << student.firstName << " " << student.lastName << "\n";
    }
}

void writeAlphaReport(std::ostream& out, const std::vector<Student>& students) {
    for (const Student& student : sortedByName(students)) {
        out << student.lastName << ", " << student.firstName << "\n";
    }
}

void writeSummary(std::ostream& out, const std::vector<Student>& students) {
    out << "Students: " << students.size() << "\n";
    if (students.empty()) {
        return;
    }
    double total = 0;
    std::map<Date, int> graduations;
    for (const Student& student : students) {
        total += student.gpa;
        ++graduations[student.graduation];
    }
    out << std::fixed << std::setprecision(3) << "Average GPA: " << total / static_cast<double>(students.size())
        << "\n\nGraduating\n";
    for (const auto& [date, count] : graduations) {
        out << "  " << date << ": " << count << "\n";
    }
    out << "\nHighest GPAs\n";
    for (const Student& student : topStudents(students, kTopCount)) {
        out << "  " << student.gpa << "  " << student.lastName << ", " << student.firstName << "\n";
    }
}
