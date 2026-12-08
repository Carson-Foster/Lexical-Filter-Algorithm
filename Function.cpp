#include "Function.h"

unsigned char Function::recursive_token_parser(unsigned char j_init, unsigned char j_end, unsigned char i_init, unsigned char i_end, unsigned char fcn_cnt, oper_t *init_result_adr)
{
    unsigned char nxt_node_j;
    // Indexing variable to store the current position in the node array (initialized to the first node):
    unsigned char node_j = j_init;

    // Indexing variable to store the position of the root node in the current tree (initialized to the first node):
    unsigned char root_j = j_init;

    unsigned char next_operator_i = i_init;
    // pointers to store the addresses that we want to assign the node results and operands to:
    oper_t *target_result_adr = init_result_adr;
    oper_t *target_operand_adr = init_result_adr;
    // oper_t *target_operand_adr = &node_ary[j_init].operands[0];

    // token_i stores the current position in the tokenized function expression array:
    for (unsigned char token_i = i_init; token_i < i_end; token_i++)
    {
        // if the current token is a variable or a constant:
        if (fcn[token_i].token_type < 2)
        {
            if (fcn[token_i].token_type == CONSTANT)
            {
                target_operand_adr->literal = fcn[token_i].constant;
                if (j_init == j_end)
                    target_result_adr->literal = fcn[token_i].constant;
            }
            else
            {
                target_operand_adr->variable = 'x';
                if (j_init == j_end)
                    target_result_adr->variable = 'x';
            }
        }

        /* else if(fcn[token_i].UNARY) {
             node_ary[node_j].op_token = fcn[token_i].token_type;
             node_ary[node_j].result_adr = target_operand_adr;

             target_operand_adr = &node_ary[node_j].operands[0];
         }*/

        // if the current token in the tokenized function array is an operator:
        else if (fcn[token_i].token_type >= 5)
        {
            node_ary[node_j].op_token = fcn[token_i].token_type;
            node_ary[node_j].result_adr = target_result_adr;
            next_operator_i = token_i;
            nxt_node_j = node_j;
            while (next_operator_i < i_end)
            {
                next_operator_i += 1;
                if (fcn[next_operator_i].token_type >= 5)
                {
                    nxt_node_j++;
                    if (fcn[next_operator_i].bracket_lvl == fcn[token_i].bracket_lvl)
                    {
                        break;
                    }
                }
            }
            if (fcn[next_operator_i].token_type < node_ary[root_j].op_token)
            {
                target_result_adr = node_ary[root_j].result_adr;
                node_ary[root_j].result_adr = &(node_ary[nxt_node_j].operands[0]);
                root_j = nxt_node_j;
                target_operand_adr = &node_ary[node_j].operands[1];
            }

            else if (fcn[next_operator_i].token_type > node_ary[node_j].op_token)
            {
                target_result_adr = &node_ary[node_j].operands[1];
                target_operand_adr = &node_ary[nxt_node_j].operands[0];
            }
            else if (next_operator_i < i_end)
            {
                target_result_adr = node_ary[node_j].result_adr;
                node_ary[node_j].result_adr = &node_ary[nxt_node_j].operands[0];
                if (node_ary[node_j].op_token <= 50)
                    target_operand_adr = &node_ary[node_j].operands[1];
            }
        }
        else if (fcn[token_i].token_type == OPEN_BRACKET)
        {
        }
    }
}