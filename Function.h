#pragma once

#include "./Node.h"
#include "SDL3/SDL.h"

struct Function
{

    // Attributes:

    token_struct fcn[256];

    unsigned char fcn_len = 0;

    Node *node_ary;

    unsigned char node_cnt = 0;

    unsigned char root_node_i = 0;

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

    void init_fcn(float dmin, float dmax, float stp_sz);

    // unsigned char config_node_ary(int node_cnt, int j_init, token_struct* fcn_expr, unsigned char fcn_cnt, oper_t *root_addr, unsigned char bracket_dpth);

    unsigned char recursive_token_parser(unsigned char j_init, unsigned char j_end, unsigned char i_init, unsigned char i_end, unsigned char fcn_cnt, oper_t *target_result_adr);
};