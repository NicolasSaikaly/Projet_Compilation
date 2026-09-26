#pragma once
#include "token.hpp"
#include <string>

class Lexer {
    public:
        void init(const std::string& code);
        void next();
        bool check(TokenType type);
        void accept(TokenType type);

        Token courant;
        Token last;

    private:
        std::string source;
        size_t pos = 0;
        int ligne = 1;
};

std::string tokenToString(const Token& t);