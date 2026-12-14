#include "Lexer.h"
#include <cstring>
#include <stdio.h>
#include <math.h>
#include "Function.h"

// Test this later:
char fcn_expr[] = "((-x+2.7)^(sin(pi*x)/4.51))/(-tan((x-2)/(x+7.001))+4)";
// char fcn_expr[] = "e^(-0.5*x)*sin(x + pi/2)";
// char fcn_expr[] = "(e)";
unsigned char expr_len = strlen(fcn_expr);

int main()
{
    Function function;

    function.fcn = new token_struct[expr_len + 1];

    if (!function.tokenize_expr(fcn_expr, expr_len))
    {
        printf("\nExitting Program...");
        return -1;
    }

    function.node_ary = new Node[function.node_cnt];
    function.recursive_token_parser(0, function.node_cnt, 0, function.tkn_cnt, nullptr, 0);

    printf("\nToken count = %d", function.tkn_cnt);
    for (unsigned char k = 0; k < function.node_cnt; k++)
    {
        printf("\nAddress of node %d operand 0 = %p", k, &(function.node_ary[k].operands[0]));
        printf("\nAddress of node %d operand 1 = %p", k, &(function.node_ary[k].operands[1]));
    }

    delete[] function.node_ary;
    delete[] function.fcn;

    return 0;
}
