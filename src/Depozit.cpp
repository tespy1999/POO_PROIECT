#include "../include/Depozit.h"
#include "../include/Colors.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <fstream>
#include <sstream>

Depozit::Depozit(std::string fisier) : fisierDate(fisier) {
    incarcaDinFisier();
}

void Depozit::adaugaProdus(const Produs& p) {
    if (produse.find(p.getId()) != produse.end()) {
        throw DuplicateIDException(p.getId());
    }
    produse[p.getId()] = p;
    istoric.push_back(Tranzactie<std::string>("ADAUGARE", p.getId(), p.getCantitate()));
    salveazaInFisier();
}

void Depozit::eliminaProdus(int id) {
    auto it = produse.find(id);
    if (it == produse.end()) {
        throw ProductNotFoundException(id);
    }
    istoric.push_back(Tranzactie<std::string>("ELIMINARE", id, it->second.getCantitate()));
    produse.erase(it);
    salveazaInFisier();
}

void Depozit::restocare(int id, int qty) {
    auto it = produse.find(id);
    if (it == produse.end()) {
        throw ProductNotFoundException(id);
    }
    it->second += qty;
    istoric.push_back(Tranzactie<std::string>("INTRARE", id, qty));
    salveazaInFisier();
}

void Depozit::vanzare(int id, int qty) {
    auto it = produse.find(id);
    if (it == produse.end()) {
        throw ProductNotFoundException(id);
    }
    it->second -= qty;
    istoric.push_back(Tranzactie<std::string>("IESIRE", id, qty));
    salveazaInFisier();
}

void Depozit::afiseazaToateProdusele() const {
    std::cout << Colors::MENU_HEADER << "\n========================================" << std::endl;
    std::cout << "        STOC COMPLET DEPOZIT" << std::endl;
    std::cout << "========================================" << Colors::RESET << std::endl;
    std::cout << Colors::INFO << std::left << std::setw(5) << "ID" << std::setw(22) << "Nume" << std::setw(10) << "Cant." 
              << std::setw(10) << "Pret" << std::setw(20) << "Furnizor" << Colors::RESET << "\n";
    std::cout << std::string(67, '-') << "\n";

    for (auto const& [id, p] : produse) {
        if (p.esteSubPrag()) std::cout << Colors::ERROR;
        else std::cout << Colors::PRODUCT;
        
        std::cout << std::left << std::setw(5) << p.getId() 
                  << std::setw(22) << p.getNume() 
                  << std::setw(10) << p.getCantitate() 
                  << std::setw(10) << std::fixed << std::setprecision(2) << p.getPret() 
                  << std::setw(20) << p.getFurnizor().getNume() << Colors::RESET << "\n";
    }
}

void Depozit::raportAlertaStoc() const {
    std::cout << Colors::WARNING << "\n========================================" << std::endl;
    std::cout << "   RAPORT ALERTA STOC (SUB PRAG)" << std::endl;
    std::cout << "========================================" << Colors::RESET << std::endl;
    bool gasit = false;
    for (auto const& [id, p] : produse) {
        if (p.esteSubPrag()) {
            std::cout << Colors::ERROR << "[!] ALERTA: " << p.getNume() << " (ID: " << p.getId() 
                      << ") are doar " << p.getCantitate() << " unitati ramase! (Prag: " 
                      << p.getPragAlerta() << ")" << Colors::RESET << "\n";
            gasit = true;
        }
    }
    if (!gasit) std::cout << Colors::SUCCESS << "Toate produsele sunt peste pragul de alerta." << Colors::RESET << "\n";
}

void Depozit::sugestiiRecomanda() const {
    std::vector<Produs> deRecomandat;
    for (auto const& [id, p] : produse) {
        if (p.esteSubPrag()) {
            deRecomandat.push_back(p);
        }
    }

    std::sort(deRecomandat.begin(), deRecomandat.end(), [](const Produs& a, const Produs& b) {
        return a.getCantitate() < b.getCantitate();
    });

    std::cout << Colors::INFO << "\n========================================" << std::endl;
    std::cout << "   SUGESTII RE-COMANDA" << std::endl;
    std::cout << "========================================" << Colors::RESET << std::endl;
    for (const auto& p : deRecomandat) {
        std::cout << Colors::PRODUCT << "- " << p.getNume() << " (ID: " << p.getId() << ") -> Cantitate: " << p.getCantitate() 
                  << " | Furnizor: " << p.getFurnizor() << Colors::RESET << "\n";
    }
}

void Depozit::afiseazaIstoric() const {
    std::cout << Colors::INFO << "\n========================================" << std::endl;
    std::cout << "   ISTORIC TRANZACTII" << std::endl;
    std::cout << "========================================" << Colors::RESET << std::endl;
    for (const auto& t : istoric) {
        std::cout << Colors::PRODUCT << t.toString() << Colors::RESET << "\n";
    }
}

void Depozit::incarcaDinFisier() {
    std::string caiDeIncercat[] = { fisierDate, "../" + fisierDate, "../../" + fisierDate, "../../../" + fisierDate };
    bool gasit = false;
    std::ifstream f;

    std::cout << Colors::INFO << "[Sistem] Caut fisierul " << fisierDate << " in:" << Colors::RESET << std::endl;
    for (const std::string& cale : caiDeIncercat) {
        std::cout << "  - " << cale << std::endl;
        f.open(cale);
        if (f.is_open()) {
            fisierDate = cale;
            gasit = true;
            std::cout << Colors::SUCCESS << "[Sistem] GASIT: " << cale << Colors::RESET << std::endl;
            break;
        }
    }

    if (!gasit) {
        std::cout << Colors::WARNING << "[Sistem] Fisierul nu a fost gasit. Se va crea unul nou la prima salvare." << Colors::RESET << std::endl;
        return;
    }

    std::string linie;
    int count = 0, liniiIncorecte = 0;
    while (std::getline(f, linie)) {
        if (linie.size() >= 3 && (unsigned char)linie[0] == 0xEF && (unsigned char)linie[1] == 0xBB && (unsigned char)linie[2] == 0xBF) linie = linie.substr(3);
        while(!linie.empty() && (linie.back() == '\r' || linie.back() == '\n' || linie.back() == ' ')) linie.pop_back();
        if (linie.empty()) continue;

        std::stringstream ss(linie);
        std::string campuri[7];
        int i = 0;
        while (i < 7 && std::getline(ss, campuri[i], '|')) i++;

        try {
            if (i >= 5) {
                int id = std::stoi(campuri[0]);
                double pret = std::stod(campuri[3]);
                int cant = std::stoi(campuri[2]);
                int prag = std::stoi(campuri[4]);
                produse[id] = Produs(id, campuri[1], cant, pret, prag, Furnizor(i>=6?campuri[5]:"Necunoscut", i>=7?campuri[6]:"-"));
                count++;
            } else {
                liniiIncorecte++;
            }
        } catch (const std::exception& e) {
            liniiIncorecte++;
        }
    }
    f.close();
    if (count > 0) std::cout << Colors::SUCCESS << "[Sistem] Incarcat: " << count << " produse din " << fisierDate << Colors::RESET << std::endl;
    if (liniiIncorecte > 0) std::cout << Colors::WARNING << "[Sistem] Avertisment: " << liniiIncorecte << " linii nu au putut fi procesate." << Colors::RESET << std::endl;
}

void Depozit::salveazaInFisier() const {
    std::ofstream f(fisierDate);
    if (!f.is_open()) {
        std::cout << Colors::ERROR << "[Eroare] Nu am putut salva in " << fisierDate << Colors::RESET << std::endl;
        return;
    }

    for (auto const& [id, p] : produse) {
        f << p.getId() << "|" 
          << p.getNume() << "|" 
          << p.getCantitate() << "|" 
          << std::fixed << std::setprecision(2) << p.getPret() << "|" 
          << p.getPragAlerta() << "|" 
          << p.getFurnizor().getNume() << "|" 
          << p.getFurnizor().getContact() << "\n";
    }
    f.close();
    std::cout << Colors::INFO << "[Sistem] Datele au fost salvate in " << fisierDate << Colors::RESET << std::endl;
}

const std::map<int, Produs>& Depozit::getProduse() const {
    return produse;
}
