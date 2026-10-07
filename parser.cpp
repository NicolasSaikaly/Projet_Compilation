#include "parser.hpp"
#include <stdexcept>

static Node E(Lexer& lex);

static Node A(Lexer& lex) {
    if (lex.courant.type == TOK_CONST) {
        int valeur = lex.courant.valeur;
        lex.next();
        return node_v(ND_CONST, valeur);
    }
    if (lex.courant.type == TOK_IDENT) {
        std::string nom = lex.courant.ident;
        lex.next();
        return node_i(ND_IDENT, nom);
    }
    if (lex.check(TOK_LEFTPAREN)) {
        Node e = E(lex);
        lex.accept(TOK_RIGHTPAREN);
        return e;
    }
    throw std::runtime_error("Expression invalide ligne " + std::to_string(lex.courant.ligne));
}

// I → debug E ;
static Node I(Lexer& lex) {
    lex.accept(TOK_DEBUG);
    Node e = E(lex);
    lex.accept(TOK_SEMICOLON);
    return node_1(ND_DEBUG, e);
}

Node anasynt(Lexer& lex) {
    return I(lex);
}

static Node P(Lexer& lex) {
    if (lex.check(TOK_MINUS)) {
        Node p = P(lex);
        return node_1(ND_NEG, p);
    }
    if (lex.check(TOK_NOT)) {
        Node p = P(lex);
        return node_1(ND_NOT, p);
    }
    return A(lex);
}

// E → P
static Node E(Lexer& lex) {
    return P(lex);
}