#include "../include/Produs.h"
#include <stdexcept>

Produs::Produs(int i, std::string n, int c, double p, int prag, Furnizor f)
    : id(i), nume(n), cantitate(c), pret(p), pragAlerta(prag), furnizor(f) {}

int Produs::getId() const { return id; }
std::string Produs::getNume() const { return nume; }
int Produs::getCantitate() const { return cantitate; }
double Produs::getPret() const { return pret; }
int Produs::getPragAlerta() const { return pragAlerta; }
Furnizor Produs::getFurnizor() const { return furnizor; }

void Produs::setCantitate(int c) { cantitate = c; }

Produs& Produs::operator+=(int qty) {
    if (qty < 0) throw std::invalid_argument("Cantitatea de adaugat nu poate fi negativa!");
    this->cantitate += qty;
    return *this;
}

Produs& Produs::operator-=(int qty) {
    if (qty < 0) throw std::invalid_argument("Cantitatea de scazut nu poate fi negativa!");
    if (this->cantitate - qty < 0) {
        throw InsufficientStockException(this->nume);
    }
    this->cantitate -= qty;
    return *this;
}

bool Produs::esteSubPrag() const {
    return cantitate <= pragAlerta;
}
