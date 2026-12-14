#include "Function.h"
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

bool Function::tokenize_expr(char *fcn_expr, unsigned char expr_len)
{
    char brckt_j_ary[128] = {0};

    // Ensures there are an equal number of brackets,
    // and also is used as the index in brckt_j_ary:
    char brckt_cnt = 0;

    bool unary_brckt_flag = false, close_brckt_flag = false, illegal_tkn_flag = false, illegal_char_flag = false;

    char prev_oprtr_j = 0;

    for (int char_i = 0; char_i < expr_len; char_i++)
    {

        if (fcn_expr[char_i] == 'x')
        {

            fcn[tkn_cnt].token_type = VARIABLE;
            fcn[tkn_cnt].bracket_lvl = brckt_cnt;
            printf("\ntoken_ary[%d] = VARIABLE", tkn_cnt);
            tkn_cnt++;
        }
        else if (strncmp(&fcn_expr[char_i], "pi", 2) == 0)
        {

            fcn[tkn_cnt].token_type = LITERAL;
            fcn[tkn_cnt].literal = M_PI;
            fcn[tkn_cnt].bracket_lvl = brckt_cnt;
            printf("\ntoken_ary[%d] = PI : %f", tkn_cnt, fcn[tkn_cnt].literal);

            char_i += 1;
            tkn_cnt++;
        }
        else if (fcn_expr[char_i] == 'e')
        {

            fcn[tkn_cnt].token_type = LITERAL;
            fcn[tkn_cnt].literal = M_E;
            fcn[tkn_cnt].bracket_lvl = brckt_cnt;
            printf("\ntoken_ary[%d] = NATURAL NUM: %f", tkn_cnt, fcn[tkn_cnt].literal);
            tkn_cnt++;
        }

        else if (is_letter(fcn_expr[char_i]))
        {
            fcn[prev_oprtr_j].nxt_oprtr_j = tkn_cnt;
            prev_oprtr_j = tkn_cnt;

            if (strncmp(&fcn_expr[char_i], "sin", 3) == 0)
            {

                fcn[tkn_cnt].token_type = SIN;
                printf("\ntoken_ary[%d] = SIN", tkn_cnt);
                char_i += 2;
            }
            else if (strncmp(&fcn_expr[char_i], "cos", 3) == 0)
            {
                fcn[tkn_cnt].token_type = COS;
                printf("\ntoken_ary[%d] = COS", tkn_cnt);
                char_i += 2;
            }
            else if (strncmp(&fcn_expr[char_i], "tan", 3) == 0)
            {
                fcn[tkn_cnt].token_type = TAN;
                printf("\ntoken_ary[%d] = TAN", tkn_cnt);
                char_i += 2;
            }
            else if (strncmp(&fcn_expr[char_i], "asin", 4) == 0)
            {
                fcn[tkn_cnt].token_type = ARCSIN;
                printf("\ntoken_ary[%d] = ARCSIN", tkn_cnt);
                char_i += 3;
            }
            else if (strncmp(&fcn_expr[char_i], "acos", 4) == 0)
            {
                fcn[tkn_cnt].token_type = ARCCOS;
                printf("\ntoken_ary[%d] = ARCCOS", tkn_cnt);
                char_i += 3;
            }
            else if (strncmp(&fcn_expr[char_i], "atan", 4) == 0)
            {
                fcn[tkn_cnt].token_type = ARCTAN;
                printf("\ntoken_ary[%d] = ARCTAN", tkn_cnt);
                char_i += 3;
            }
            else if (strncmp(&fcn_expr[char_i], "log", 3) == 0)
            {
                fcn[tkn_cnt].token_type = LOG;
                printf("\ntoken_ary[%d] = LOG", tkn_cnt);
                char_i += 2;
            }
            else if (strncmp(&fcn_expr[char_i], "ln", 2) == 0)
            {
                fcn[tkn_cnt].token_type = LN;
                printf("\ntoken_ary[%d] = LN", tkn_cnt);
                char_i += 1;
            }
            else
            {
                illegal_char_flag = true;
                printf("\n Illegal character combination detected @ string index %d.\n", char_i);
                return false;
            }

            fcn[tkn_cnt].UNARY = true;
            fcn[tkn_cnt].bracket_lvl = brckt_cnt;
            tkn_cnt++;
            node_cnt++;
        }

        else if (fcn_expr[char_i] == '-' && (tkn_cnt == 0 || fcn[tkn_cnt - 1].BINARY == true || fcn[tkn_cnt - 1].token_type == OPEN_BRACKET))
        {
            fcn[prev_oprtr_j].nxt_oprtr_j = tkn_cnt;
            prev_oprtr_j = tkn_cnt;

            fcn[tkn_cnt].token_type = NEG;
            fcn[tkn_cnt].UNARY = true;
            fcn[tkn_cnt].bracket_lvl = brckt_cnt;

            printf("\ntoken_ary[%d] = UNARY NEG", tkn_cnt);
            tkn_cnt++;

            node_cnt++;
        }

        else if (fcn_expr[char_i] == '+' && (tkn_cnt == 0 || fcn[tkn_cnt - 1].BINARY == true || fcn[tkn_cnt - 1].token_type == OPEN_BRACKET))
        {
            fcn[prev_oprtr_j].nxt_oprtr_j = tkn_cnt;
            prev_oprtr_j = tkn_cnt;

            fcn[tkn_cnt].token_type = POS;
            fcn[tkn_cnt].UNARY = true;
            fcn[tkn_cnt].bracket_lvl = brckt_cnt;

            printf("\ntoken_ary[%d] = UNARY POS", tkn_cnt);

            tkn_cnt++;

            node_cnt++;
        }

        else if (is_binary_operator(fcn_expr[char_i]))
        {
            fcn[prev_oprtr_j].nxt_oprtr_j = tkn_cnt;
            prev_oprtr_j = tkn_cnt;

            if (fcn_expr[char_i] == '^')
            {
                fcn[tkn_cnt].token_type = EXP;
                fcn[tkn_cnt].BINARY = true;
                fcn[tkn_cnt].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = EXP", tkn_cnt);

                tkn_cnt++;
            }
            else if (fcn_expr[char_i] == '*')
            {
                fcn[tkn_cnt].token_type = MULT;
                fcn[tkn_cnt].BINARY = true;
                fcn[tkn_cnt].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = MULT", tkn_cnt);

                tkn_cnt++;
            }
            else if (fcn_expr[char_i] == '/')
            {
                fcn[tkn_cnt].token_type = DIVIDE;
                fcn[tkn_cnt].BINARY = true;
                fcn[tkn_cnt].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = DIVIDE", tkn_cnt);

                tkn_cnt++;
            }
            else if (fcn_expr[char_i] == '+')
            {
                fcn[tkn_cnt].token_type = ADD;
                fcn[tkn_cnt].BINARY = true;
                fcn[tkn_cnt].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = ADD", tkn_cnt);

                tkn_cnt++;
            }
            else if (fcn_expr[char_i] == '-')
            {
                fcn[tkn_cnt].token_type = SUBTRACT;
                fcn[tkn_cnt].BINARY = true;
                fcn[tkn_cnt].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = SUBTRACT", tkn_cnt);

                tkn_cnt++;
            }

            node_cnt++;
        }

        else if (fcn_expr[char_i] == '(')
        {
            fcn[tkn_cnt].token_type = OPEN_BRACKET;
            fcn[tkn_cnt].rcrsive_k_init = node_cnt;
            brckt_j_ary[brckt_cnt] = tkn_cnt;
            brckt_cnt++;
            printf("\ntoken_ary[%d] = OPEN_BRACKET", tkn_cnt);

            tkn_cnt++;
        }

        else if (fcn_expr[char_i] == ')')
        {
            fcn[tkn_cnt].token_type = CLOSED_BRACKET;
            brckt_cnt--;

            fcn[tkn_cnt].rcrsive_k_end = node_cnt - 1;
            fcn[brckt_j_ary[brckt_cnt]].r_brckt_j = tkn_cnt;
            printf("\ntoken_ary[%d] = CLOSED_BRACKET", tkn_cnt);

            tkn_cnt++;
        }

        else if (is_num(fcn_expr[char_i]))
        {

            unsigned char k = char_i;
            while (is_num(fcn_expr[k]))
            {
                k++;
            }

            fcn[tkn_cnt].token_type = LITERAL;
            fcn[tkn_cnt].literal = cstr_to_flt(&fcn_expr[char_i], k - char_i);
            fcn[tkn_cnt].bracket_lvl = brckt_cnt;

            printf("\ntoken_ary[%d] = LITERAL : %f", tkn_cnt, fcn[tkn_cnt].literal);

            tkn_cnt++;
            char_i = k - 1;
        }

        else if (fcn_expr[char_i] != ' ')
        {
            illegal_tkn_flag == true;
            illegal_char_flag == true;
            printf("\n Illegal character detected @ string index %d.\n", char_i);
            return false;
        }
    }

    if (brckt_cnt != 0)
    {
        printf("\nInvalid function expression.");
        return false;
    }
    if (node_cnt == 0)
    {
        fcn[tkn_cnt].token_type = POS;
        fcn[tkn_cnt].UNARY = true;
        fcn[tkn_cnt].bracket_lvl = 0;
        node_cnt += 1;
        tkn_cnt += 1;
    }

    return true;
}

unsigned char Function::recursive_token_parser(unsigned char k_init, unsigned char k_end, unsigned char j_init, unsigned char j_end, oper_t *init_result_adr, unsigned char this_brckt_lvl)
{
    // Indexing variable to store the position of the next (same bracket level) operator in the node array:
    unsigned char nxt_node_k;
    // Indexing variable to store the current position in the node array (initialized to the first node):
    unsigned char node_k = k_init;

    // Indexing variable to store the position of the root node in the current tree (initialized to the first node):
    unsigned char root_k = k_init;

    // The index in the toxenized function array that corresponds to the next operator that we are comparing to the current one:
    char nxt_oprtr_j = j_init;
    // pointers to store the addresses that we want to assign the node results and operands to:
    oper_t *target_result_adr = init_result_adr;
    oper_t *target_operand_adr = init_result_adr;

    for (unsigned char tkn_cnt = j_init; tkn_cnt < j_end; tkn_cnt++)
    {

        if (fcn[tkn_cnt].token_type >= 5)
        {

            if (fcn[tkn_cnt].bracket_lvl == this_brckt_lvl)
            {
                target_operand_adr = &node_ary[node_k].operands[0];
                break;
            }
            else
            {
                node_k++;
            }
        }
    }

    // tkn_cnt stores the current position in the tokenized function expression array:
    for (unsigned char tkn_cnt = j_init; tkn_cnt < j_end; tkn_cnt++)
    {
        // if the current token is a variable or a literal:

        if (fcn[tkn_cnt].token_type == LITERAL)
        {
            target_operand_adr->literal = fcn[tkn_cnt].literal;
        }

        else if (fcn[tkn_cnt].token_type == VARIABLE)
        {
            target_operand_adr->variable = 'x';
        }

        // if the current token in the tokenized function array is an operator:
        else if (fcn[tkn_cnt].token_type >= 5)
        {
            node_ary[node_k].op_token = fcn[tkn_cnt].token_type;
            node_ary[node_k].result_adr = target_result_adr;

            // Unary operators can have either of their operands assigned; just make sure the evaluator checks to see which one
            // has been assigned:
            target_operand_adr = &node_ary[node_k].operands[fcn[tkn_cnt].BINARY];

            nxt_node_k = node_k + 1;
            nxt_oprtr_j = fcn[tkn_cnt].nxt_oprtr_j;

            while (fcn[tkn_cnt].bracket_lvl != fcn[nxt_oprtr_j].bracket_lvl && nxt_oprtr_j != 0)
            {
                nxt_oprtr_j = fcn[nxt_oprtr_j].nxt_oprtr_j;
                nxt_node_k++;
            }

            if (nxt_oprtr_j < j_end && nxt_oprtr_j != 0)
            {

                if (fcn[nxt_oprtr_j].token_type < node_ary[root_k].op_token)
                {
                    target_result_adr = node_ary[root_k].result_adr;
                    node_ary[root_k].result_adr = &(node_ary[nxt_node_k].operands[0]);
                    root_k = nxt_node_k;
                }

                else if (fcn[nxt_oprtr_j].token_type > node_ary[node_k].op_token)
                {
                    target_result_adr = &node_ary[node_k].operands[fcn[tkn_cnt].BINARY];
                    target_operand_adr = &node_ary[nxt_node_k].operands[0];
                }
                else
                {
                    target_result_adr = node_ary[node_k].result_adr;
                    node_ary[node_k].result_adr = &node_ary[nxt_node_k].operands[0];
                }
                // j index updates to the next right adjacent operator node that is at the same bracket depth:
                // (This will typically just be the next operator but if there is a bracketed expression
                // such as x^(x+2)+7, node_k will point from ^ straight to +. Also, it is inside the
                // if (nxt_oprtr_j != -1 && node_k < k_end) statement because we only want to change
                // node_k if there is another operator to go to:

                node_k = nxt_node_k;
            }
        }
        else if (fcn[tkn_cnt].token_type == OPEN_BRACKET)
        {

            // Recursively parse the sub-expression within the brackets:
            recursive_token_parser(fcn[tkn_cnt].rcrsive_k_init, fcn[fcn[tkn_cnt].r_brckt_j].rcrsive_k_end, tkn_cnt + 1, fcn[tkn_cnt].r_brckt_j, target_operand_adr, this_brckt_lvl + 1);
            tkn_cnt = fcn[tkn_cnt].r_brckt_j;
            node_k = fcn[tkn_cnt].rcrsive_k_end + 1;
        }
    }

    return root_k;
}
