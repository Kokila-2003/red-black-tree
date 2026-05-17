/*******************************************************************************************************************************************************************
*Title			: Find Maximum
*Description		: This function finds the maximum data from the given Red Black tree.
*Prototype		: int find_maximum(tree_t **root, data_t *max);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: max – Maximum data present in the tree is collected via this pointer.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h" // Header file for RB Tree functions

int find_maximum(tree_t **root, data_t *max)
{
	if(*root == NULL)
	    return FAILURE; // Return failure if tree is empty

	tree_t *current = *root; // Start traversal from root node

	while(current->right != NULL)
	    current = current->right; // Move to rightmost node

	*max = current->data; // Store maximum value
	
	return SUCCESS; // Return success after finding maximum
}