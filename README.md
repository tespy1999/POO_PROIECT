# Sistem de Monitorizare a Stocurilor unui Depozit

Acesta este un proiect educațional dezvoltat în C++ pentru gestionarea stocurilor unui depozit, utilizând principii de Programare Orientată pe Obiecte (POO) și Standard Template Library (STL).

## Caracteristici principale
- **Gestiune Produse**: Adăugare, eliminare, restocare și vânzare.
- **Interfață Colorată**: Meniu interactiv în consolă cu coduri ANSI.
- **POO Avansat**: Încapsulare, supraîncărcarea operatorilor (`+=`, `-=`), clase template.
- **STL**: Utilizarea `std::map` pentru stocare eficientă și `std::vector` pentru istoric.
- **Gestionarea Excepțiilor**: Tratarea cazurilor de ID duplicat, stoc insuficient sau ID inexistent.
- **Raport Alerta**: Identificarea automată a produselor sub pragul critic.
- **Sistem de Sugestii**: Recomandări de re-comandă sortate după urgență.

## Structura Proiectului
- `include/`: Fișierele header (.h) care conțin definițiile claselor.
- `src/`: Sursa principală a aplicației.
- `CMakeLists.txt`: Configurația pentru build.

## Instrucțiuni de Build și Run

### Folosind CMake:
1. Creează un director de build: `mkdir build && cd build`
2. Rulează CMake: `cmake ..`
3. Compilează: `cmake --build .` (sau `make` pe Linux/macOS)
4. Rulează executabilul: `./WarehouseSystem` (sau `WarehouseSystem.exe` pe Windows)

### Folosind G++ direct:
```bash
g++ -Iinclude src/main.cpp -o WarehouseSystem
./WarehouseSystem
```

## Concepte POO utilizate
1. **Încapsulare**: Membrii privați ai clasei `Produs` sunt accesați prin metode publice.
2. **Supraîncărcarea operatorilor**: `+=` pentru recepție marfă și `-=` pentru livrare marfă.
3. **Template-uri**: Clasa `Tranzactie<T>` permite definirea tipului de tranzacție în mod generic.
4. **Compoziție**: Clasa `Produs` conține un obiect de tip `Furnizor`.
5. **Exception Handling**: Utilizarea blocului `try-catch` pentru a menține stabilitatea aplicației.

---
Proiect realizat pentru laboratorul de POO.
