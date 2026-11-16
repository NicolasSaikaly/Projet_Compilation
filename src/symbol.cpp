#include "symbol.hpp"

void SymbolTable::begin()
{
    profondeur++;
}

void SymbolTable::end()
{
    for (int i = symboles.size() - 1; i >= 0; i--) {
        if (symboles[i].profondeur == profondeur) {
            symboles.pop_back();
        } else {
            break;
        }
    }

    profondeur--;
}

void SymbolTable::declare(const std::string& nom)
{
    Symbol s;

    s.nom = nom;
    s.adresse = prochaineAdresse;
    prochaineAdresse++;
    s.profondeur = profondeur;

    symboles.push_back(s);
}

Symbol* SymbolTable::find(const std::string& nom)
{
    for (int i = symboles.size() - 1; i >= 0; i--) {
        if (symboles[i].nom == nom) {
            return &symboles[i];
        }
    }

    return nullptr;
}

bool SymbolTable::existeDansPortee(const std::string& nom)
{
    for (int i = static_cast<int>(symboles.size()) - 1; i >= 0; i--) {
        if (symboles[i].profondeur < profondeur)
            break;

        if (symboles[i].nom == nom)
            return true;
    }

    return false;
}