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
        table.begin();
        for (int i = 0; i < (int)n.enfants.size(); i++)
            anasem(n.enfants[i]);
        table.end();
        return;
    }

    if (n.type == ND_DECL)
    {
        int idx = table.declare(n.ident);
        if (idx == -1)
            throw std::runtime_error("Variable deja declaree : " + n.ident);
        n.index = idx;
        return;
    }

    if (n.type == ND_IDENT)
    {
        // ident -> ref
        int idx = table.find(n.ident);
        if (idx == -1)
            throw std::runtime_error("Variable non declaree : " + n.ident);
        n.type = ND_REF;
        n.index = idx;
        return;
    }

    // autres noeuds : on descend
    for (int i = 0; i < (int)n.enfants.size(); i++)
        anasem(n.enfants[i]);
}

int nbvar()
{
    return table.count();
}