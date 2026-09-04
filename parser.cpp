
#include <iostream>
#include "token.hpp"
#include "analyse_lex.hpp"

Token tokenCourant;


void init() {
    next();
}


int check(int type) {
    return tokenCourant.type == type;
}


void accept(int type) {
    if (check(type)) {
        next();
    }
    else {
        std::cerr << "Erreur syntaxique : token inattendu"
                  << " ligne " << tokenCourant.ligne
                  << std::endl;
    }
}