#include <iostream>
#include <stdexcept>
#include <vector>
#include "gen.hpp"

// numero du prochain label de condition (ifend0, ifend1, ...)
static int labelCond = 0;

// numero du prochain label de boucle (loop0, loop1, ...)
static int labelLoop = 0;

// numeros des boucles en cours de generation (la derniere est la plus
// interne) : un break saute a la fin de cette derniere
static std::vector<int> pileBoucles;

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
        
        case ND_SEQ:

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

        case ND_DECL:
            // une declaration ne genere aucun code
            break;

        case ND_REF:
            // lire une variable : on empile sa valeur
            std::cout << "get " << n.index << "\n";
            break;

        case ND_ASSIGN:
            // a = E : on calcule E, on garde une copie (le resultat de
            // l'affectation), et on range l'autre dans la variable
            gennode(n.enfants[1]);
            std::cout << "dup\n";
            std::cout << "set " << n.enfants[0].index << "\n";
            break;

        case ND_COND:
        {
            // on prend notre numero avant de generer les corps,
            // pour que les if imbriques aient des numeros plus grands
            int num = labelCond;
            labelCond++;

            gennode(n.enfants[0]);                      // la condition
            std::cout << "jumpf ifend" << num << "\n";  // faux : on saute le corps vrai
            gennode(n.enfants[1]);                      // le corps vrai

            if (n.enfants.size() == 3)
            {
                // avec else : on saute le else apres le corps vrai
                std::cout << "jump skipelse" << num << "\n";
                std::cout << ".ifend" << num << "\n";
                gennode(n.enfants[2]);                  // le corps du else
                std::cout << ".skipelse" << num << "\n";
            }
            else
            {
                // sans else : la fin du if est juste apres le corps
                std::cout << ".ifend" << num << "\n";
            }
            break;
        }

        case ND_LOOP:
        {
            int num = labelLoop;
            labelLoop++;
            pileBoucles.push_back(num);   // on entre dans la boucle

            std::cout << ".loop" << num << "\n";
            gennode(n.enfants[0]);        // le if (cond) corps else break
            std::cout << "jump loop" << num << "\n";   // on recommence
            std::cout << ".loopend" << num << "\n";    // la sortie

            pileBoucles.pop_back();       // on sort de la boucle
            break;
        }

        case ND_BREAK:
            if (pileBoucles.empty())
                throw std::runtime_error("break en dehors d'une boucle");
            std::cout << "jump loopend" << pileBoucles.back() << "\n";
            break;

        default:
            throw std::runtime_error("gennode : noeud pas encore gere");
    }
}

// nbvar : nombre de variables du programme (donne par l'analyse semantique)
void gencode(const Node& arbre, int nbvar)
{
    std::cout << ".start\n";

    // on reserve la place de toutes les variables au debut
    std::cout << "resn " << nbvar << "\n";

    gennode(arbre);
    std::cout << "halt\n";
}