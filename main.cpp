#include <iostream>
#include "analyse_lex.hpp"
#include "syntax.hpp"
#include "semantic.hpp"

void gennode(const Node& n);

int main()
{
        init(R"(
        if (1 == 1)
            if (1 == 2)
                debug 3;
            else
                debug 5;
    )");

    std::cout << ".start\n";

    while (!check(TOK_EOS)) {
        Node arbre = anasynt();
        arbre = anasem(arbre);
        gennode(arbre);
    }

    std::cout << "halt\n";
    return 0;
}