#include <iostream>
#include <stdexcept>
#include "node.hpp"

void gennode(const Node& n)
{
    switch (n.type) {
        case ND_CONST:
            std::cout << "push " << n.valeur << '\n';
            return;

        case ND_DEBUG:
            gennode(n.enfants[0]);
            std::cout << "dbg\n";
            return;

        
        case ND_EQ:
            gennode(n.enfants[0]);
            gennode(n.enfants[1]);
            std::cout << "cmpeq\n";
            return;

                case ND_COND: {
            static int prochainLabel = 0;
            const int numero = prochainLabel++;
            const bool avecElse = n.enfants.size() == 3;

            // Évaluer la condition, puis sauter si elle est fausse.
            gennode(n.enfants[0]);
            std::cout << "jumpf " << (avecElse ? "sinon" : "fin")
                      << numero << '\n';

            // Générer la branche vraie.
            gennode(n.enfants[1]);

            if (avecElse) {
                // Après la branche vraie, passer par-dessus le else.
                std::cout << "jump fin" << numero << '\n';
                std::cout << ".sinon" << numero << '\n';
                gennode(n.enfants[2]);
            }

            std::cout << ".fin" << numero << '\n';
            return;
        }

        case ND_BLOCK:
            for (const Node& instruction : n.enfants) {
                gennode(instruction);
            }
            return;

        default:
            throw std::runtime_error("Type de noeud non gere par gennode");
    }
}