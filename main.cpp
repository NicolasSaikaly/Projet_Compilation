#include "lexer.hpp"
#include <iostream>

int main() {
    std::string code = "if (a + 12) { return a; }";

    Lexer lex;
    lex.init(code);

    while (lex.courant.type != TOK_EOS) {
        std::cout << "type=" << lex.courant.type
                  << " ident=" << lex.courant.ident
                  << " valeur=" << lex.courant.valeur
                  << " ligne=" << lex.courant.ligne
                  << std::endl;
        lex.next();
    }
    std::cout << "EOS" << std::endl;

    return 0;
}