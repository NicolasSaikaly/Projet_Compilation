#pragma once
#include <string>
#include <vector>

enum NodeType {
    ND_CONST, 
    ND_IDENT, 
    ND_REF,  
    ND_NEG,   
    ND_NOT,  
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
    ND_EQ,        
    ND_NOTEQ,   
    ND_LOWER,     
    ND_LOWEREQ,   
    ND_GREATER,   
    ND_GREATEREQ, 
    ND_AND,       
    ND_OR,        
    ND_SEQ,    // int a, b; (sans portee)
    ND_COND,  // if : condition, vrai, [faux]
    ND_LOOP,  // boucle infinie
    ND_BREAK,
<<<<<<< HEAD
    ND_CALL,
    ND_FUNC,
    ND_RET,
    ND_PROGRAM
=======
    ND_PROG,
    ND_FUNC,
    ND_CALL,
    ND_RETURN
>>>>>>> 04d09b5633bfd2e21d4d0cda5987cc6c1f9f7f16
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