#ifndef DEPOZIT_H
#define DEPOZIT_H

#include <map>
#include <vector>
#include <string>
#include "Produs.h"
#include "Tranzactie.h"

class Depozit {
private:
    std::map<int, Produs> produse;
    std::vector<Tranzactie<std::string>> istoric;
    std::string fisierDate;

public:
    Depozit(std::string fisier = "produse.txt");
    
    void adaugaProdus(const Produs& p);
    void eliminaProdus(int id);
    void restocare(int id, int qty);
    void vanzare(int id, int qty);
    
    void afiseazaToateProdusele() const;
    void raportAlertaStoc() const;
    void sugestiiRecomanda() const;
    void afiseazaIstoric() const;

    // Persistenta
    void incarcaDinFisier();
    void salveazaInFisier() const;

    const std::map<int, Produs>& getProduse() const;
};

#endif // DEPOZIT_H
