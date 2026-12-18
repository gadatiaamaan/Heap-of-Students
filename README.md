# Heap of Students

[![CI](https://github.com/gadatiaamaan/Heap-of-Students/actions/workflows/ci.yml/badge.svg)](https://github.com/gadatiaamaan/Heap-of-Students/actions/workflows/ci.yml)

Reads a file of student records, checks every field, and writes four reports. Written in C++17 with no dependencies.

**The short version:** the [Overview](docs/OVERVIEW.md) covers what it does and how it's built, in two minutes.

```
$ ./students
Students: 50
Average GPA: 3.085

Graduating
  5/14/2012: 17
  5/14/2014: 17
  12/14/2015: 16

Highest GPAs
  3.995  Carter, Lisa
  3.995  Kist, Barbara
  3.995  Miser, Michael
  ...

Saved 4 reports in reports
```

## Run it

You need `make` and a C++17 compiler.

```sh
make run        # create the reports from the sample file
make test       # run the tests
make sanitize   # run the tests with memory and undefined behavior checks
make leakcheck  # run the tests under Valgrind (Linux)
```

To use your own file, and choose where the reports go:

```sh
./students my-students.csv my-reports
```

## Reports

| File | Contents |
| --- | --- |
| `fullReport.txt` | Every detail of every student |
| `shortReport.txt` | Names, in the order of the file |
| `alphaReport.txt` | Names, sorted by last name |
| `summary.txt` | Average GPA, graduation dates, and the 10 highest GPAs |

## The students file

Each line is one student, with 11 fields separated by commas:

```
last name, first name, address, address line 2, city, state, ZIP code, birthday, graduation date, GPA, credit hours
```

- Only the second address line can be empty.
- Dates are written as month/day/year.
- A field that contains a comma goes inside double quotes: `"1 Main St, Suite 4"`.

A line with a problem is skipped, and the program says why:

```
Skipped. Line 3: birthday "2/30/1990" is not a real date
```

## Where the heap comes in

- **The heap in memory:** this began as an exercise in managing memory by hand. The students are still stored on the heap, but `std::vector` now frees them, so there's no `new` or `delete` to get wrong.
- **The heap data structure:** the highest GPAs are found with a small heap that never holds more than 11 students. It doesn't need to sort the whole list.

## Files

| File | Contents |
| --- | --- |
| `student.h`, `student.cpp` | A student, and reading the file |
| `address.h`, `address.cpp` | An address, and checking ZIP codes |
| `date.h`, `date.cpp` | A date that has to be real |
| `reports.h`, `reports.cpp` | The four reports |
| `main.cpp` | The program |
| `students.dat` | 50 sample students |
| `tests/test_students.cpp` | The tests |
| `algorithm.txt`, `A Heap of students UML.png` | The design |
