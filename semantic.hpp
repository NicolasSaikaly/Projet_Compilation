#ifndef SEMANTIC_HPP
#define SEMANTIC_HPP

#include "node.hpp"

// Parcourt l'arbre : donne un index a chaque variable declaree,
// et transforme chaque ND_IDENT en ND_REF avec l'index de sa declaration
void anasem(Node& n);

// Nombre de variables declarees dans tout le programme
int nbvar();

#endif