#include "semantic.hpp"
#include <stdexcept>

SymbolTable table;

Node anasem(Node arbre)
{
    
    if (arbre.type == ND_DECL) {

    if (table.existeDansPortee(arbre.ident)) {
        throw std::runtime_error(
            "Variable deja declaree : " + arbre.ident
        );
    }

    table.declare(arbre.ident);

    Symbol* symbole = table.find(arbre.ident);
    arbre.adresse = symbole->adresse;

    return arbre;
}

    if (arbre.type == ND_IDENT) {
    Symbol* symbole = table.find(arbre.ident);

    if (symbole == nullptr) {
        throw std::runtime_error(
            "Variable non declaree : " + arbre.ident
        );
    }

    arbre.adresse = symbole->adresse;

    return arbre;
    }

    if (arbre.type == ND_BLOCK) {
        table.begin();

        for (Node& enfant : arbre.enfants) {
            enfant = anasem(enfant);
        }

        table.end();

        return arbre;
    }

    for (Node& enfant : arbre.enfants) {
        enfant = anasem(enfant);
    }

    return arbre;

}
