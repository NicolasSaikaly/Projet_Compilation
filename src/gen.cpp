#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "gen.hpp"

// compteurs de labels : ifend0, ifend1... et loop0, loop1...
static int labelCond = 0;
static int labelLoop = 0;

// boucles en cours : un break saute a la fin de la derniere
static std::vector<int> pileBoucles;

// Les labels de controle et .start sont reserves par le generateur.
// '@' ne peut pas apparaitre dans un identifiant du langage source,
// mais est accepte dans un label MSM : aucun nom source ne peut le masquer.
static std::string labelFonction(const std::string& nom)
{
    if (nom == "start" || nom.compare(0, 5, "ifend") == 0 ||
        nom.compare(0, 8, "skipelse") == 0 || nom.compare(0, 4, "loop") == 0)
        return "@" + nom;
    return nom;
}

static void gennode(const Node& n)
{
    switch (n.type)
    {
        case ND_CONST:
            std::cout << "push " << n.valeur << "\n";
            break;

        case ND_DEBUG:
            gennode(n.enfants[0]);
            std::cout << "dbg\n";
            break;

        case ND_SEQ:
        case ND_BLOCK:
            for (int i = 0; i < (int)n.enfants.size(); i++)
                gennode(n.enfants[i]);
            break;

        case ND_ADD:
        case ND_SUB:
        case ND_MUL:
        case ND_DIV:
        case ND_MOD:
            // gauche, droite, puis l'instruction
            gennode(n.enfants[0]);
            gennode(n.enfants[1]);

            if (n.type == ND_ADD) std::cout << "add\n";
            if (n.type == ND_SUB) std::cout << "sub\n";
            if (n.type == ND_MUL) std::cout << "mul\n";
            if (n.type == ND_DIV) std::cout << "div\n";
            if (n.type == ND_MOD) std::cout << "mod\n";
            break;

        case ND_DROP:
            // E ; laisse une valeur sur la pile : on la jette
            gennode(n.enfants[0]);
            std::cout << "drop 1\n";
            break;

        case ND_NEG:
            // pas de neg dans msm : -x s'ecrit 0 - x
            std::cout << "push 0\n";
            gennode(n.enfants[0]);
            std::cout << "sub\n";
            break;

        case ND_NOT:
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
            // rien a generer
            break;

        case ND_REF:
            std::cout << "get " << n.index << "\n";
            break;

        case ND_ASSIGN:
            // E, dup (la valeur de l'affectation), set
            gennode(n.enfants[1]);
            std::cout << "dup\n";
            std::cout << "set " << n.enfants[0].index << "\n";
            break;

        case ND_COND:
        {
            // numero pris avant de generer les corps (if imbriques)
            int num = labelCond;
            labelCond++;

            gennode(n.enfants[0]);
            std::cout << "jumpf ifend" << num << "\n";
            gennode(n.enfants[1]);

            if (n.enfants.size() == 3)
            {
                std::cout << "jump skipelse" << num << "\n";
                std::cout << ".ifend" << num << "\n";
                gennode(n.enfants[2]);
                std::cout << ".skipelse" << num << "\n";
            }
            else
            {
                std::cout << ".ifend" << num << "\n";
            }
            break;
        }

        case ND_LOOP:
        {
            int num = labelLoop;
            labelLoop++;
            pileBoucles.push_back(num);

            std::cout << ".loop" << num << "\n";
            gennode(n.enfants[0]);
            std::cout << "jump loop" << num << "\n";
            std::cout << ".loopend" << num << "\n";

            pileBoucles.pop_back();
            break;
        }

        case ND_BREAK:
            if (pileBoucles.empty())
                throw std::runtime_error("break en dehors d'une boucle");
            std::cout << "jump loopend" << pileBoucles.back() << "\n";
            break;

        case ND_PROG:
            for (int i = 0; i < (int)n.enfants.size(); i++)
                gennode(n.enfants[i]);
            // point d'entree
            std::cout << ".start\n";
            std::cout << "prep " << labelFonction("main") << "\n";
            std::cout << "call 0\n";
            std::cout << "halt\n";
            break;

        case ND_FUNC:
            std::cout << "." << labelFonction(n.ident) << "\n";
            std::cout << "resn " << n.valeur << "\n";
            for (int i = 0; i < (int)n.enfants.size(); i++)
                gennode(n.enfants[i]);
            // return 0 implicite
            std::cout << "push 0\n";
            std::cout << "ret\n";
            break;

        case ND_CALL:
            std::cout << "prep " << labelFonction(n.ident) << "\n";
            for (int i = 0; i < (int)n.enfants.size(); i++)
                gennode(n.enfants[i]);
            std::cout << "call " << n.enfants.size() << "\n";
            break;

        case ND_RETURN:
            gennode(n.enfants[0]);
            std::cout << "ret\n";
            break;

        default:
            throw std::runtime_error("gennode : noeud pas encore gere");
    }
}

void gencode(const Node& arbre)
{
    gennode(arbre);
}
