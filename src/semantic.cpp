#include <stdexcept>
#include <string>
#include "semantic.hpp"
#include "symbol.hpp"

static SymbolTable table;

void anasem(Node& n)
{
    if (n.type == ND_PROG)
    {
        bool main_trouve = false;
        for (int i = 0; i < (int)n.enfants.size(); i++)
        {
            anasem(n.enfants[i]);
            if (n.enfants[i].ident == "main")
                main_trouve = true;
        }
        if (!main_trouve)
            throw std::runtime_error("Pas de fonction main");
        return;
    }

    if (n.type == ND_FUNC)
    {
        // chaque fonction a sa table : les index repartent de 0
        table = SymbolTable();
        table.begin();
        for (int i = 0; i < (int)n.enfants.size(); i++)
            anasem(n.enfants[i]);
        table.end();

        // nombre de variables locales, pour le resn (sans les parametres)
        int nb_params = (int)n.enfants.size() - 1;
        n.valeur = table.count() - nb_params;
        return;
    }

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