#include <string>

struct Token {
    int type;
    std::string ident;
    int valeur;
    int ligne;
};