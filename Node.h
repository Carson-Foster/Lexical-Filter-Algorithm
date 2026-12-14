#pragma once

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
    LITERAL = 0
};

struct token_struct
{
    token token_type;

    bool BINARY = false;
    bool UNARY = false;

    char bracket_lvl = 0;

    float literal;

    char nxt_oprtr_j = 0;

    char r_brckt_j = 0;

    char rcrsive_k_init = 0;
    char rcrsive_k_end = 0;
};

struct oper_t
{

    char variable = 0;

    float literal = 0.0;
};

struct Node
{

    token op_token;

    oper_t *result_adr;

    oper_t operands[2];

    signed char lyr = 0;
};