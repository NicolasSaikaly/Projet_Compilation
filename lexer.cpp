#include "lexer.hpp"
#include <cctype>
#include <stdexcept>

void Lexer::init(const std::string& code)
{
    source = code;
    pos = 0;
    ligne = 1;
    next();
}

void Lexer::next()
{
    last = courant;

    // on saute les espaces et les commentaires, jusqu'a un vrai caractere
    while (pos < source.size())
    {
        if (std::isspace((unsigned char)source[pos]))
        {
            if (source[pos] == '\n') ligne++;
            pos++;
        }
        else if (source[pos] == '/' && pos + 1 < source.size() && source[pos + 1] == '/')
        {
            // commentaire de ligne : on avance jusqu'a la fin de la ligne
            // (le '\n' sera saute par le premier cas, ce qui compte la ligne)
            while (pos < source.size() && source[pos] != '\n')
                pos++;
        }
        else if (source[pos] == '/' && pos + 1 < source.size() && source[pos + 1] == '*')
        {
            // commentaire bloc : on saute "/*", puis tout jusqu'a "*/"
            pos += 2;
            while (pos + 1 < source.size() && !(source[pos] == '*' && source[pos + 1] == '/'))
            {
                if (source[pos] == '\n') ligne++;
                pos++;
            }
            if (pos + 1 >= source.size())
                throw std::runtime_error("Commentaire non ferme ligne " + std::to_string(ligne));
            pos += 2; // on saute "*/"
        }
        else
        {
            break; // un vrai caractere : on sort
        }
    }

    if (pos >= source.size())
    {
        courant = Token{TOK_EOS, "", 0, ligne};
        return;
    }

    char c = source[pos];

    switch (c)
    { // operateur à 1 ou 2 caracteres
        case '+': courant = Token{TOK_PLUS, "", 0, ligne}; pos++; return;
        case '-': courant = Token{TOK_MINUS, "", 0, ligne}; pos++; return;
        case '*': courant = Token{TOK_STAR, "", 0, ligne}; pos++; return;
        case '%': courant = Token{TOK_PERCENT, "", 0, ligne}; pos++; return;
        case '/': courant = Token{TOK_SLASH, "", 0, ligne}; pos++; return;
        case '(': courant = Token{TOK_LEFTPAREN, "", 0, ligne}; pos++; return;
        case ')': courant = Token{TOK_RIGHTPAREN, "", 0, ligne}; pos++; return;
        case '{': courant = Token{TOK_LBRACE, "", 0, ligne}; pos++; return;
        case '}': courant = Token{TOK_RBRACE, "", 0, ligne}; pos++; return;
        case '[': courant = Token{TOK_LBRACKET, "", 0, ligne}; pos++; return;
        case ']': courant = Token{TOK_RBRACKET, "", 0, ligne}; pos++; return;
        case ',': courant = Token{TOK_COMMA, "", 0, ligne}; pos++; return;
        case ';': courant = Token{TOK_SEMICOLON, "", 0, ligne}; pos++; return;

        case '=':
            pos++;
            if (pos < source.size() && source[pos] == '=') {
                pos++;
                courant = Token{TOK_EQ, "", 0, ligne};
            } else {
                courant = Token{TOK_ASSIGN, "", 0, ligne};
            }
            return;
        
        case '<':
            pos++;
            if (pos < source.size() && source[pos] == '=') {
                pos++;
                courant = Token{TOK_LOWEREQ, "", 0, ligne};
            } else {
                courant = Token{TOK_LOWER, "", 0, ligne};
            }
            return;

        case '>':
            pos++;
            if (pos < source.size() && source[pos] == '=') {
                pos++;
                courant = Token{TOK_GREATEREQ, "", 0, ligne};
            } else {
                courant = Token{TOK_GREATER, "", 0, ligne};
            }
            return;

        case '!':
            pos++;
            if (pos < source.size() && source[pos] == '=') {
                pos++;
                courant = Token{TOK_NOTEQ, "", 0, ligne};
            } else {
                courant = Token{TOK_NOT, "", 0, ligne};
            }
            return;

        case '&':
            pos++;
            if (pos < source.size() && source[pos] == '&') {
                pos++;
                courant = Token{TOK_AND, "", 0, ligne};
                return;
            }
            throw std::runtime_error("Caractere inattendu '&' a la ligne " + std::to_string(ligne));

        case '|':
            pos++;
            if (pos < source.size() && source[pos] == '|') {
                pos++;
                courant = Token{TOK_OR, "", 0, ligne};
                return;
            }
            throw std::runtime_error("Caractere inattendu '|' a la ligne " + std::to_string(ligne));

    }

    //nombres
    if (std::isdigit((unsigned char)c)) {
        int val = 0;
        while (pos < source.size() && std::isdigit((unsigned char)source[pos])) {
            val = val * 10 + (source[pos] - '0');
            pos++;
        }
        courant = Token{TOK_CONST, "", val, ligne};
        return;
    }

    // identifiants et mot clés
    if (std::isalpha((unsigned char)c) || c == '_') {
        std::string id;
        while (pos < source.size() && (std::isalnum((unsigned char)source[pos]) || source[pos] == '_')) {
            id += source[pos];
            pos++;
        }

        if (id == "if") { courant = Token{TOK_IF, "", 0, ligne}; return; }
        if (id == "else") { courant = Token{TOK_ELSE, "", 0, ligne}; return; }
        if (id == "for") { courant = Token{TOK_FOR, "", 0, ligne}; return; }
        if (id == "while") { courant = Token{TOK_WHILE, "", 0, ligne}; return; }
        if (id == "do") { courant = Token{TOK_DO, "", 0, ligne}; return; }
        if (id == "int") { courant = Token{TOK_INT, "", 0, ligne}; return; }
        if (id == "void") { courant = Token{TOK_VOID, "", 0, ligne}; return; }
        if (id == "continue") { courant = Token{TOK_CONTINUE, "", 0, ligne}; return; }
        if (id == "break") { courant = Token{TOK_BREAK, "", 0, ligne}; return; }
        if (id == "return") { courant = Token{TOK_RETURN, "", 0, ligne}; return; }
        if (id == "debug") { courant = Token{TOK_DEBUG, "", 0, ligne}; return ; }

        courant = Token{TOK_IDENT, id, 0, ligne};
        return;
    }

    throw std::runtime_error("Caractere inattendu '" + std::string(1, c) + "' a la ligne " + std::to_string(ligne));
}

bool Lexer::check(TokenType type) {
    if (courant.type == type) {
        next();
        return true;
    }
    return false;
}

void Lexer::accept(TokenType type) {
    if (!check(type)) {
        throw std::runtime_error("Token inattendu a la ligne " + std::to_string(ligne));
    }
}

std::string tokenToString(const Token& t) {
    switch (t.type) {
        case TOK_EOS: return "EOS";
        case TOK_CONST: return "CONST(" + std::to_string(t.valeur) + ")";
        case TOK_IDENT: return "IDENT(" + t.ident + ")";

        case TOK_IF: return "IF";
        case TOK_ELSE: return "ELSE";
        case TOK_FOR: return "FOR";
        case TOK_WHILE: return "WHILE";
        case TOK_DO: return "DO";
        case TOK_INT: return "INT";
        case TOK_VOID: return "VOID";
        case TOK_CONTINUE: return "CONTINUE";
        case TOK_BREAK: return "BREAK";
        case TOK_RETURN: return "RETURN";

        case TOK_PLUS: return "PLUS";
        case TOK_MINUS: return "MINUS";
        case TOK_STAR: return "STAR";
        case TOK_PERCENT: return "PERCENT";
        case TOK_SLASH: return "SLASH";

        case TOK_ASSIGN: return "ASSIGN";
        case TOK_LOWER: return "LOWER";
        case TOK_GREATER: return "GREATER";
        case TOK_LOWEREQ: return "LOWEREQ";
        case TOK_GREATEREQ: return "GREATEREQ";
        case TOK_NOTEQ: return "NOTEQ";
        case TOK_EQ: return "EQ";

        case TOK_AND: return "AND";
        case TOK_OR: return "OR";
        case TOK_NOT: return "NOT";

        case TOK_LEFTPAREN: return "LPAREN";
        case TOK_RIGHTPAREN: return "RPAREN";
        case TOK_LBRACKET: return "LBRACKET";
        case TOK_RBRACKET: return "RBRACKET";
        case TOK_LBRACE: return "LBRACE";
        case TOK_RBRACE: return "RBRACE";
        case TOK_COMMA: return "COMMA";
        case TOK_SEMICOLON: return "SEMICOLON";
        case TOK_DEBUG: return "DEBUG";

        default: return "UNKNOWN";
    }
}