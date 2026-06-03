#ifndef TRANZACTIE_H

#define TRANZACTIE_H

#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>

template <typename T>
class Tranzactie {
private:
    T tip; // Intrare sau Iesire (poate fi un string sau un enum)
    int idProdus;
    int cantitate;
    std::string timestamp;

public:
    Tranzactie(T t, int id, int qty) : tip(t), idProdus(id), cantitate(qty) {
        std::time_t now = std::time(nullptr);
        char buf[20];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        timestamp = std::string(buf);
    }

    std::string toString() const {
        std::stringstream ss;
        ss << "[" << timestamp << "] " << tip << ": Produs ID " << idProdus << ", Cantitate: " << cantitate;
        return ss.str();
    }
};

#endif 