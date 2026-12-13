#include "Lexer.h"
#include <cstring>
#include <stdio.h>
#include <math.h>
#include "Function.h"

// Test this later:
// char fcn_expr[] = "((-x+2.7)^(sin(pi*x)/4.51))/(-tan((x-2)/(x+7.001))+4)";
// char fcn_expr[] = "e^(-0.5*x)*sin(x + pi/2)";
char fcn_expr[] = "(e)";
unsigned char expr_len = strlen(fcn_expr);

int main()
{

    // max amount of tokens is expr_len; could do this then omit the unused ones
    // so we don't need to use vectors:
    token_struct *token_ary = new token_struct[expr_len + 1];

    unsigned char token_cnt = 0;
    unsigned char node_cnt = 0;

    if (!tokenize_expr(token_ary, fcn_expr, expr_len, &token_cnt, &node_cnt))
    {
        printf("\nExitting Program...");
        return -1;
    }

    Function function;

    function.init_fcn(token_cnt, node_cnt, token_ary);

    function.recursive_token_parser(0, function.node_cnt, 0, function.tkn_cnt, nullptr, 0);

    printf("\nToken count = %d", token_cnt);
    for (unsigned char k = 0; k < node_cnt; k++)
    {
        printf("\nAddress of node %d operand 0 = %p", k, &(function.node_ary[k].operands[0]));
        printf("\nAddress of node %d operand 1 = %p", k, &(function.node_ary[k].operands[1]));
    }

    delete[] token_ary;
    delete[] function.node_ary;
    delete[] function.fcn;

    return 0;
}
