#include "semantic.hpp"
#include <stdexcept>

SymbolTable table;

Node anasem(Node arbre)
{
    if (arbre.type == ND_DECL) {
        table.declare(arbre.ident);
        return arbre;
    }

    if (arbre.type == ND_IDENT) {
        Symbol* symbole = table.find(arbre.ident);

        if (symbole == nullptr) {
            throw std::runtime_error(
                "Variable non declaree : " + arbre.ident
            );
        }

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

    return arbre;
}
