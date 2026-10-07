#include "node.hpp"
#include <iostream>

Node node(NodeType type)
{
    Node n;
    n.type = type;
    n.valeur = 0;
    n.ident = "";
    n.ligne = 0;
    n.adresse = -1;

    return n;
}

Node node_v(NodeType type, int valeur)
{
    Node n;
    n.type = type;
    n.valeur = valeur;
    n.ident = "";
    n.ligne = 0;
    n.adresse = -1;

    return n;
}

Node node_i(NodeType type, const std::string& ident)
{
    Node n;
    n.type = type;
    n.valeur = 0;
    n.ident = ident;
    n.ligne = 0;
    n.adresse = -1;

    return n;
}

Node node_1(NodeType type, const Node& e1)
{
    Node n;
    n.type = type;
    n.valeur = 0;
    n.ident = "";
    n.ligne = 0;
    n.adresse = -1;

    n.enfants.push_back(e1);

    return n;
}

Node node_2(NodeType type, const Node& e1, const Node& e2)
{
    Node n;
    n.type = type;
    n.valeur = 0;
    n.ident = "";
    n.ligne = 0;
    n.adresse = -1;

    n.enfants.push_back(e1);
    n.enfants.push_back(e2);

    return n;
}

void ajouter_enfant(Node& parent, const Node& enfant)
{
    parent.enfants.push_back(enfant);
}

void afficher_node(const Node& n, int profondeur)
{
    for (int i = 0; i < profondeur; i++)
        std::cout << "  ";

    std::cout << n.type;

    if (n.type == ND_CONST)
    std::cout << " (" << n.valeur << ")";

    if (n.type == ND_IDENT || n.type == ND_DECL)
        std::cout << " (" << n.ident << ", adresse=" << n.adresse << ")";

    std::cout << std::endl;

    for (const Node& enfant : n.enfants)
        afficher_node(enfant, profondeur + 1);
}