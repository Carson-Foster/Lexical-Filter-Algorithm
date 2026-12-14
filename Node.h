#pragma once

// Token types for expression literals, variables, operators, and parentheses.
// Operator values also encode precedence: larger values represent higher
// precedence in the parser.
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

    // Unary signs have lower precedence than exponentiation. The remaining
    // operator values order the operations used when constructing the node tree.
    NEG = 30,
    POS = 25,

    DIVIDE = 20,
    MULTIPLY = 15,
    SUBTRACT = 10,
    ADD = 5,

    CLOSED_BRACKET = 3,
    OPEN_BRACKET = 2,

    VARIABLE = 1,
    LITERAL = 0
};

// Metadata for one token in the expression. Operator tokens carry flags and
// links used by the parser; opening brackets carry indices for their matching
// closing bracket and the enclosed node range.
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

// One operand value: either a literal or the variable x.
struct oper_t
{

    char variable = 0;

    float literal = 0.0;
};

// One operation in the expression tree. result_adr identifies the operand
// location where this node's evaluated value is stored; lyr records its depth
// from the root.
struct Node
{

    token op_token;

    oper_t *result_adr;

    oper_t operands[2];

    signed char lyr = 0;
};