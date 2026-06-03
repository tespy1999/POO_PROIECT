#include <iostream>
#include <limits>
#include "../include/Depozit.h"
#include "../include/Colors.h"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void afiseazaMeniu() {
    cout << Colors::MENU_HEADER << "\n========================================" << endl;
    cout << "   SISTEM MONITORIZARE STOCURI DEPOZIT" << endl;
    cout << "========================================" << Colors::RESET << endl;
    cout << Colors::MENU_OPTION << "1." << Colors::RESET << " Adauga Produs Nou" << endl;
    cout << Colors::MENU_OPTION << "2." << Colors::RESET << " Elimina Produs" << endl;
    cout << Colors::MENU_OPTION << "3." << Colors::RESET << " Restocare (Intrare)" << endl;
    cout << Colors::MENU_OPTION << "4." << Colors::RESET << " Vanzare (Iesire)" << endl;
    cout << Colors::MENU_OPTION << "5." << Colors::RESET << " Afiseaza Toate Produsele" << endl;
    cout << Colors::MENU_OPTION << "6." << Colors::RESET << " Raport Alerta Stoc" << endl;
    cout << Colors::MENU_OPTION << "7." << Colors::RESET << " Sugestii Re-comanda" << endl;
    cout << Colors::MENU_OPTION << "8." << Colors::RESET << " Istoric Tranzactii" << endl;
    cout << Colors::ERROR << "0." << Colors::RESET << " Iesire" << endl;
    cout << Colors::INPUT << "\nSelectati optiunea: " << Colors::RESET;
}

int main() {
    Depozit depozit("produse.txt");
    int optiune;

    do {
        afiseazaMeniu();
        if (!(cin >> optiune)) {
            cout << Colors::ERROR << "Eroare: Introduceti un numar valid!" << Colors::RESET << endl;
            clearInput();
            continue;
        }

        try {
            switch (optiune) {
                case 1: {
                    int id, cant, prag;
                    string nume, furnizor_nume, furnizor_tel;
                    double pret;

                    cout << Colors::INFO << "\n--- ADAUGA PRODUS NOU ---" << Colors::RESET << endl;
                    cout << Colors::INPUT << "ID: " << Colors::RESET; cin >> id;
                    cout << Colors::INPUT << "Nume: " << Colors::RESET; clearInput(); getline(cin, nume);
                    cout << Colors::INPUT << "Cantitate initiala: " << Colors::RESET; cin >> cant;
                    cout << Colors::INPUT << "Pret: " << Colors::RESET; cin >> pret;
                    cout << Colors::INPUT << "Prag alerta: " << Colors::RESET; cin >> prag;
                    cout << Colors::INPUT << "Nume Furnizor: " << Colors::RESET; clearInput(); getline(cin, furnizor_nume);
                    cout << Colors::INPUT << "Tel Furnizor: " << Colors::RESET; getline(cin, furnizor_tel);

                    depozit.adaugaProdus(Produs(id, nume, cant, pret, prag, Furnizor(furnizor_nume, furnizor_tel)));
                    cout << Colors::SUCCESS << "\nProdus adaugat cu succes!" << Colors::RESET << endl;
                    break;
                }
                case 2: {
                    int id;
                    cout << Colors::INFO << "\n--- ELIMINA PRODUS ---" << Colors::RESET << endl;
                    cout << Colors::INPUT << "ID Produs de eliminat: " << Colors::RESET; cin >> id;
                    depozit.eliminaProdus(id);
                    cout << Colors::SUCCESS << "\nProdus eliminat cu succes!" << Colors::RESET << endl;
                    break;
                }
                case 3: {
                    int id, qty;
                    cout << Colors::INFO << "\n--- RESTOCARE ---" << Colors::RESET << endl;
                    cout << Colors::INPUT << "ID Produs: " << Colors::RESET; cin >> id;
                    cout << Colors::INPUT << "Cantitate de adaugat: " << Colors::RESET; cin >> qty;
                    depozit.restocare(id, qty);
                    cout << Colors::SUCCESS << "\nRestocare finalizata!" << Colors::RESET << endl;
                    break;
                }
                case 4: {
                    int id, qty;
                    cout << Colors::INFO << "\n--- VANZARE ---" << Colors::RESET << endl;
                    cout << Colors::INPUT << "ID Produs: " << Colors::RESET; cin >> id;
                    cout << Colors::INPUT << "Cantitate de vandut: " << Colors::RESET; cin >> qty;
                    depozit.vanzare(id, qty);
                    cout << Colors::SUCCESS << "\nVanzare finalizata!" << Colors::RESET << endl;
                    break;
                }
                case 5:
                    depozit.afiseazaToateProdusele();
                    break;
                case 6:
                    depozit.raportAlertaStoc();
                    break;
                case 7:
                    depozit.sugestiiRecomanda();
                    break;
                case 8:
                    depozit.afiseazaIstoric();
                    break;
                case 0:
                    cout << Colors::INFO << "\nLa revedere! Va mai asteptam!" << Colors::RESET << endl;
                    break;
                default:
                    cout << Colors::ERROR << "\nOptiune invalida! Incercati din nou." << Colors::RESET << endl;
            }
        } catch (const WarehouseException& e) {
            cout << Colors::ERROR << "\nEroare: " << e.what() << Colors::RESET << endl;
        } catch (const exception& e) {
            cout << Colors::ERROR << "\nEroare sistem: " << e.what() << Colors::RESET << endl;
        } catch (...) {
            cout << Colors::ERROR << "\nA aparut o eroare necunoscuta!" << Colors::RESET << endl;
        }

    } while (optiune != 0);

    return 0;
}
