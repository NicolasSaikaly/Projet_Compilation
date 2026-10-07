#include "lexer.hpp"
#include "parser.hpp"
#include <iostream>

int main() {
    Lexer lex;
    lex.init("debug ((x));");

    Node arbre = anasynt(lex);
    afficher_node(arbre);
    return 0;
}