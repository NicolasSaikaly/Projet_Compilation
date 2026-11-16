#include <iostream>
#include <cctype>
#include <stdexcept>
#include "analyse_lex.hpp"
#include "token.hpp"

Token tokenCourant;

std::string source;
size_t pos = 0;
int ligne = 1;

void init(const std::string& code)
{
    source = code;
    pos = 0;
    ligne = 1;
    next();
}

void next()
{
    // Ignorer les espaces et les retours à la ligne
    while (pos < source.size() &&
           std::isspace((unsigned char)source[pos])) {
        if (source[pos] == '\n') {
            ligne++;
        }
        pos++;
    }

    // Fin du programme
    if (pos >= source.size()) {
        tokenCourant = {TOK_EOS, "", 0, ligne};
        return;
    }

    char c = source[pos];

    // Nombres
    if (std::isdigit((unsigned char)c)) {
        int valeur = 0;

        while (pos < source.size() &&
               std::isdigit((unsigned char)source[pos])) {
            valeur = valeur * 10 + (source[pos] - '0');
            pos++;
        }

        tokenCourant = {TOK_CONST, "", valeur, ligne};
        return;
    }

    // Identifiants et mots-clés
    if (std::isalpha((unsigned char)c) || c == '_') {
        std::string id;

        while (pos < source.size() &&
               (std::isalnum((unsigned char)source[pos]) ||
                source[pos] == '_')) {
            id += source[pos];
            pos++;
        }

        if (id == "debug") {
            tokenCourant = {TOK_DEBUG, "", 0, ligne};
        } else if (id == "int") {
            tokenCourant = {TOK_INT, "", 0, ligne};
        } else if (id == "if") {
            tokenCourant = {TOK_IF, "", 0, ligne};
        } else if (id == "else") {
            tokenCourant = {TOK_ELSE, "", 0, ligne};
        } else {
            tokenCourant = {TOK_IDENT, id, 0, ligne};
        }

        return;
    }

    // Symboles et opérateurs
    switch (c) {
        case '+':
            tokenCourant = {TOK_PLUS, "", 0, ligne};
            pos++;
            return;

        case '-':
            tokenCourant = {TOK_MINUS, "", 0, ligne};
            pos++;
            return;

        case '*':
            tokenCourant = {TOK_STAR, "", 0, ligne};
            pos++;
            return;

        case '/':
            tokenCourant = {TOK_SLASH, "", 0, ligne};
            pos++;
            return;

        case '%':
            tokenCourant = {TOK_PERCENT, "", 0, ligne};
            pos++;
            return;

        case '!':
            tokenCourant = {TOK_NOT, "", 0, ligne};
            pos++;
            return;

        case '(':
            tokenCourant = {TOK_LEFTPAREN, "", 0, ligne};
            pos++;
            return;

        case ')':
            tokenCourant = {TOK_RIGHTPAREN, "", 0, ligne};
            pos++;
            return;

        case '{':
            tokenCourant = {TOK_LBRACE, "", 0, ligne};
            pos++;
            return;

        case '}':
            tokenCourant = {TOK_RBRACE, "", 0, ligne};
            pos++;
            return;

        case ';':
            tokenCourant = {TOK_SEMICOLON, "", 0, ligne};
            pos++;
            return;

        case '=':
            pos++;
            if (pos < source.size() && source[pos] == '=') {
                pos++;
                tokenCourant = {TOK_EQ, "", 0, ligne};
            } else {
                tokenCourant = {TOK_ASSIGN, "", 0, ligne};
            }
            return;
    }

    throw std::runtime_error(
        "Caractere inattendu ligne " + std::to_string(ligne)
    );
}

int check(int type)
{
    return tokenCourant.type == type;
}

void accept(int type)
{
    if (check(type)) {
        next();
    } else {
        throw std::runtime_error(
            "Token inattendu ligne " +
            std::to_string(tokenCourant.ligne)
        );
    }
}