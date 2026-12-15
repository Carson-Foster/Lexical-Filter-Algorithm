#pragma once

#include <SDL3/SDL.h>
#include "./Node.h"

// Holds the token and operator-node representations of an expression in x,
// along with graphing and domain/range data used by the surrounding program.
// The pointer members refer to caller-managed storage; this struct does not
// allocate or release those buffers.
struct Function
{

    // Token buffer populated by tokenize_expr and its current token count.
    token_struct *fcn;
    unsigned char tkn_cnt = 0;

    // Operator nodes built by recursive_token_parser and their count.
    Node *node_ary;
    unsigned char node_cnt = 0;

    // Root node index and deepest node layer assigned by assign_node_lyrs.
    unsigned char root_node_k = 0;
    unsigned char lwst_lyr = 0;

    // Graph sample buffers and metadata managed by surrounding application code.
    float *x_vals;
    float *y_vals;
    SDL_FPoint *grph_pts;

    float grph_x_orign;
    float grph_y_orign;

    float fcn_area;

    float dom_min = -1.5;
    float dom_max = 4;
    float h = 0.05;
    unsigned int val_cnt = (dom_max - dom_min) / h;

    float range_min;
    float range_max;

    // Tokenizes the expression characters into fcn; returns false for
    // unsupported characters or unmatched opening brackets.
    bool tokenize_expr(char *fcn_expr, unsigned char expr_len);

    // Builds operator nodes for the token range, recursively parsing
    // parenthesized subexpressions, and returns the parsed root node index.
    unsigned char recursive_token_parser(unsigned char k_init, unsigned char k_end, unsigned char j_init, unsigned char j_end, oper_t *init_result_adr, unsigned char this_brckt_lvl);

    // Assigns the root and its dependent operator nodes to successive layers.
    void assign_node_lyrs(unsigned char root_k, unsigned char root_lvl);

    // Evaluates the configured expression at x_val.
    float eval_fcn(float x_val);

    // Evaluates one operator node using its stored operands and x_val.
    float node_calc(float x_val, unsigned char node_k);

    void gen_graph_pts(float width, float height);

    ~Function();
};
