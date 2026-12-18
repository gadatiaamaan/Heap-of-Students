#include "reports.h"
#include "student.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

namespace {

using Report = void (*)(std::ostream&, const std::vector<Student>&);

bool save(const std::filesystem::path& path, Report report, const std::vector<Student>& students) {
    std::ofstream out(path);
    report(out, students);
    out.close();
    if (!out) {
        std::cerr << "Couldn't write " << path.string() << "\n";
        return false;
    }
    return true;
}

}  // namespace

// Usage: students [students file] [folder for the reports]
int main(int argc, char* argv[]) {
    const std::string input = argc > 1 ? argv[1] : "students.dat";
    const std::filesystem::path folder = argc > 2 ? argv[2] : "reports";
    if (argc > 3) {
        std::cerr << "Usage: " << argv[0] << " [students file] [folder for the reports]\n";
        return 1;
    }

    std::ifstream in(input);
    if (!in) {
        std::cerr << "Couldn't open " << input << "\n";
        return 1;
    }
    const StudentFile file = readStudents(in);
    for (const std::string& problem : file.problems) {
        std::cerr << "Skipped. " << problem << "\n";
    }
    if (file.students.empty()) {
        std::cerr << "There are no students in " << input << "\n";
        return 1;
    }

    std::error_code error;
    std::filesystem::create_directories(folder, error);
    if (error) {
        std::cerr << "Couldn't create the folder " << folder.string() << "\n";
        return 1;
    }
    if (!save(folder / "fullReport.txt", writeFullReport, file.students) ||
        !save(folder / "shortReport.txt", writeShortReport, file.students) ||
        !save(folder / "alphaReport.txt", writeAlphaReport, file.students) ||
        !save(folder / "summary.txt", writeSummary, file.students)) {
        return 1;
    }
    writeSummary(std::cout, file.students);
    std::cout << "\nSaved 4 reports in " << folder.string() << "\n";
    return 0;
}
