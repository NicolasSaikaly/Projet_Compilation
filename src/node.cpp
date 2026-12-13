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

Node node(NodeType type) {
    Node n;
    n.type = type;
    return n;
}

void ajouter_enfant(Node& parent, const Node& enfant) {
    parent.enfants.push_back(enfant);
}

std::string nodeTypeToString(NodeType type) {
    switch (type) {
        case ND_CONST: return "CONST";
        case ND_DEBUG: return "DEBUG";
        case ND_NEG: return "NEG";
        case ND_REF: return "REF";
        case ND_NOT: return "NOT";
        case ND_IDENT: return "IDENT";
        case ND_ADD: return "ADD";
        case ND_SUB: return "SUB";
        case ND_MUL: return "MUL";
        case ND_DIV: return "DIV";
        case ND_MOD: return "MOD";
        case ND_ASSIGN: return "ASSIGN";
        case ND_DROP:  return "DROP";
        case ND_BLOCK: return "BLOCK";
        case ND_DECL:  return "DECL";
        case ND_EQ: return "EQ";
        case ND_NOTEQ: return "NOTEQ";
        case ND_LOWER: return "LOWER";
        case ND_LOWEREQ: return "LOWEREQ";
        case ND_GREATER: return "GREATER";
        case ND_GREATEREQ: return "GREATEREQ";
        case ND_AND: return "AND";
        case ND_OR: return "OR";
        case ND_SEQ: return "SEQ";
        case ND_COND: return "COND";
        case ND_LOOP: return "LOOP";
        case ND_BREAK: return "BREAK";
<<<<<<< HEAD
        case ND_CALL: return "CALL";
        case ND_FUNC:    return "FUNC";
        case ND_RET:     return "RET";
        case ND_PROGRAM: return "PROGRAM";
=======
        case ND_PROG: return "PROG";
        case ND_FUNC: return "FUNC";
        case ND_CALL: return "CALL";
        case ND_RETURN: return "RETURN";
>>>>>>> 04d09b5633bfd2e21d4d0cda5987cc6c1f9f7f16
    }
    return "?";
}

void afficher_node(const Node& n, int profondeur) {
    for (int i = 0; i < profondeur; i++) std::cout << "  ";
    std::cout << nodeTypeToString(n.type);
    if (n.type == ND_CONST) std::cout << " (" << n.valeur << ")";
    if (n.type == ND_IDENT) std::cout << " (" << n.ident << ")";
    if (n.type == ND_REF) std::cout << " (" << n.ident << ", index " << n.index << ")";
    if (n.type == ND_DECL) std::cout << " (" << n.ident << ")";
    std::cout << std::endl;
    for (const Node& e : n.enfants) afficher_node(e, profondeur + 1);
}