#ifndef EXCEPTIONS_H

#define EXCEPTIONS_H

#include <exception>
#include <string>

class WarehouseException : public std::exception {
protected:
    std::string message;
public:
    explicit WarehouseException(const std::string& msg) : message(msg) {}
    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};

class DuplicateIDException : public WarehouseException {
public:
    explicit DuplicateIDException(int id) 
        : WarehouseException("Eroare: ID-ul " + std::to_string(id) + " exista deja in sistem!") {}
};

class ProductNotFoundException : public WarehouseException {
public:
    explicit ProductNotFoundException(int id) 
        : WarehouseException("Eroare: Produsul cu ID-ul " + std::to_string(id) + " nu a fost gasit!") {}
};

class InsufficientStockException : public WarehouseException {
public:
    explicit InsufficientStockException(const std::string& name) 
        : WarehouseException("Eroare: Stoc insuficient pentru produsul: " + name) {}
};

#endif 