#include "Lexer.h"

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