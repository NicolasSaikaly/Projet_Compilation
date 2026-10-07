#pragma once
#include <string>
#include <unordered_map>
#include <vector>

class SymbolTable {
private:
    std::vector<std::unordered_map<std::string, int>> tables;  // une table par bloc
    int nbvar = 0;

public:
    void begin();                            // entrée dans un bloc : nouvelle table
    void end();                              // sortie : on oublie la table (nbvar ne baisse pas)
    int declare(const std::string& nom);     // retourne l'index ou -1 si deja declaree dans ce bloc
    int find(const std::string& nom) const;  // retourne l'index ou -1 si introuvable
    int count() const;                       // nbvar pour le resn
};