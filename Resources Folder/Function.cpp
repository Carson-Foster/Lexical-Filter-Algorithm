#include "Function.h"
#include <cstring>
#include <stdio.h>

#define _USE_MATH_DEFINES
#include <math.h>

// Converts a digit-and-decimal-point substring to a float. The caller provides
// the substring length; this helper does not parse a sign or exponent suffix.
float cstr_to_flt(char *num, unsigned char num_len)
{

    // If there is no decimal point, treat it as being after the final digit.
    unsigned char decimal_index = num_len;
    float highest_order_exponent = num_len - 1;

    // Locate the decimal point to determine the place value of each digit.
    for (int char_i = 0; char_i < num_len; char_i++)
    {

        if (num[char_i] == '.')
        {

            decimal_index = char_i;
            highest_order_exponent = decimal_index - 1;
            break;
        }
    }

    float return_flt = 0.0;
    float ctr = 0;
    float interim_flt = 0.0;

    // Skip the decimal point and add each digit at its corresponding power
    // of ten.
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

// Character checks used by tokenize_expr to recognize supported operators,
// lowercase function names, digits, and decimal points.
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

// Scans the expression from left to right, appending tokens to fcn. Recognized
// names include x, pi, e, and the supported lowercase math functions. Spaces
// are skipped; operator and bracket metadata is recorded for the parser. The
// caller must provide a sufficiently large fcn buffer.
bool Function::tokenize_expr(char *fcn_expr, unsigned char expr_len)
{
    char brckt_j_ary[128] = {0};

    // Tracks the current nesting depth and indexes the opening-bracket table.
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
                fcn[tkn_cnt].token_type = MULTIPLY;
                fcn[tkn_cnt].BINARY = true;
                fcn[tkn_cnt].bracket_lvl = brckt_cnt;

                printf("\ntoken_ary[%d] = MULTIPLY", tkn_cnt);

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

// Constructs the operator-node tree for the supplied token range. Values and
// variables are assigned to operand slots, while parenthesized ranges are
// parsed recursively. Operator precedence is taken from the token values.
unsigned char Function::recursive_token_parser(unsigned char k_init, unsigned char k_end, unsigned char j_init, unsigned char j_end, oper_t *init_result_adr, unsigned char this_brckt_lvl)
{
    // Index of the next operator node at the current bracket depth.
    unsigned char nxt_node_k;
    // Current position in the node array.
    unsigned char node_k = k_init;

    // Root operator node for this recursive parse.
    unsigned char root_k;

    // Token index of the next operator being compared.
    char nxt_oprtr_j = j_init;

    // Destination for this parse's result and the operand currently being set.
    oper_t *target_result_adr = init_result_adr;
    oper_t *target_operand_adr = init_result_adr;

    // Find the first operator at this bracket depth and start with its
    // left-hand operand. Operators inside nested brackets are skipped here.
    for (unsigned char tkn_cnt = j_init; tkn_cnt < j_end; tkn_cnt++)
    {

        if (fcn[tkn_cnt].token_type >= 5)
        {

            if (fcn[tkn_cnt].bracket_lvl == this_brckt_lvl)
            {
                target_operand_adr = &node_ary[node_k].operands[0];
                root_k = node_k;
                break;
            }
            else
            {
                node_k++;
            }
        }
    }

    // Populate operand values and connect operator nodes across this token range.
    for (unsigned char tkn_cnt = j_init; tkn_cnt < j_end; tkn_cnt++)
    {
        if (fcn[tkn_cnt].token_type == LITERAL)
        {
            target_operand_adr->literal = fcn[tkn_cnt].literal;
        }

        else if (fcn[tkn_cnt].token_type == VARIABLE)
        {
            target_operand_adr->variable = 'x';
        }

        else if (fcn[tkn_cnt].token_type >= 5)
        {
            node_ary[node_k].op_token = fcn[tkn_cnt].token_type;
            node_ary[node_k].result_adr = target_result_adr;

            // Binary operators receive their right operand here; unary
            // operators use operand zero.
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
                // Continue at the next operator found at this bracket depth.
                node_k = nxt_node_k;
            }
        }
        else if (fcn[tkn_cnt].token_type == OPEN_BRACKET)
        {

            // Parse the parenthesized expression into the current operand.
            recursive_token_parser(fcn[tkn_cnt].rcrsive_k_init, fcn[fcn[tkn_cnt].r_brckt_j].rcrsive_k_end, tkn_cnt + 1, fcn[tkn_cnt].r_brckt_j, target_operand_adr, this_brckt_lvl + 1);
            tkn_cnt = fcn[tkn_cnt].r_brckt_j;
            node_k = fcn[tkn_cnt].rcrsive_k_end + 1;
        }
    }

    return root_k;
}

// Walks from a root node through nodes whose results feed its operands,
// assigning each node a layer used by eval_fcn to evaluate dependencies first.
void Function::assign_node_lyrs(unsigned char root_k, unsigned char root_lvl)
{

    unsigned char lvl = root_lvl;
    unsigned char k1 = 0;

    node_ary[root_k].lyr = lvl;

    lvl += 1;

    for (unsigned char k = 0; k < node_cnt; k++)
    {

        if (node_ary[k].result_adr == &node_ary[root_k].operands[0] || node_ary[k].result_adr == &node_ary[root_k].operands[1])
        {

            k1 += 1;
            assign_node_lyrs(k, lvl);

            if (lvl > lwst_lyr)
            {
                lwst_lyr = lvl;
            }
            if (k1 == 2)
            {
                break;
            }
        }
    }
}

// Applies the selected operation to this node's operands. An operand marked
// as x is replaced with x_val; math functions are delegated to the math library.
float Function::node_calc(float x_val, unsigned char node_k)
{
    float op1 = node_ary[node_k].operands[0].literal, op2 = node_ary[node_k].operands[1].literal;

    if (node_ary[node_k].operands[0].variable == 'x')
    {
        op1 = x_val;
    }
    if (node_ary[node_k].operands[1].variable == 'x')
    {
        op2 = x_val;
    }

    switch (node_ary[node_k].op_token)
    {
    case ADD:
        return op1 + op2;
        break;

    case SUBTRACT:
        return op1 - op2;
        break;

    case MULTIPLY:
        return op1 * op2;
        break;

    case DIVIDE:
        return op1 / op2;
        break;

    case POS:
        return op1;
        break;

    case NEG:
        return -op1;
        break;

    case EXP:
        return pow(op1, op2);
        break;

    case ARCTAN:
        return atan(op1);
        break;

    case ARCSIN:
        return asin(op1);
        break;

    case ARCCOS:
        return acos(op1);
        break;

    case TAN:
        return tan(op1);
        break;

    case LOG:
        return log10(op1);
        break;

    case LN:
        return log(op1);
        break;

    case SIN:
        return sin(op1);
        break;
    case COS:
        return cos(op1);
        break;
    default:
        return 0.0;
    }
}

// Evaluates non-root layers from deepest to shallowest, then evaluates and
// returns the root node's value.
float Function::eval_fcn(float x_val)
{

    unsigned char crnt_lyr = lwst_lyr;

    for (; crnt_lyr > 0; crnt_lyr--)
    {

        for (unsigned char node_k = 0; node_k < node_cnt; node_k++)
        {

            if (node_ary[node_k].lyr == crnt_lyr)
                node_ary[node_k].result_adr->literal = node_calc(x_val, node_k);
        }
    }

    return node_calc(x_val, root_node_k);
}

void Function::gen_graph_pts(float width, float height)
{
    x_vals = new float[val_cnt + 1];
    y_vals = new float[val_cnt + 1];

    for (float i = 0.0; i < val_cnt + 1; i += 1.0)
    {
        x_vals[(int)i] = dom_min + i * h;
        y_vals[(int)i] = eval_fcn(x_vals[(int)i]);
        printf("\nf(%f) = %f", x_vals[(int)i], y_vals[(int)i]);
    }
}

Function::~Function()
{
    delete[] x_vals;
    delete[] y_vals;
}