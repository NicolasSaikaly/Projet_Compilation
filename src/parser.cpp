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

        if (lex.check(TOK_LEFTPAREN)) {
            Node appel = node_i(ND_CALL, nom);
            if (lex.courant.type != TOK_RIGHTPAREN) {
                do {
                    ajouter_enfant(appel, E(lex));
                } while (lex.check(TOK_COMMA));
            }
            lex.accept(TOK_RIGHTPAREN);
            return appel;
        }

        return node_i(ND_IDENT, nom);
    }
    if (lex.check(TOK_LEFTPAREN)) {
        Node e = E(lex);
        lex.accept(TOK_RIGHTPAREN);
        return e;
    }
    throw std::runtime_error("Expression invalide ligne " + std::to_string(lex.courant.ligne));
}

static Node S(Lexer& lex) {
    Node cible = A(lex);

    if (!lex.check(TOK_LEFTPAREN)) {
        return cible;
    }

    Node appel = node_1(ND_CALL, cible);

    if (!lex.check(TOK_RIGHTPAREN)) {
        do {
            ajouter_enfant(appel, E(lex));
        } while (lex.check(TOK_COMMA));

        lex.accept(TOK_RIGHTPAREN);
    }

    return appel;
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
    return S(lex);
}

struct Operator {
    TokenType token;
    int priorite;
    int associativite;
    NodeType node;
};

static const Operator OP[] = {
    {TOK_STAR,      7, 1, ND_MUL},
    {TOK_SLASH,     7, 1, ND_DIV},
    {TOK_PERCENT,   7, 1, ND_MOD},

    {TOK_PLUS,      6, 1, ND_ADD},
    {TOK_MINUS,     6, 1, ND_SUB},

    {TOK_LOWER,     5, 1, ND_LOWER},
    {TOK_LOWEREQ,   5, 1, ND_LOWEREQ},
    {TOK_GREATER,   5, 1, ND_GREATER},
    {TOK_GREATEREQ, 5, 1, ND_GREATEREQ},

    {TOK_EQ,        4, 1, ND_EQ},
    {TOK_NOTEQ,     4, 1, ND_NOTEQ},

    {TOK_AND,       3, 1, ND_AND},

    {TOK_OR,        2, 1, ND_OR},

    {TOK_ASSIGN,    1, 0, ND_ASSIGN}
};
static const int nbop = sizeof(OP) / sizeof(OP[0]);

// opérateurs ont une priorité >= pmin
static Node EE(Lexer& lex, int pmin) {
    Node a1 = P(lex);

    while (true) {
        const Operator* op = nullptr;
        for (int i = 0; i < nbop; i++) {
            if (OP[i].token == lex.courant.type) {
                op = &OP[i];
                break;
            }
        }
        if (op == nullptr || op->priorite < pmin) break;

        lex.next();
        Node a2 = EE(lex, op->priorite + op->associativite);
        a1 = node_2(op->node, a1, a2);
    }
    return a1;
}

// E → EE(0)
static Node E(Lexer& lex) {
    return EE(lex, 0);
}

static Node I(Lexer& lex) {

    if (lex.check(TOK_RETURN)) {
    Node e = E(lex);
    lex.accept(TOK_SEMICOLON);
    return node_1(ND_RET, e);
    }

    if (lex.check(TOK_DEBUG)) {
        Node e = E(lex);
        lex.accept(TOK_SEMICOLON);
        return node_1(ND_DEBUG, e);
    }
    if (lex.check(TOK_LBRACE)) {
        Node bloc = node(ND_BLOCK);
        while (lex.courant.type != TOK_RBRACE) {
            ajouter_enfant(bloc, I(lex));
        }
        lex.accept(TOK_RBRACE);
        return bloc;
    }
    if (lex.check(TOK_INT)) {
        // int a;  ou  int a, b, c;  : une declaration par variable
        Node seq = node(ND_SEQ);
        do {
            if (lex.courant.type != TOK_IDENT) {
                throw std::runtime_error("Identifiant attendu apres int, ligne " + std::to_string(lex.courant.ligne));
            }
            ajouter_enfant(seq, node_i(ND_DECL, lex.courant.ident));
            lex.next();
        } while (lex.check(TOK_COMMA));
        lex.accept(TOK_SEMICOLON);

        // une seule variable : pas besoin de seq, on renvoie la declaration
        if (seq.enfants.size() == 1)
            return seq.enfants[0];
        return seq;
    }
    if (lex.check(TOK_IF)) {
        // if ( E ) I [ else I ]
        lex.accept(TOK_LEFTPAREN);
        Node condition = E(lex);
        lex.accept(TOK_RIGHTPAREN);
        Node corps = I(lex);
        Node cond = node_2(ND_COND, condition, corps);

        if (lex.check(TOK_ELSE)) {
            ajouter_enfant(cond, I(lex));
        }
        return cond;
    }

    if (lex.check(TOK_WHILE)) {
        // while ( E ) I   se reecrit :   loop { if ( E ) I else break }
        lex.accept(TOK_LEFTPAREN);
        Node condition = E(lex);
        lex.accept(TOK_RIGHTPAREN);
        Node corps = I(lex);

        Node cond = node_2(ND_COND, condition, corps);
        ajouter_enfant(cond, node(ND_BREAK));
        return node_1(ND_LOOP, cond);
    }

    if (lex.check(TOK_DO)) {
        // do I while ( E ) ;   se reecrit :   loop { I ; if (!E) break ; }
        Node corps = I(lex);
        lex.accept(TOK_WHILE);
        lex.accept(TOK_LEFTPAREN);
        Node condition = E(lex);
        lex.accept(TOK_RIGHTPAREN);
        lex.accept(TOK_SEMICOLON);

        Node test = node_2(ND_COND, node_1(ND_NOT, condition), node(ND_BREAK));

        // le corps puis le test, l'un apres l'autre
        Node suite = node(ND_SEQ);
        ajouter_enfant(suite, corps);
        ajouter_enfant(suite, test);

        return node_1(ND_LOOP, suite);
    }

    if (lex.check(TOK_FOR)) {
        // for ( init ; cond ; incr ) I
        // se reecrit :  init ; loop { if (cond) { I ; incr } else break ; }
        lex.accept(TOK_LEFTPAREN);
        Node init = node_1(ND_DROP, E(lex));
        lex.accept(TOK_SEMICOLON);
        Node condition = E(lex);
        lex.accept(TOK_SEMICOLON);
        Node incr = node_1(ND_DROP, E(lex));
        lex.accept(TOK_RIGHTPAREN);
        Node corps = I(lex);

        Node suite = node(ND_SEQ);
        ajouter_enfant(suite, corps);
        ajouter_enfant(suite, incr);

        Node cond = node_2(ND_COND, condition, suite);
        ajouter_enfant(cond, node(ND_BREAK));

        Node tout = node(ND_SEQ);
        ajouter_enfant(tout, init);
        ajouter_enfant(tout, node_1(ND_LOOP, cond));
        return tout;
    }
    if (lex.check(TOK_BREAK)) {
        lex.accept(TOK_SEMICOLON);
        return node(ND_BREAK);
    }

    if (lex.check(TOK_RETURN)) {
        // return E
        Node e = E(lex);
        lex.accept(TOK_SEMICOLON);
        return node_1(ND_RETURN, e);
    }

    Node e = E(lex);
    lex.accept(TOK_SEMICOLON);
    return node_1(ND_DROP, e);
}

<<<<<<< HEAD
static Node F(Lexer& lex) {
    lex.accept(TOK_INT);
    lex.accept(TOK_IDENT);
    Node fonction = node_i(ND_FUNC, lex.last.ident);
    Node bloc = node(ND_BLOCK);

    lex.accept(TOK_LEFTPAREN);
    if (!lex.check(TOK_RIGHTPAREN)) {
        do {
            lex.accept(TOK_INT);
            lex.accept(TOK_IDENT);
            ajouter_enfant(bloc, node_i(ND_DECL, lex.last.ident));
        } while (lex.check(TOK_COMMA));
        lex.accept(TOK_RIGHTPAREN);
    }

    ajouter_enfant(bloc, I(lex));
    ajouter_enfant(fonction, bloc);
=======
static Node F(Lexer& lex)
{
    lex.accept(TOK_INT);
    if (lex.courant.type != TOK_IDENT) {
        throw std::runtime_error("Nom de fonction attendu, ligne " + std::to_string(lex.courant.ligne));
    }
    Node fonction = node_i(ND_FUNC, lex.courant.ident);
    lex.next();
    lex.accept(TOK_LEFTPAREN);
    if (lex.courant.type != TOK_RIGHTPAREN) {
        do {
            lex.accept(TOK_INT);
            if (lex.courant.type != TOK_IDENT) {
                throw std::runtime_error("Nom de parametre attendu, ligne " + std::to_string(lex.courant.ligne));
            }
            ajouter_enfant(fonction, node_i(ND_DECL, lex.courant.ident));
            lex.next();
        } while (lex.check(TOK_COMMA));
    }
    lex.accept(TOK_RIGHTPAREN);

    if (lex.courant.type != TOK_LBRACE) {
        throw std::runtime_error("{ attendu apres la fonction, ligne " + std::to_string(lex.courant.ligne));
    }
    ajouter_enfant(fonction, I(lex));
>>>>>>> 04d09b5633bfd2e21d4d0cda5987cc6c1f9f7f16
    return fonction;
}

Node anasynt(Lexer& lex) {
<<<<<<< HEAD
    Lexer apercu = lex;
    bool commenceParUneFonction =
        apercu.check(TOK_INT) &&
        apercu.check(TOK_IDENT) &&
        apercu.courant.type == TOK_LEFTPAREN;

    if (!commenceParUneFonction) {
        Node instruction = I(lex);
        lex.accept(TOK_EOS);
        return instruction;
    }

    Node programme = node(ND_PROGRAM);
    while (lex.courant.type != TOK_EOS) {
        ajouter_enfant(programme, F(lex));
    }
    return programme;
=======
    Node prog = node(ND_PROG);
    while (lex.courant.type != TOK_EOS) {
        ajouter_enfant(prog, F(lex));
    }
    return prog;
>>>>>>> 04d09b5633bfd2e21d4d0cda5987cc6c1f9f7f16
}