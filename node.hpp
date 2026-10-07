#pragma once
#include <string>
#include <vector>

enum NodeType {
    ND_CONST,  // (pas d'enfant)
    ND_IDENT, // le nom dans .ident
    ND_NEG,   // -P (1 enfant)
    ND_NOT,   // !P (1 enfant)
    ND_ADD,
    ND_SUB,
    ND_MUL,
    ND_DIV,
    ND_MOD,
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
Node node_i(NodeType type, const std::string& ident);
Node node_2(NodeType type, const Node& e1, const Node& e2);   // avec 2 enfants

std::string nodeTypeToString(NodeType type);
void afficher_node(const Node& n, int profondeur = 0);