#ifndef PRODUS_H
#define PRODUS_H

#include <string>
#include "Furnizor.h"
#include "Exceptions.h"

class Produs {
private:
    int id;
    std::string nume;
    int cantitate;
    double pret;
    int pragAlerta;
    Furnizor furnizor;

public:
    Produs(int i = 0, std::string n = "", int c = 0, double p = 0.0, int prag = 5, Furnizor f = Furnizor());

    // Getters
    int getId() const;
    std::string getNume() const;
    int getCantitate() const;
    double getPret() const;
    int getPragAlerta() const;
    Furnizor getFurnizor() const;

    // Setters
    void setCantitate(int c);

    // Supraincarcarea operatorilor
    Produs& operator+=(int qty);
    Produs& operator-=(int qty);

    // Verificare prag alerta
    bool esteSubPrag() const;
};

#endif // PRODUS_H
