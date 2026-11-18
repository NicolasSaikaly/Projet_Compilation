#include "lexer.hpp"
#include "parser.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

int main(int argc, char* argv[]) {
    std::ifstream f(argv[1]);
    std::stringstream ss;
    ss << f.rdbuf();

    Lexer lex;
    lex.init(ss.str());

    Node arbre = anasynt(lex);
    afficher_node(arbre);
    return 0;
}