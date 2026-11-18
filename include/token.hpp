#pragma once
#include <string>

enum TokenType {
    TOK_EOS,    //fin de flux
    TOK_CONST,
    TOK_IDENT,

    TOK_IF, 
    TOK_ELSE, 
    TOK_FOR, 
    TOK_WHILE, 
    TOK_DO,

    TOK_INT, 
    TOK_VOID,

    TOK_CONTINUE, 
    TOK_BREAK, 
    TOK_RETURN,
    
    TOK_PLUS,
    TOK_MINUS, 
    TOK_STAR, 
    TOK_PERCENT,
    TOK_SLASH,

    TOK_ASSIGN, //=
    TOK_LOWER,  //<
    TOK_GREATER,//>
    TOK_LOWEREQ,//<=
    TOK_GREATEREQ,//>=
    TOK_NOTEQ,  //!=
    TOK_EQ,     //==

    TOK_AND, // &&
    TOK_OR,  // ||
    TOK_NOT, // !

    TOK_LEFTPAREN, 
    TOK_RIGHTPAREN,
    TOK_LBRACKET, 
    TOK_RBRACKET,
    TOK_LBRACE, 
    TOK_RBRACE,
    TOK_COMMA, 
    TOK_SEMICOLON,
    TOK_DEBUG
};

struct Token {
    TokenType type;
    std::string ident;
    int valeur;
    int ligne;
};
