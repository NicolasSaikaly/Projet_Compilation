#include <iostream>
#include "analyse_lex.hpp"
#include "syntax.hpp"
#include "semantic.hpp"

int main()
{
    init("int x; { int x; x = 3; } x = 4;");

    while (!check(TOK_EOS)) {
        Node arbre = anasynt();

        arbre = anasem(arbre);

        afficher_node(arbre);
    }

    return 0;
}