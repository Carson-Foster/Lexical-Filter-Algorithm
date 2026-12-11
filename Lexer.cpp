#include "Lexer.h"
#include <cstring>
#include <stdio.h>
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

    for (int i = 0; i < num_len; i++)
    {

        if (num[i] == '.')
        {

            // Once the decimal has been found, perform the
            // corrections and break out of the loop:

            decimal_index = i;

            highest_order_exponent = decimal_index - 1;
            // lowest_order_exponent =  -(num_len - 1) + decimal_index;

            break;
        }
    }
    // This is the float we will return:
    float return_flt = 0.0;

    // At this point we need to iterate through the fcn_expr again:

    float ctr = 0;
    float interim_flt = 0.0;

    for (int i = 0; i < num_len; i++)
    {

        if (i != decimal_index)
        {

            interim_flt = (float)(num[i] - '0');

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
    // unsigned char brckt_i_ary[256] = {0};

    bool unary_brckt_flag = false; // Ensures any unary (excluding unary negative)
                                   // operator is followed by an opening bracket.

    bool close_brckt_flag = false; // Ensures closing brackets do not come before
                                   // opening brackets.

    bool illegal_token_flag = false; // Ensures illegal combinations of operators/operands
                                     // do not occur.

    bool illegal_char_flag = false; // If a character/string of characters is encountered,
                                    // which do not evaluate to any of the token types,
                                    // this flag is raised.

    signed char brckt_cnt = 0; // Ensures there are an equal number of
                               // opening and closing brackets.
    unsigned char j = 0;
    char prev_oprtr_j = -1;

    unsigned char oprtr_cnt = 0;

    for (int i = 0; i < expr_len; i++)
    {

        if (is_letter(fcn_expr[i]) && fcn_expr[i] != 'x')
        {
            token_ary[prev_oprtr_j].next_oprtr_i = j;
            prev_oprtr_j = j;

            if (strncmp(&fcn_expr[i], "sin", 3) == 0)
            {

                token_ary[j].token_type = SIN;
                token_ary[j].UNARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;
                printf("\ntoken_ary[%d] = SIN", j);

                j++;
                i += 2;
            }
            else if (strncmp(&fcn_expr[i], "cos", 3) == 0)
            {
                token_ary[j].token_type = COS;
                token_ary[j].UNARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;
                printf("\ntoken_ary[%d] = COS", j);
                j++;
                i += 2;
            }
            else if (strncmp(&fcn_expr[i], "tan", 3) == 0)
            {
                token_ary[j].token_type = TAN;
                token_ary[j].UNARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = TAN", j);

                j++;
                i += 2;
            }
            else if (strncmp(&fcn_expr[i], "log", 3) == 0)
            {
                token_ary[j].token_type = LOG;
                token_ary[j].UNARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = LOG", j);

                j++;
                i += 2;
            }
            else if (strncmp(&fcn_expr[i], "ln", 2) == 0)
            {
                token_ary[j].token_type = LN;
                token_ary[j].UNARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = LN", j);

                j++;
                i += 1;
            }
            else
            {
                illegal_char_flag = true;
            }
            oprtr_cnt++;
        }

        else if (fcn_expr[i] == '-' && (j == 0 || token_ary[j - 1].BINARY == true || token_ary[j - 1].token_type == OPEN_BRACKET))
        {
            token_ary[prev_oprtr_j].next_oprtr_i = j;
            prev_oprtr_j = j;

            token_ary[j].token_type = NEG;
            token_ary[j].UNARY = true;
            token_ary[j].bracket_lvl = brckt_cnt;

            printf("\ntoken_ary[%d] = UNARY NEG", j);
            j++;

            oprtr_cnt++;
        }

        else if (fcn_expr[i] == '+' && (j == 0 || token_ary[j - 1].BINARY == true || token_ary[j - 1].token_type == OPEN_BRACKET))
        {
            token_ary[prev_oprtr_j].next_oprtr_i = j;
            prev_oprtr_j = j;

            token_ary[j].token_type = POS;
            token_ary[j].UNARY = true;
            token_ary[j].bracket_lvl = brckt_cnt;

            printf("\ntoken_ary[%d] = UNARY POS", j);

            j++;

            oprtr_cnt++;
        }

        else if (is_binary_operator(fcn_expr[i]))
        {
            token_ary[prev_oprtr_j].next_oprtr_i = j;
            prev_oprtr_j = j;

            if (fcn_expr[i] == '^')
            {
                token_ary[j].token_type = EXP;
                token_ary[j].BINARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = EXP", j);

                j++;
            }
            else if (fcn_expr[i] == '*')
            {
                token_ary[j].token_type = MULT;
                token_ary[j].BINARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = MULT", j);

                j++;
            }
            else if (fcn_expr[i] == '/')
            {
                token_ary[j].token_type = DIVIDE;
                token_ary[j].BINARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = DIVIDE", j);

                j++;
            }
            else if (fcn_expr[i] == '+')
            {
                token_ary[j].token_type = ADD;
                token_ary[j].BINARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = ADD", j);

                j++;
            }
            else if (fcn_expr[i] == '-')
            {
                token_ary[j].token_type = SUBTRACT;
                token_ary[j].BINARY = true;
                token_ary[j].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = SUBTRACT", j);

                j++;
            }

            oprtr_cnt++;
        }

        else if (fcn_expr[i] == '(')
        {
            token_ary[j].token_type = OPEN_BRACKET;
            // brckt_i_ary[brckt_cnt] = j;
            brckt_cnt++;
            printf("\ntoken_ary[%d] = OPEN_BRACKET", j);

            j++;
        }

        else if (fcn_expr[i] == ')')
        {
            token_ary[j].token_type = CLOSED_BRACKET;
            brckt_cnt--;

            // token_ary[j].last_oprtr_j = oprtr_cnt;
            // token_ary[brckt_i_ary[brckt_cnt]].matching_bracket_i = j;
            printf("\ntoken_ary[%d] = CLOSED_BRACKET", j);

            j++;
        }

        else if (is_num(fcn_expr[i]))
        {

            unsigned char k = i;
            while (is_num(fcn_expr[k]))
            {
                k++;
            }

            token_ary[j].token_type = CONSTANT;
            token_ary[j].constant = cstr_to_flt(&fcn_expr[i], k - i);
            token_ary[j].bracket_lvl = brckt_cnt;

            printf("\ntoken_ary[%d] = CONSTANT : %f", j, token_ary[j].constant);

            j++;
            i = k - 1;
        }

        else if (fcn_expr[i] == 'x')
        {

            token_ary[j].token_type = VARIABLE;
            token_ary[j].bracket_lvl = brckt_cnt;
            printf("\ntoken_ary[%d] = VARIABLE", j);
            j++;
        }
    }

    if (illegal_char_flag == true || brckt_cnt != 0)
    {

        printf("\nInvalid function expression. Please re-enter a valid expression.");
        return false;
    }

    *token_cnt = j;
    *node_cnt = oprtr_cnt;

    return true;
}
