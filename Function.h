#pragma once

#include <SDL3/SDL.h>
#include "./Node.h"

struct Function
{

    // Attributes:

    token_struct *fcn;

    unsigned char tkn_cnt = 0;

    Node *node_ary;

    unsigned char node_cnt = 0;

    unsigned char root_node_k = 0;

    unsigned char lwst_lyr = 0;

    float *x_vals;
    float *y_vals;
    SDL_FPoint *grph_pts;
    unsigned char val_cnt;
    float grph_x_orign;
    float grph_y_orign;

    float fcn_area;

    float dom_min;
    float dom_max;
    float h;

    float range_min;
    float range_max;

    // Methods:

    bool tokenize_expr(char *fcn_expr, unsigned char expr_len);

    unsigned char recursive_token_parser(unsigned char j_init, unsigned char j_end, unsigned char i_init, unsigned char i_end, oper_t *target_result_adr, unsigned char this_brckt_lvl);
};
