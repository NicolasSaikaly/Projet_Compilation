#pragma once
#include <string>
#include <vector>

enum NodeType {
    ND_CONST,
    ND_IDENT,
    ND_NEG,
    ND_NOT,
    ND_ADD,
    ND_SUB,
    ND_MUL,
    ND_DIV,
    ND_MOD,
    ND_NOTEQ,
    ND_LOWER,
    ND_GREATER,
    ND_LOWEREQ,
    ND_GREATEREQ,
    ND_AND,
    ND_OR,
    ND_ASSIGN,
    ND_DROP,
    ND_DEBUG,
    ND_BLOCK,
    ND_DECL,
    ND_EQ,
    ND_COND
};

struct Node {
    NodeType type;
    int valeur;
    std::string ident;
    int ligne;
    int adresse;

    std::vector<Node> enfants;
};


Node node(NodeType type);

// Node sans enfant
Node node_v(NodeType type, int valeur);

// Node contenant un identifiant
Node node_i(NodeType type, const std::string& ident);

// Node avec 1 enfant
Node node_1(NodeType type, const Node& e1);

// Node avec 2 enfants
Node node_2(NodeType type, const Node& e1, const Node& e2);

// Ajouter un enfant à un Node
void ajouter_enfant(Node& parent, const Node& enfant);

void afficher_node(const Node& n, int profondeur = 0);