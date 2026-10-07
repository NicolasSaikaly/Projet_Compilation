#include "node.hpp"

int main() {
    Node arbre = node_1(ND_DEBUG, node_v(ND_CONST, 3));
    afficher_node(arbre);
    return 0;
}