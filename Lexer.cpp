#include "Lexer.h"
#include <cstring>
#include <stdio.h>

#define _USE_MATH_DEFINES
#include <math.h>

float cstr_to_flt(char *num, unsigned char num_len)
{

    // First we need to find where the decimal (if there is one) is in the array.
    // The default is that we assume the decimal is to the right of the last
    // number:

    unsigned char decimal_index = num_len;

    // We also need to know the highest order (10^3, 10^6, 10^1 etc.) and
    // the lowest order (10^0, 10^-4, etc.). This can be found by knowing
    // where the decimal is located in the array. With the default case
    // of decimal_index = num_len:

    float highest_order_exponent = num_len - 1;

    // For example if we had '7000', num_len = 4  which gives
    // highest_order_exponent = 4 - 1 = 3, which is correct.

    // We then need to iterate through the array to find if there
    // is a decimal present, and if there is, modify the 3 char
    // variables introduced above to the proper values:

    for (int char_i = 0; char_i < num_len; char_i++)
    {

        if (num[char_i] == '.')
        {

            // Once the decimal has been found, perform the
            // corrections and break out of the loop:

            decimal_index = char_i;

            highest_order_exponent = decimal_index - 1;

            break;
        }
    }
    // This is the float we will return:
    float return_flt = 0.0;

    // At this point we need to iterate through the fcn_expr again:

    float ctr = 0;
    float interim_flt = 0.0;

    for (int char_i = 0; char_i < num_len; char_i++)
    {

        if (char_i != decimal_index)
        {

            interim_flt = (float)(num[char_i] - '0');

            return_flt = return_flt + interim_flt * pow(10.0, highest_order_exponent - ctr);
            ctr += 1;
        }
    }

    return return_flt;
}

bool is_binary_operator(char character)
{
    if (character == '+' || character == '-' || character == '*' || character == '/' || character == '^')
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool is_letter(char character)
{
    if (character >= 96 && character <= 122)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool is_num(char character)
{

    if ((character >= '0' && character <= '9') || character == '.')
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool tokenize_expr(token_struct *token_ary, char *fcn_expr, unsigned char expr_len, unsigned char *token_cnt, unsigned char *node_cnt)
{
    char brckt_j_ary[128] = {0};

    // Ensures there are an equal number of brackets,
    // and also is used as the index in brckt_j_ary:
    char brckt_cnt = 0;

    bool unary_brckt_flag = false, close_brckt_flag = false, illegal_tkn_flag = false, illegal_char_flag = false;

    unsigned char tkn_j = 0;
    char prev_oprtr_j = 0;

    unsigned char oprtr_cnt = 0;

    for (int char_i = 0; char_i < expr_len; char_i++)
    {

        if (fcn_expr[char_i] == 'x')
        {

            token_ary[tkn_j].token_type = VARIABLE;
            token_ary[tkn_j].bracket_lvl = brckt_cnt;
            printf("\ntoken_ary[%d] = VARIABLE", tkn_j);
            tkn_j++;
        }
        else if (strncmp(&fcn_expr[char_i], "pi", 2) == 0)
        {

            token_ary[tkn_j].token_type = LITERAL;
            token_ary[tkn_j].literal = M_PI;
            token_ary[tkn_j].bracket_lvl = brckt_cnt;
            printf("\ntoken_ary[%d] = PI : %f", tkn_j, token_ary[tkn_j].literal);

            char_i += 1;
            tkn_j++;
        }
        else if (fcn_expr[char_i] == 'e')
        {

            token_ary[tkn_j].token_type = LITERAL;
            token_ary[tkn_j].literal = M_E;
            token_ary[tkn_j].bracket_lvl = brckt_cnt;
            printf("\ntoken_ary[%d] = NATURAL NUM: %f", tkn_j, token_ary[tkn_j].literal);
            tkn_j++;
        }

        else if (is_letter(fcn_expr[char_i]))
        {
            token_ary[prev_oprtr_j].nxt_oprtr_j = tkn_j;
            prev_oprtr_j = tkn_j;

            if (strncmp(&fcn_expr[char_i], "sin", 3) == 0)
            {

                token_ary[tkn_j].token_type = SIN;
                printf("\ntoken_ary[%d] = SIN", tkn_j);
                char_i += 2;
            }
            else if (strncmp(&fcn_expr[char_i], "cos", 3) == 0)
            {
                token_ary[tkn_j].token_type = COS;
                printf("\ntoken_ary[%d] = COS", tkn_j);
                char_i += 2;
            }
            else if (strncmp(&fcn_expr[char_i], "tan", 3) == 0)
            {
                token_ary[tkn_j].token_type = TAN;
                printf("\ntoken_ary[%d] = TAN", tkn_j);
                char_i += 2;
            }
            else if (strncmp(&fcn_expr[char_i], "asin", 4) == 0)
            {
                token_ary[tkn_j].token_type = ARCSIN;
                printf("\ntoken_ary[%d] = ARCSIN", tkn_j);
                char_i += 3;
            }
            else if (strncmp(&fcn_expr[char_i], "acos", 4) == 0)
            {
                token_ary[tkn_j].token_type = ARCCOS;
                printf("\ntoken_ary[%d] = ARCCOS", tkn_j);
                char_i += 3;
            }
            else if (strncmp(&fcn_expr[char_i], "atan", 4) == 0)
            {
                token_ary[tkn_j].token_type = ARCTAN;
                printf("\ntoken_ary[%d] = ARCTAN", tkn_j);
                char_i += 3;
            }
            else if (strncmp(&fcn_expr[char_i], "log", 3) == 0)
            {
                token_ary[tkn_j].token_type = LOG;
                printf("\ntoken_ary[%d] = LOG", tkn_j);
                char_i += 2;
            }
            else if (strncmp(&fcn_expr[char_i], "ln", 2) == 0)
            {
                token_ary[tkn_j].token_type = LN;
                printf("\ntoken_ary[%d] = LN", tkn_j);
                char_i += 1;
            }
            else
            {
                illegal_char_flag = true;
                printf("\n Illegal character combination detected @ string index %d.\n", char_i);
                return false;
            }

            token_ary[tkn_j].UNARY = true;
            token_ary[tkn_j].bracket_lvl = brckt_cnt;
            tkn_j++;
            oprtr_cnt++;
        }

        else if (fcn_expr[char_i] == '-' && (tkn_j == 0 || token_ary[tkn_j - 1].BINARY == true || token_ary[tkn_j - 1].token_type == OPEN_BRACKET))
        {
            token_ary[prev_oprtr_j].nxt_oprtr_j = tkn_j;
            prev_oprtr_j = tkn_j;

            token_ary[tkn_j].token_type = NEG;
            token_ary[tkn_j].UNARY = true;
            token_ary[tkn_j].bracket_lvl = brckt_cnt;

            printf("\ntoken_ary[%d] = UNARY NEG", tkn_j);
            tkn_j++;

            oprtr_cnt++;
        }

        else if (fcn_expr[char_i] == '+' && (tkn_j == 0 || token_ary[tkn_j - 1].BINARY == true || token_ary[tkn_j - 1].token_type == OPEN_BRACKET))
        {
            token_ary[prev_oprtr_j].nxt_oprtr_j = tkn_j;
            prev_oprtr_j = tkn_j;

            token_ary[tkn_j].token_type = POS;
            token_ary[tkn_j].UNARY = true;
            token_ary[tkn_j].bracket_lvl = brckt_cnt;

            printf("\ntoken_ary[%d] = UNARY POS", tkn_j);

            tkn_j++;

            oprtr_cnt++;
        }

        else if (is_binary_operator(fcn_expr[char_i]))
        {
            token_ary[prev_oprtr_j].nxt_oprtr_j = tkn_j;
            prev_oprtr_j = tkn_j;

            if (fcn_expr[char_i] == '^')
            {
                token_ary[tkn_j].token_type = EXP;
                token_ary[tkn_j].BINARY = true;
                token_ary[tkn_j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = EXP", tkn_j);

                tkn_j++;
            }
            else if (fcn_expr[char_i] == '*')
            {
                token_ary[tkn_j].token_type = MULT;
                token_ary[tkn_j].BINARY = true;
                token_ary[tkn_j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = MULT", tkn_j);

                tkn_j++;
            }
            else if (fcn_expr[char_i] == '/')
            {
                token_ary[tkn_j].token_type = DIVIDE;
                token_ary[tkn_j].BINARY = true;
                token_ary[tkn_j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = DIVIDE", tkn_j);

                tkn_j++;
            }
            else if (fcn_expr[char_i] == '+')
            {
                token_ary[tkn_j].token_type = ADD;
                token_ary[tkn_j].BINARY = true;
                token_ary[tkn_j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = ADD", tkn_j);

                tkn_j++;
            }
            else if (fcn_expr[char_i] == '-')
            {
                token_ary[tkn_j].token_type = SUBTRACT;
                token_ary[tkn_j].BINARY = true;
                token_ary[tkn_j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = SUBTRACT", tkn_j);

                tkn_j++;
            }

            oprtr_cnt++;
        }

        else if (fcn_expr[char_i] == '(')
        {
            token_ary[tkn_j].token_type = OPEN_BRACKET;
            token_ary[tkn_j].rcrsive_k_init = oprtr_cnt;
            brckt_j_ary[brckt_cnt] = tkn_j;
            brckt_cnt++;
            printf("\ntoken_ary[%d] = OPEN_BRACKET", tkn_j);

            tkn_j++;
        }

        else if (fcn_expr[char_i] == ')')
        {
            token_ary[tkn_j].token_type = CLOSED_BRACKET;
            brckt_cnt--;

            token_ary[tkn_j].rcrsive_k_end = oprtr_cnt - 1;
            token_ary[brckt_j_ary[brckt_cnt]].r_brckt_j = tkn_j;
            printf("\ntoken_ary[%d] = CLOSED_BRACKET", tkn_j);

            tkn_j++;
        }

        else if (is_num(fcn_expr[char_i]))
        {

            unsigned char k = char_i;
            while (is_num(fcn_expr[k]))
            {
                k++;
            }

            token_ary[tkn_j].token_type = LITERAL;
            token_ary[tkn_j].literal = cstr_to_flt(&fcn_expr[char_i], k - char_i);
            token_ary[tkn_j].bracket_lvl = brckt_cnt;

            printf("\ntoken_ary[%d] = LITERAL : %f", tkn_j, token_ary[tkn_j].literal);

            tkn_j++;
            char_i = k - 1;
        }

        else if (fcn_expr[char_i] != ' ')
        {
            illegal_tkn_flag == true;
            printf("\n Illegal character detected @ string index %d.\n", char_i);
            return false;
        }
    }

    if (brckt_cnt != 0)
    {
        printf("\nInvalid function expression.");
        return false;
    }
    if (oprtr_cnt == 0)
    {
        token_ary[tkn_j].token_type = POS;
        token_ary[tkn_j].UNARY = true;
        token_ary[tkn_j].bracket_lvl = 0;
        oprtr_cnt += 1;
        tkn_j += 1;
    }

    *token_cnt = tkn_j;
    *node_cnt = oprtr_cnt;

    return true;
}
