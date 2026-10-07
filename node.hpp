#pragma once
#include <string>
#include <vector>

enum NodeType {
    ND_CONST,   // une constante (pas d'enfant la valeur est dans .valeur)
    ND_DEBUG    // debug E; (1 enfant : l'expression à afficher)
};

struct Node {
    NodeType type;
    int valeur = 0;
    std::string ident;
    int ligne = 0;
    std::vector<Node> enfants;
};

Node node_v(NodeType type, int valeur);       // sans enfant avec une valeur
Node node_1(NodeType type, const Node& e1);   // avec 1 enfant

std::string nodeTypeToString(NodeType type);
void afficher_node(const Node& n, int profondeur = 0);