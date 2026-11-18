#pragma once
#include <string>
#include <vector>

enum NodeType {
    ND_CONST,  // (pas d'enfant)
    ND_IDENT, // le nom dans .ident
    ND_REF,  // resolue par la semantique
    ND_NEG,   // -P (1 enfant)
    ND_NOT,   // !P (1 enfant)
    ND_ADD,
    ND_SUB,
    ND_MUL,
    ND_DIV,
    ND_DROP,
    ND_ASSIGN,
    ND_MOD,
    ND_DEBUG,    // debug E; (1 enfant : l'expression à afficher)
    ND_BLOCK,
    ND_DECL,
    ND_EQ,        // E == E
    ND_NOTEQ,     // E != E
    ND_LOWER,     // E < E
    ND_LOWEREQ,   // E <= E
    ND_GREATER,   // E > E
    ND_GREATEREQ, // E >= E
    ND_AND,       // E && E
    ND_OR,         // E || E
    ND_SEQ,  // suite d'instructions sans portee (int a, b;)
    ND_COND,  // if (E) I [else I] : 2 ou 3 enfants (condition, vrai, faux)
    ND_LOOP,// boucle infinie : 1 enfant (le corps, qui contient le break)
    ND_BREAK// sortie de la boucle la plus proche (pas d'enfant)
};

struct Node {
    NodeType type;
    int valeur = 0;
    std::string ident;
    int ligne = 0;
    int index = 0;
    std::vector<Node> enfants;
};

Node node_v(NodeType type, int valeur);       // sans enfant avec une valeur
Node node_1(NodeType type, const Node& e1);   // avec 1 enfant
Node node_i(NodeType type, const std::string& ident);
Node node_2(NodeType type, const Node& e1, const Node& e2);   // avec 2 enfants
Node node(NodeType type);
void ajouter_enfant(Node& parent, const Node& enfant);

std::string nodeTypeToString(NodeType type);
void afficher_node(const Node& n, int profondeur = 0);