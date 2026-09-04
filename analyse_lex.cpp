#include <iostream>
#include "analyse_lex.hpp"
#include "token.hpp"

Token tokenCourant;

void init() {
    next();
}

void next() {
    //  
}

int check(int type) {
    return tokenCourant.type == type;
}

void accept(int type) {
    if (check(type)) {
        next();
    }
    else {
        std::cerr << "Erreur : token inattendu" << std::endl;
    }
}