#ifndef FURNIZOR_H
#define FURNIZOR_H

#include <string>
#include <iostream>

class Furnizor {
private:
    std::string nume;
    std::string contact;

public:
    Furnizor(std::string n = "Necunoscut", std::string c = "-");

    // Getters
    std::string getNume() const;
    std::string getContact() const;

    // Afisare simpla
    friend std::ostream& operator<<(std::ostream& os, const Furnizor& f);
};

#endif // FURNIZOR_H
