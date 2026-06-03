#include "../include/Furnizor.h"

Furnizor::Furnizor(std::string n, std::string c) : nume(n), contact(c) {}

std::string Furnizor::getNume() const { return nume; }
std::string Furnizor::getContact() const { return contact; }

std::ostream& operator<<(std::ostream& os, const Furnizor& f) {
    os << f.nume << " (" << f.contact << ")";
    return os;
}
