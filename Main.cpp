#include <stdio.h>
#include "Screen.h"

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
// char fcn_expr[] = "e^(-0.5*x)*sin(x + pi/2)";
char fcn_expr[] = "(x)";
unsigned char expr_len = strlen(fcn_expr);

int main()
{
    Screen screen("Ordinate - v0.2", 1080, 540, 1);

    // Allocate the token buffer before tokenization.
    screen.fcn_obj.fcn = new token_struct[expr_len + 1];

    // Tokenize the expression and check expression validity:
    if (!screen.fcn_obj.tokenize_expr(fcn_expr, expr_len))
    {
        printf("\nExitting Program...");
        delete[] screen.fcn_obj.fcn;
        return -1;
    }

    // Allocate one node for each operator counted during tokenization.
    screen.fcn_obj.node_ary = new Node[screen.fcn_obj.node_cnt];

    // Build the node tree, then assign layers for dependency-ordered evaluation.
    screen.fcn_obj.root_node_k = screen.fcn_obj.recursive_token_parser(0, screen.fcn_obj.node_cnt, 0, screen.fcn_obj.tkn_cnt, nullptr, 0);

    screen.fcn_obj.assign_node_lyrs(screen.fcn_obj.root_node_k, 0);

    // Evaluate the expression at the sample x value.
    printf("\nf(2.5) = %f", screen.fcn_obj.eval_fcn(2.5));

    screen.main_loop();
    // Release the buffers allocated by this driver.
    delete[] screen.fcn_obj.node_ary;
    delete[] screen.fcn_obj.fcn;

    return 0;
}
