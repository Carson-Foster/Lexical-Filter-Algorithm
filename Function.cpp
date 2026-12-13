#include "Function.h"

void Function::init_fcn(unsigned char token_cnt, unsigned char oprtr_cnt, token_struct *function)
{
    tkn_cnt = token_cnt;
    node_cnt = oprtr_cnt;
    fcn = function;
    node_ary = new Node[node_cnt];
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

    for (unsigned char tkn_j = j_init; tkn_j < j_end; tkn_j++)
    {

        if (fcn[tkn_j].token_type >= 5)
        {

            if (fcn[tkn_j].bracket_lvl == this_brckt_lvl)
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

    // tkn_j stores the current position in the tokenized function expression array:
    for (unsigned char tkn_j = j_init; tkn_j < j_end; tkn_j++)
    {
        // if the current token is a variable or a literal:

        if (fcn[tkn_j].token_type == LITERAL)
        {
            target_operand_adr->literal = fcn[tkn_j].literal;
        }

        else if (fcn[tkn_j].token_type == VARIABLE)
        {
            target_operand_adr->variable = 'x';
        }

        // if the current token in the tokenized function array is an operator:
        else if (fcn[tkn_j].token_type >= 5)
        {
            node_ary[node_k].op_token = fcn[tkn_j].token_type;
            node_ary[node_k].result_adr = target_result_adr;

            // Unary operators can have either of their operands assigned; just make sure the evaluator checks to see which one
            // has been assigned:
            target_operand_adr = &node_ary[node_k].operands[fcn[tkn_j].BINARY];

            nxt_node_k = node_k + 1;
            nxt_oprtr_j = fcn[tkn_j].nxt_oprtr_j;

            while (fcn[tkn_j].bracket_lvl != fcn[nxt_oprtr_j].bracket_lvl && nxt_oprtr_j != 0)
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
                    target_result_adr = &node_ary[node_k].operands[fcn[tkn_j].BINARY];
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
        else if (fcn[tkn_j].token_type == OPEN_BRACKET)
        {

            // Recursively parse the sub-expression within the brackets:
            recursive_token_parser(fcn[tkn_j].rcrsive_k_init, fcn[fcn[tkn_j].r_brckt_j].rcrsive_k_end, tkn_j + 1, fcn[tkn_j].r_brckt_j, target_operand_adr, this_brckt_lvl + 1);
            tkn_j = fcn[tkn_j].r_brckt_j;
            node_k = fcn[tkn_j].rcrsive_k_end + 1;
        }
    }

    return root_k;
}
