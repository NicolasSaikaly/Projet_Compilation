#pragma once

#include <string>
#include <vector>

struct Symbol {
    std::string nom;
    int adresse;
    int profondeur;
};

class SymbolTable {
private:
    std::vector<Symbol> symboles;
    int profondeur = 0;
    int prochaineAdresse = 0;

public:
    void begin();
    void end();

    void declare(const std::string& nom);
    Symbol* find(const std::string& nom);
    bool existeDansPortee(const std::string& nom);
};