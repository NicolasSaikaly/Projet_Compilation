#include <stdexcept>
#include <string>
#include <map>
#include "semantic.hpp"
#include "symbol.hpp"

static SymbolTable table;
// fonctions deja vues 
static std::map<std::string, int> fonctions;

// ligne pour les messages d'erreur
static std::string ligne(const Node& n)
{
    return " ligne " + std::to_string(n.ligne);
}

static void anasemNode(Node& n, int profondeurBoucle)
{
    if (n.type == ND_PROG)
    {
        bool main_trouve = false;
        for (int i = 0; i < (int)n.enfants.size(); i++)
        {
            anasemNode(n.enfants[i], profondeurBoucle);
            if (n.enfants[i].ident == "main")
                main_trouve = true;
        }
        if (!main_trouve)
            throw std::runtime_error("Pas de fonction main");
        return;
    }

    if (n.type == ND_FUNC)
    {
        profondeurBoucle = 0;
        int nb_params = (int)n.enfants.size() - 1;
        // Le point d'entree MSM appelle main avec call 0.
        if (n.ident == "main" && nb_params != 0)
            throw std::runtime_error("La fonction main ne doit pas avoir de parametres" + ligne(n));
        if (fonctions.count(n.ident) > 0)
            throw std::runtime_error("Fonction deja definie : " + n.ident + ligne(n));
        fonctions[n.ident] = nb_params;
        // chaque fonction a sa table : les index repartent de 0
        table = SymbolTable();
        table.begin();
        for (int i = 0; i < (int)n.enfants.size(); i++)
            anasemNode(n.enfants[i], profondeurBoucle);
        table.end();

        n.valeur = table.count() - nb_params;
        return;
    }

    if (n.type == ND_BLOCK)
    {
        table.begin();
        for (int i = 0; i < (int)n.enfants.size(); i++)
            anasemNode(n.enfants[i], profondeurBoucle);
        table.end();
        return;
    }

    if (n.type == ND_DECL)
    {
        int idx = table.declare(n.ident);
        if (idx == -1)
            throw std::runtime_error("Variable deja declaree : " + n.ident + ligne(n));
        n.index = idx;
        return;
    }

    if (n.type == ND_IDENT)
    {
        int idx = table.find(n.ident);
        if (idx == -1)
            throw std::runtime_error("Variable non declaree : " + n.ident + ligne(n));
        n.type = ND_REF;
        n.index = idx;
        return;
    }

    if (n.type == ND_CALL)
    {
        if (fonctions.count(n.ident) == 0)
            throw std::runtime_error("Fonction non declaree : " + n.ident + ligne(n));
        if (fonctions[n.ident] != (int)n.enfants.size())
            throw std::runtime_error("Mauvais nombre d'arguments pour " + n.ident + ligne(n));
        // les arguments sont des expressions : on descend dedans
        for (int i = 0; i < (int)n.enfants.size(); i++)
            anasemNode(n.enfants[i], profondeurBoucle);
        return;
    }

    if (n.type == ND_ASSIGN)
    {
        if (n.enfants[0].type != ND_IDENT)
            throw std::runtime_error("On ne peut affecter qu'une variable" + ligne(n));
    }

    // Un break doit etre valide avant de commencer la generation de code.
    if (n.type == ND_BREAK && profondeurBoucle == 0)
        throw std::runtime_error("break en dehors d'une boucle" + ligne(n));
    if (n.type == ND_LOOP)
        profondeurBoucle++;

    // autres noeuds : on descend
    for (int i = 0; i < (int)n.enfants.size(); i++)
        anasemNode(n.enfants[i], profondeurBoucle);
}
void anasem(Node& n)
{
    fonctions.clear();
    table = SymbolTable();
    anasemNode(n, 0);
}
