#include "Function.h"

void Function::init_fcn(unsigned char token_cnt, unsigned char oprtr_cnt, token_struct *token_array)
{
    tkn_cnt = token_cnt;
    node_cnt = oprtr_cnt;
    fcn = token_array;
    node_ary = new Node[node_cnt];
}

unsigned char Function::recursive_token_parser(unsigned char j_init, unsigned char j_end, unsigned char i_init, unsigned char i_end, oper_t *init_result_adr)
{
    // Indexing variable to store the position of the next (same bracket level) operator in the node array:
    unsigned char nxt_node_j;
    // Indexing variable to store the current position in the node array (initialized to the first node):
    unsigned char node_j = j_init;

    // Indexing variable to store the position of the root node in the current tree (initialized to the first node):
    unsigned char root_j = j_init;

    unsigned char precedence_score = 0;
    // The index in the toxenized function array that corresponds to the next operator that we are comparing to the current one:
    char next_operator_i = i_init;
    // pointers to store the addresses that we want to assign the node results and operands to:
    oper_t *target_result_adr = init_result_adr;
    oper_t *target_operand_adr = &node_ary[j_init].operands[0];
    if (j_init == j_end)
        target_operand_adr = init_result_adr;

    // token_i stores the current position in the tokenized function expression array:
    for (unsigned char token_i = i_init; token_i < i_end; token_i++)
    {
        // if the current token is a variable or a constant:

        if (fcn[token_i].token_type == CONSTANT)
        {
            target_operand_adr->literal = fcn[token_i].constant;
        }

        else if (fcn[token_i].token_type == VARIABLE)
        {
            target_operand_adr->variable = 'x';
        }

        // if the current token in the tokenized function array is an operator:
        else if (fcn[token_i].token_type >= 5)
        {
            node_ary[node_j].op_token = fcn[token_i].token_type;
            node_ary[node_j].result_adr = target_result_adr;
            
            // Unary operators can have either of their operands assigned; just make sure the evaluator checks to see which one
            // has been assigned:
            target_operand_adr = &node_ary[node_j].operands[1];
            if (node_j == j_end)
            {
                break;
            }

            nxt_node_j = node_j + 1;
            next_operator_i = fcn[token_i].next_oprtr_i;

            while (1)
            {

                if (fcn[token_i].bracket_lvl == fcn[next_operator_i].bracket_lvl || next_operator_i == -1)
                {
                    break;
                }

                next_operator_i = fcn[next_operator_i].next_oprtr_i;
                nxt_node_j++;
            }
            
            if (next_operator_i != -1 && node_j < j_end) {

                if (fcn[next_operator_i].token_type < node_ary[root_j].op_token)
                {
                    target_result_adr = node_ary[root_j].result_adr;
                    node_ary[root_j].result_adr = &(node_ary[nxt_node_j].operands[0]);
                    root_j = nxt_node_j;
                }
    
                else if (fcn[next_operator_i].token_type > node_ary[node_j].op_token)
                {
                    target_result_adr = &node_ary[node_j].operands[fcn[token_i].BINARY];
                    target_operand_adr = &node_ary[nxt_node_j].operands[0];
                }
                else
                {
                    target_result_adr = node_ary[node_j].result_adr;
                    node_ary[node_j].result_adr = &node_ary[nxt_node_j].operands[0];
                }
                 // j index updates to the next right adjacent operator node that is at the same bracket depth:
                // (This will typically just be the next operator but if there is a bracketed expression
                // such as x^(x+2)+7, node_j will point from ^ straight to +. Also, it is inside the 
                // if (next_operator_i != -1 && node_j < j_end) statement because we only want to change
                // node_j if there is another operator to go to:
                
                node_j = nxt_node_j;
            }    
        }
        // else if (fcn[token_i].token_type == OPEN_BRACKET)
        // {

        // Recursively parse the sub-expression within the brackets:
        //      recursive_token_parser(node_j, fcn[fcn[token_i].matching_bracket_i].last_oprtr_j, token_i + 1, fcn[token_i].matching_bracket_i - 1, target_operand_adr);
        //      token_i = fcn[token_i].matching_bracket_i + 1;
        //      node_j = fcn[fcn[token_i].matching_bracket_i].last_oprtr_j + 1;
        // }
    }

    return root_j;
}
