#include <stdexcept>
#include <string>
#include "semantic.hpp"
#include "symbol.hpp"

// la table des symboles du programme (visible seulement dans ce fichier)
static SymbolTable table;

void anasem(Node& n)
{
    if (n.type == ND_BLOCK)
    {
        // un bloc ouvre une nouvelle portee
        table.begin();
        for (int i = 0; i < (int)n.enfants.size(); i++)
            anasem(n.enfants[i]);
        table.end();
        return;
    }

    if (n.type == ND_DECL)
    {
        // declaration : on cree la variable et on garde son index
        int idx = table.declare(n.ident);
        if (idx == -1)
            throw std::runtime_error("Variable deja declaree : " + n.ident);
        n.index = idx;
        return;
    }

    if (n.type == ND_IDENT)
    {
        // utilisation : on retrouve la declaration, et on devient une ref
        int idx = table.find(n.ident);
        if (idx == -1)
            throw std::runtime_error("Variable non declaree : " + n.ident);
        n.type = ND_REF;
        n.index = idx;
        return;
    }

    // tous les autres noeuds : on descend dans les enfants
    for (int i = 0; i < (int)n.enfants.size(); i++)
        anasem(n.enfants[i]);
}

int nbvar()
{
    return table.count();
}