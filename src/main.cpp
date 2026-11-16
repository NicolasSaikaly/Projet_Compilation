#include <iostream>
#include "analyse_lex.hpp"
#include "syntax.hpp"
#include "semantic.hpp"

void gennode(const Node& n);

int main()
{
        const std::string source(
        (std::istreambuf_iterator<char>(std::cin)),
        std::istreambuf_iterator<char>()
    );
    init(source);

    std::cout << ".start\n";

    while (!check(TOK_EOS)) {
        Node arbre = anasynt();
        arbre = anasem(arbre);
        gennode(arbre);
    }

    std::cout << "halt\n";
    return 0;
}