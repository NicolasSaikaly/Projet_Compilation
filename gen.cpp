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

        case ND_ADD:
        case ND_SUB:
        case ND_MUL:
        case ND_DIV:
        case ND_MOD:
            // on empile d'abord l'operande de gauche, puis celui de droite
            gennode(n.enfants[0]);
            gennode(n.enfants[1]);

            // puis l'instruction qui depile les deux et empile le resultat
            if (n.type == ND_ADD) std::cout << "add\n";
            if (n.type == ND_SUB) std::cout << "sub\n";
            if (n.type == ND_MUL) std::cout << "mul\n";
            if (n.type == ND_DIV) std::cout << "div\n";
            if (n.type == ND_MOD) std::cout << "mod\n";
            break;

        case ND_DROP:
            // une expression utilisee comme instruction (E ;) laisse une
            // valeur sur la pile : on la jette
            gennode(n.enfants[0]);
            std::cout << "drop 1\n";
            break;
        
        case ND_NEG:
            // pas d'instruction "neg" dans msm : -x s'ecrit 0 - x
            std::cout << "push 0\n";
            gennode(n.enfants[0]);
            std::cout << "sub\n";
            break;
        
                case ND_NOT:
            // !x : on calcule x, puis not
            gennode(n.enfants[0]);
            std::cout << "not\n";
            break;

        case ND_EQ:
        case ND_NOTEQ:
        case ND_LOWER:
        case ND_LOWEREQ:
        case ND_GREATER:
        case ND_GREATEREQ:
        case ND_AND:
        case ND_OR:
            gennode(n.enfants[0]);
            gennode(n.enfants[1]);

            if (n.type == ND_EQ)        std::cout << "cmpeq\n";
            if (n.type == ND_NOTEQ)     std::cout << "cmpne\n";
            if (n.type == ND_LOWER)     std::cout << "cmplt\n";
            if (n.type == ND_LOWEREQ)   std::cout << "cmple\n";
            if (n.type == ND_GREATER)   std::cout << "cmpgt\n";
            if (n.type == ND_GREATEREQ) std::cout << "cmpge\n";
            if (n.type == ND_AND)       std::cout << "and\n";
            if (n.type == ND_OR)        std::cout << "or\n";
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