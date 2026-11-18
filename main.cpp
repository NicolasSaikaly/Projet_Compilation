#include "lexer.hpp"
#include "parser.hpp"
#include "gen.hpp"
#include "semantic.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char* argv[]) {
    // il faut exactement un argument : le fichier a compiler
    if (argc != 2) {
        std::cerr << "Usage : " << argv[0] << " fichier.c" << std::endl;
        return 1;
    }

    std::ifstream f(argv[1]);
    if (!f) {
        std::cerr << "Erreur : impossible d'ouvrir " << argv[1] << std::endl;
        return 1;
    }

    std::stringstream ss;
    ss << f.rdbuf();

    // toutes les erreurs du compilateur sont des std::runtime_error :
    // on affiche le message sur la sortie d'erreur et on sort avec le code 1
    try {
        Lexer lex;
        lex.init(ss.str());

        Node arbre = anasynt(lex);
        anasem(arbre);
        gencode(arbre, nbvar());
    }
    catch (const std::runtime_error& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }

    return 0;
}