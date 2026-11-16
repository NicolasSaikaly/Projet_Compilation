#include "syntax.hpp"
#include <stdexcept>


struct Operator {
    TokenType token;
    int priorite;
    int associativite;
    NodeType node;
};

Operator OP[] = {
    {TOK_STAR,    7, 1, ND_MUL},
    {TOK_SLASH,   7, 1, ND_DIV},
    {TOK_PERCENT, 7, 1, ND_MOD},

    {TOK_PLUS,    6, 1, ND_ADD},
    {TOK_MINUS,   6, 1, ND_SUB},

    {TOK_ASSIGN, 1, 0, ND_ASSIGN},

    {TOK_EQ,     4, 1, ND_EQ}
};

const int nbop = sizeof(OP) / sizeof(OP[0]);

Node A()
{
    // A → const
    if (check(TOK_CONST)) {
        int valeur = tokenCourant.valeur;
        next();
        return node_v(ND_CONST, valeur);
    }

    // A → ident
    if (check(TOK_IDENT)) {
        std::string nom = tokenCourant.ident;
        next();

        return node_i(ND_IDENT, nom);
    }

    // A → '(' E ')'
    if (check(TOK_LEFTPAREN)) {
        next();

        Node e = E();

        accept(TOK_RIGHTPAREN);
        return e;
    }

    throw std::runtime_error(
        "Expression invalide ligne " +
        std::to_string(tokenCourant.ligne)
    );
}

Node P()
{
    // -P
    if (check(TOK_MINUS)) {
        next();
        Node p = P();
        return node_1(ND_NEG, p);
    }

    // !P
    if (check(TOK_NOT)) {
        next();
        Node p = P();
        return node_1(ND_NOT, p);
    }

    // Sinon → A
    return A();
}

Node EE(int pmin)
{
    Node a1 = P();

    while (true) {
        Operator* op = nullptr;

        // Chercher si le token courant est un opérateur
        for (int i = 0; i < nbop; i++) {
            if (OP[i].token == tokenCourant.type) {
                op = &OP[i];
                break;
            }
        }

        // Pas d'opérateur ou priorité trop faible
        if (op == nullptr || op->priorite < pmin) {
            break;
        }

        next();

        Node a2 = EE(op->priorite + op->associativite);

        a1 = node_2(op->node, a1, a2);
    }

    return a1;
}

Node E()
{
    return EE(0);
}

Node I()
{
    // I → debug E ;
    if (check(TOK_DEBUG)) {
        next();

        Node e = E();
        accept(TOK_SEMICOLON);

        return node_1(ND_DEBUG, e);
    }

    // I → { I* }
    if (check(TOK_LBRACE)) {
        next();

        Node bloc = node(ND_BLOCK);

        while (!check(TOK_RBRACE)) {
            ajouter_enfant(bloc, I());
        }

        accept(TOK_RBRACE);
        return bloc;
    }

    // I → int ident ;
    if (check(TOK_INT)) {
        next();

        if (!check(TOK_IDENT)) {
            throw std::runtime_error("Identifiant attendu après int");
        }

        std::string nom = tokenCourant.ident;
        next();

        accept(TOK_SEMICOLON);

        return node_i(ND_DECL, nom);
    }

        // I → if '(' E ')' I (else I)?
    if (check(TOK_IF)) {
        accept(TOK_IF);
        accept(TOK_LEFTPAREN);

        Node condition = E();
        accept(TOK_RIGHTPAREN);

        Node brancheVraie = I();
        Node conditionnelle = node_2(ND_COND, condition, brancheVraie);

        if (check(TOK_ELSE)) {
            accept(TOK_ELSE);
            ajouter_enfant(conditionnelle, I());
        }

        return conditionnelle;
    }

    // I → E ;
    Node e = E();
    accept(TOK_SEMICOLON);

    return node_1(ND_DROP, e);
}

Node F()
{
    return I();
}

Node anasynt()
{
    return F();
}
