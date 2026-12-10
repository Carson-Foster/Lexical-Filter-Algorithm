#ifndef LEXER_H
#define LEXER_H
#include "SDL3/SDL.h"

enum token
{
    COS = 75,
    SIN = 70,
    LN = 65,
    LOG = 60,
    TAN = 55,
    ARCCOS = 50,
    ARCSIN = 45,
    ARCTAN = 40,
    EXP = 35,

    // Despite being unary operators, unary neg/pos are essentially just multiplying the operand
    // by negative/positive unity. Thus we rank its precedence lower than exponentiation. All
    // other unary operators, since they are not short hand of binary operators, are ranked
    // higher than exponentiation.
    NEG = 30,
    POS = 25,

    MULT = 20,
    DIVIDE = 15,
    ADD = 10,
    SUBTRACT = 5,

    CLOSED_BRACKET = 3,
    OPEN_BRACKET = 2,

    VARIABLE = 1,
    CONSTANT = 0
};

struct token_struct
{
    token token_type;

    bool BINARY = false;
    bool UNARY = false;

    char bracket_lvl = 0;

    float constant;

    unsigned char next_oprtr_i = NULL;

    unsigned char matching_bracket_i = NULL;
};

bool tokenize_expr(token_struct *token_ary, char *fcn_expr, unsigned char expr_len, unsigned char *token_cnt, unsigned char *node_cnt);

#endif
