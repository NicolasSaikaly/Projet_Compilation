#include "symbol.hpp"

void SymbolTable::begin() {
    tables.emplace_back();
}

void SymbolTable::end() {
    tables.pop_back();
}

int SymbolTable::declare(const std::string& nom) {
    auto& courante = tables.back();
    if (courante.count(nom)) return -1;
    courante[nom] = nbvar;
    return nbvar++;
}

int SymbolTable::find(const std::string& nom) const {
    for (int i = (int)tables.size() - 1; i >= 0; i--) {
        auto it = tables[i].find(nom);
        if (it != tables[i].end()) return it->second;
    }
    return -1;
}

int SymbolTable::count() const {
    return nbvar;
}