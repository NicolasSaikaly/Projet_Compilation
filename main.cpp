#include <iostream>
#include "analyse_lex.hpp"
#include "syntax.hpp"

int main()
{
    init("x = 3;");

    Node arbre = anasynt();

    afficher_node(arbre);

    return 0;
}