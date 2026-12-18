#include "address.h"

#include <stdexcept>

std::string parseZip(const std::string& text) {
    // The lowest ZIP codes start with 005, so at least 3 digits are always left
    if (text.size() < 3 || text.size() > 5 || text.find_first_not_of("0123456789") != std::string::npos) {
        throw std::invalid_argument("not a 5-digit ZIP code");
    }
    return std::string(5 - text.size(), '0') + text;
}

std::ostream& operator<<(std::ostream& out, const Address& address) {
    out << address.line1 << ", ";
    if (!address.line2.empty()) {
        out << address.line2 << ", ";
    }
    return out << address.city << ", " << address.state << " " << address.zip;
}
