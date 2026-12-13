#include <stdexcept>
#include <string>
#include <map>
#include "semantic.hpp"
#include "symbol.hpp"

static SymbolTable table;
// fonctions deja vues 
static std::map<std::string, int> fonctions;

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
        int nb_params = (int)n.enfants.size() - 1;
        if (fonctions.count(n.ident) > 0)
            throw std::runtime_error("Fonction deja definie : " + n.ident);
        fonctions[n.ident] = nb_params;
        // chaque fonction a sa table : les index repartent de 0
        table = SymbolTable();
        table.begin();
        for (int i = 0; i < (int)n.enfants.size(); i++)
            anasem(n.enfants[i]);
        table.end();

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

    if (n.type == ND_CALL)
    {
        if (fonctions.count(n.ident) == 0)
            throw std::runtime_error("Fonction non declaree : " + n.ident);
        if (fonctions[n.ident] != (int)n.enfants.size())
            throw std::runtime_error("Mauvais nombre d'arguments pour " + n.ident);
        // les arguments sont des expressions : on descend dedans
        for (int i = 0; i < (int)n.enfants.size(); i++)
            anasem(n.enfants[i]);
        return;
    }

    if (n.type == ND_ASSIGN)
    {
        if (n.enfants[0].type != ND_IDENT)
            throw std::runtime_error("On ne peut affecter qu'une variable");
    }

    // autres noeuds : on descend
    for (int i = 0; i < (int)n.enfants.size(); i++)
        anasem(n.enfants[i]);
}