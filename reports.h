#ifndef REPORTS_H
#define REPORTS_H

#include "student.h"

#include <cstddef>
#include <ostream>
#include <vector>

// The students with the highest GPAs, best first. Students with the same GPA
// are in alphabetical order.
std::vector<Student> topStudents(const std::vector<Student>& students, std::size_t count);

// In order of last name, then first name, ignoring upper and lower case
std::vector<Student> sortedByName(std::vector<Student> students);

void writeFullReport(std::ostream& out, const std::vector<Student>& students);   // Every detail
void writeShortReport(std::ostream& out, const std::vector<Student>& students);  // Names, in the order of the file
void writeAlphaReport(std::ostream& out, const std::vector<Student>& students);  // Names, in alphabetical order
void writeSummary(std::ostream& out, const std::vector<Student>& students);      // Totals and top students

#endif
