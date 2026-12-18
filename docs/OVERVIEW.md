# Heap of Students at a Glance

**A C++17 program that turns a file of student records into clear reports, and catches bad data on the way in.**

---

## In plain terms

Schools keep records in long files that are hard to read and easy to get wrong. This program reads one of those files, checks it, and writes four reports.

It:

- **Lists every student,** in full, as a simple list of names, or in alphabetical order.
- **Sums things up** with the average GPA, the number of graduates on each date, and the 10 highest GPAs.
- **Catches mistakes,** such as a birthday of February 30 or a GPA of 4.5, and says which line to fix.

## For engineers

A small data pipeline in **C++17**: parse, validate, then report.

- **Clear errors:** a bad line is skipped with its line number, field, and value, and the rest of the file is still processed.
- **Valid by design:** a `Date` can't be created unless it's a real one, including leap years.
- **Automatic memory management:** no `new` or `delete`, and copying a student is safe.
- **Top 10 with a heap:** a bounded priority queue finds the highest GPAs in O(n log k) time, without sorting everyone.
- **Easy to test:** reports are written to any stream, so the tests check the exact text.

---

## A two-minute tour

| Do this | What it shows |
|---|---|
| `make run` | The summary for 50 sample students |
| Open `reports/alphaReport.txt` | Everyone in order of last name |
| Open `reports/fullReport.txt` | All the details, with ZIP codes repaired |
| Change a GPA in `students.dat` to `4.5`, then `make run` again | The line is skipped, and the message says why |

---

## Questions and answers

**Why is it called Heap of Students?**
It began as an exercise in storing objects on the heap, the part of memory that a C++ program manages itself. It now uses the other kind of heap as well, the data structure, to find the top students.

**Why use a heap to find the top 10?**
Sorting everyone to keep only 10 is wasted work. The heap keeps the best 10 so far, with the lowest of them on top. Each new student is added, and then the lowest is dropped. For 50 students it makes no real difference, but with millions it would.

**Why rebuild it?**
The first version always expected exactly 50 students. With 52, it ignored the last two, and with 3, it added 47 blank lines. If the file was missing, it wrote empty reports and said nothing. It also printed the day before the month, sorted the alphabetical report by first name, and crashed if a student was copied.

**What was the crash?**
Each student held pointers to its own address and dates. A copy held the same pointers, so both tried to free the same memory. In C++ this is known as breaking the rule of three. Now the values are stored directly, and copying just works.

**What was wrong with the ZIP codes?**
Some start with a zero, which spreadsheets like to remove. Haledon, NJ was listed as 7508 instead of 07508. The program puts the zeros back.

**What are its limits?**
It only accepts 5-digit US ZIP codes and GPAs on a 4-point scale. A quoted field can't run over more than one line.

---

## Key facts

| | |
|---|---|
| **Stack** | C++17 and Make, with no other dependencies |
| **Input** | A comma-separated file with 11 fields for each student |
| **Output** | Four text reports |
| **Tests** | 18 checks: `make test` |
| **Setup** | One command: `make run` |

## Links

- **Source code:** [github.com/gadatiaamaan/Heap-of-Students](https://github.com/gadatiaamaan/Heap-of-Students)
- **Run it, and use your own file:** [README.md](../README.md)
