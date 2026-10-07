#include "node.hpp"
#include <iostream>

Node node_v(NodeType type, int valeur) {
    Node n;
    n.type = type;
    n.valeur = valeur;
    return n;
}

Node node_1(NodeType type, const Node& e1) {
    Node n;
    n.type = type;
    n.enfants.push_back(e1);
    return n;
}

Node node_i(NodeType type, const std::string& ident) {
    Node n;
    n.type = type;
    n.ident = ident;
    return n;
}

Node node_2(NodeType type, const Node& e1, const Node& e2) {
    Node n;
    n.type = type;
    n.enfants.push_back(e1);
    n.enfants.push_back(e2);
    return n;
}

std::string nodeTypeToString(NodeType type) {
    switch (type) {
        case ND_CONST: return "CONST";
        case ND_DEBUG: return "DEBUG";
        case ND_NEG: return "NEG";
        case ND_NOT: return "NOT";
        case ND_IDENT: return "IDENT";
        case ND_ADD: return "ADD";
        case ND_SUB: return "SUB";
        case ND_MUL: return "MUL";
        case ND_DIV: return "DIV";
        case ND_MOD: return "MOD";
    }
    return "?";
}

void afficher_node(const Node& n, int profondeur) {
    for (int i = 0; i < profondeur; i++) std::cout << "  ";
    std::cout << nodeTypeToString(n.type);
    if (n.type == ND_CONST) std::cout << " (" << n.valeur << ")";
    if (n.type == ND_IDENT) std::cout << " (" << n.ident << ")";
    std::cout << std::endl;
    for (const Node& e : n.enfants) afficher_node(e, profondeur + 1);
}