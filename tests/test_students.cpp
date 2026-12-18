#include "../reports.h"
#include "../student.h"

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool passed, const std::string& name) {
    std::cout << (passed ? "pass  " : "FAIL  ") << name << "\n";
    failures += passed ? 0 : 1;
}

const std::string kLine = "Doe,Jo,1 Main St,Apt 2,Haledon,NJ,7508,2/29/1992,5/14/2012,3.5,120";

// The message for a line that can't be read, or nothing if it can
std::string errorFor(const std::string& line) {
    try {
        Student::parse(line);
        return "";
    } catch (const std::invalid_argument& error) {
        return error.what();
    }
}

// The same line with one part changed
std::string with(const std::string& from, const std::string& to) {
    std::string line = kLine;
    return line.replace(line.find(from), from.size(), to);
}

Student student(const std::string& last, const std::string& first, const std::string& gpa) {
    return Student::parse(last + "," + first + ",1 Main St,,Mobile,AL,36693,1/2/1990,5/14/2012," + gpa + ",100");
}

template <typename Value>
std::string toText(const Value& value) {
    std::ostringstream out;
    out << value;
    return out.str();
}

void testDates() {
    check(toText(Date::parse("10/12/1992")) == "10/12/1992" && Date::parse("10/12/1992").month() == 10,
          "reads the month first");
    bool passed = true;
    for (const char* text : {"2/29/2000", "2/29/2012", "12/31/1999", "4/30/2001"}) {
        passed = passed && toText(Date::parse(text)) == text;
    }
    for (const char* text : {"2/30/2000", "2/29/1900", "2/29/2011", "4/31/2001", "13/1/2000", "0/1/2000", "1/0/2000", "1/2",
                             "1-2-2000", "1/2/2000x", "1/2/20", "", "a/b/c", "99999999999/1/2000"}) {
        try {
            Date::parse(text);
            passed = false;
        } catch (const std::invalid_argument&) {
        }
    }
    check(passed, "accepts leap days, and rejects dates that don't exist");
    check(Date(12, 31, 1999) < Date(1, 1, 2000) && Date(1, 2, 2000) < Date(2, 1, 2000) && !(Date(1, 1, 2000) < Date(1, 1, 2000)),
          "orders dates by year, month, then day");
}

void testParsing() {
    const Student jo = Student::parse(kLine);
    check(jo.lastName == "Doe" && jo.firstName == "Jo" && toText(jo.birthday) == "2/29/1992" &&
              toText(jo.graduation) == "5/14/2012" && jo.gpa > 3.49 && jo.gpa < 3.51 && jo.creditHours == 120,
          "reads every field");
    check(toText(jo.address) == "1 Main St, Apt 2, Haledon, NJ 07508", "restores the zero at the start of a ZIP code");
    check(toText(student("A", "B", "4").address) == "1 Main St, Mobile, AL 36693", "leaves out an empty second line");
    check(splitFields("a,\"b, c\",,\"say \"\"hi\"\"\"") == std::vector<std::string>({"a", "b, c", "", "say \"hi\""}),
          "keeps commas that are inside quotes");
}

void testProblems() {
    check(errorFor(kLine).empty() && errorFor("Doe,Jo") == "expected 11 fields, but found 2" && !errorFor(kLine + ",1").empty(),
          "rejects a line with the wrong number of fields");
    check(errorFor(with("3.5", "4.5")) == "GPA \"4.5\" is not a number from 0 to 4", "says which field is wrong");
    bool passed = errorFor(with("3.5", "4.0")).empty() && errorFor(with("3.5", "0")).empty();
    for (const char* gpa : {"", ".", "-1", "abc", "nan", "1.2.3", "0x1", "3.5 "}) {
        passed = passed && !errorFor(with("3.5", gpa)).empty();
    }
    for (const char* hours : {",", ",-5", ",1.5", ",1000", ",ten"}) {
        passed = passed && !errorFor(with(",120", hours)).empty();
    }
    for (const char* zip : {"", "12", "123456", "75a08"}) {
        passed = passed && !errorFor(with("7508", zip)).empty();
    }
    passed = passed && !errorFor(with("Doe", "")).empty() && !errorFor(with("Haledon", "")).empty();
    check(passed, "rejects values that aren't valid");
    check(!errorFor(with("5/14/2012", "5/14/1990")).empty(), "rejects a graduation before the birthday");

    std::istringstream in(kLine + "\r\n\nbad line\n" + kLine);
    const StudentFile file = readStudents(in);
    check(file.students.size() == 2 && file.problems == std::vector<std::string>({"Line 3: expected 11 fields, but found 1"}),
          "skips a bad line and reports its number");
}

void testReports() {
    const std::vector<Student> students = {student("Lewis", "Robert", "2"), student("adair", "Jeff", "3.25"),
                                           student("Lewis", "Peggy", "4")};
    std::ostringstream full;
    writeFullReport(full, {students[1]});
    check(full.str() == "adair, Jeff\n  Address:       1 Main St, Mobile, AL 36693\n  Born:          1/2/1990\n"
                        "  Graduation:    5/14/2012\n  GPA:           3.250\n  Credit hours:  100\n\n",
          "the full report has every detail");
    std::ostringstream names;
    writeShortReport(names, students);
    check(names.str() == "Robert Lewis\nJeff adair\nPeggy Lewis\n", "the short report keeps the order of the file");
    std::ostringstream alpha;
    writeAlphaReport(alpha, students);
    check(alpha.str() == "adair, Jeff\nLewis, Peggy\nLewis, Robert\n", "the alphabetical report sorts by last name");
    std::ostringstream summary;
    writeSummary(summary, students);
    check(summary.str() == "Students: 3\nAverage GPA: 3.083\n\nGraduating\n  5/14/2012: 3\n\nHighest GPAs\n"
                           "  4.000  Lewis, Peggy\n  3.250  adair, Jeff\n  2.000  Lewis, Robert\n",
          "the summary has the totals");
}

void testTopStudents() {
    // Compares the heap with sorting the whole list, for many lists with repeated GPAs
    bool passed = topStudents({}, 3).empty();
    std::size_t seed = 1;
    for (std::size_t size = 1; size <= 60; ++size) {
        std::vector<Student> students;
        for (std::size_t i = 0; i < size; ++i) {
            seed = (seed * 1103 + 12345) % 65536;
            students.push_back(student("Name" + std::to_string(seed), std::to_string(i), "3." + std::to_string(seed / 7 % 10)));
        }
        std::vector<Student> sorted = sortedByName(students);
        std::stable_sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) { return a.gpa > b.gpa; });
        for (const std::size_t count : {std::size_t{0}, std::size_t{1}, std::size_t{10}, size, size + 5}) {
            const std::vector<Student> top = topStudents(students, count);
            passed = passed && top.size() == std::min(count, size);
            for (std::size_t i = 0; i < top.size(); ++i) {
                passed = passed && top[i].lastName == sorted[i].lastName && top[i].firstName == sorted[i].firstName;
            }
        }
    }
    check(passed, "the top students match a full sort");
}

void testSampleFile() {
    std::ifstream in("students.dat");
    const StudentFile file = readStudents(in);
    check(file.students.size() == 50 && file.problems.empty(), "reads all 50 students in the sample file");
}

}  // namespace

int main() {
    testDates();
    testParsing();
    testProblems();
    testReports();
    testTopStudents();
    testSampleFile();
    std::cout << (failures == 0 ? "\nAll tests passed\n" : "\nSome tests failed\n");
    return failures == 0 ? 0 : 1;
}
