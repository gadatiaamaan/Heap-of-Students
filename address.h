#ifndef ADDRESS_H
#define ADDRESS_H

#include <ostream>
#include <string>

struct Address {
    std::string line1;
    std::string line2;  // Often empty
    std::string city;
    std::string state;
    std::string zip;
};

// Returns a ZIP code with all 5 digits. Spreadsheets drop the zeros at the
// start, so 7508 becomes 07508. Throws std::invalid_argument.
std::string parseZip(const std::string& text);

std::ostream& operator<<(std::ostream& out, const Address& address);

#endif
