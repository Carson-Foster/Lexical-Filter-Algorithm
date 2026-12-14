#include <stdio.h>
#include "Function.h"

// Expression evaluation flow:
// 1. Tokenize the expression into fcn; this also counts the operator nodes.
// 2. Allocate node_ary using the node count produced by tokenization.
// 3. Parse the tokens into connected nodes. Each non-root node's result_adr
//    points to the operand that should receive its result; the root is returned.
// 4. Assign node layers so dependent operations can be evaluated in order.
// 5. Evaluate the expression for the requested x value.
// 6. Release the token and node buffers allocated by this driver.

// Example expression evaluated by this small driver program.
// char fcn_expr[] = "((-x+2.7)^(sin(pi*x)/4.51))/(-tan((x-2)/(x+7.001))+4)";
char fcn_expr[] = "e^(-0.5*x)*sin(x + pi/2)";
// char fcn_expr[] = "(e)";
unsigned char expr_len = strlen(fcn_expr);

int main()
{
    Function function;

    // Allocate the token buffer before tokenization.
    function.fcn = new token_struct[expr_len + 1];

    // Tokenize the expression and check expression validity:
    if (!function.tokenize_expr(fcn_expr, expr_len))
    {
        printf("\nExitting Program...");
        delete[] function.fcn;
        return -1;
    }

    // Allocate one node for each operator counted during tokenization.
    function.node_ary = new Node[function.node_cnt];

    // Build the node tree, then assign layers for dependency-ordered evaluation.
    function.root_node_k = function.recursive_token_parser(0, function.node_cnt, 0, function.tkn_cnt, nullptr, 0);

    function.assign_node_lyrs(function.root_node_k, 0);

    // Evaluate the expression at the sample x value.
    printf("\nf(2.5) = %f", function.eval_fcn(2.5));

    // Release the buffers allocated by this driver.
    delete[] function.node_ary;
    delete[] function.fcn;

    return 0;
}
