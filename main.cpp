#include "lexer.hpp"
#include <iostream>

int main() {
    Lexer lex;
    lex.init("debug 3;");

    while (lex.courant.type != TOK_EOS) {
        std::cout << tokenToString(lex.courant) << std::endl;
        lex.next();
    }
    return 0;
}