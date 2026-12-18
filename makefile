CXX ?= g++
CXXFLAGS ?= -O2
override CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion

SOURCES = address.cpp date.cpp student.cpp reports.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = address.h date.h student.h reports.h

.PHONY: all run test sanitize leakcheck clean

all: students

students: main.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test_students: tests/test_students.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: students
	./students

test: test_students
	./test_students

# Runs the tests with checks for memory errors and undefined behavior
sanitize:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-sanitize-recover=all tests/test_students.cpp $(SOURCES) -o test_sanitize
	./test_sanitize

# Needs Valgrind, which is available on Linux
leakcheck: test_students
	valgrind --leak-check=full --error-exitcode=1 ./test_students

clean:
	rm -f *.o tests/*.o students test_students test_sanitize
