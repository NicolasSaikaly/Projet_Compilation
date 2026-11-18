#include <iostream>
#include <stdexcept>
#include "gen.hpp"

//genere le code d'un noeud et ses enfants
static void gennode(const Node& n)
{
    switch (n.type)
    {
        case ND_CONST:
            // constante : on la met sur la pile
            std::cout << "push " << n.valeur << "\n";
            break;

        case ND_DEBUG:
            // calcule la valeur, puis on l'affiche
            gennode(n.enfants[0]);
            std::cout << "dbg\n";
            break;

        case ND_BLOCK:
            // un bloc : on genere chaque instruction dans l'ordre
            for (int i = 0; i < (int)n.enfants.size(); i++)
                gennode(n.enfants[i]);
            break;

        default:
            throw std::runtime_error("gennode : noeud pas encore gere");
    }
}

void gencode(const Node& arbre)
{
    std::cout << ".start\n";

    // on reserve la place des variables au debut
    // pour l'instant il n'y a pas de variables : 0
    // (a l'etape des variables, ce 0 deviendra le nombre de variables)
    std::cout << "resn 0\n";

    gennode(arbre);
    std::cout << "halt\n";
}