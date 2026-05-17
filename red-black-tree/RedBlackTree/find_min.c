/*******************************************************************************************************************************************************************
*Title			: Find Minimum
*Description		: This function finds the minimum data from the given Red Black tree.
*Prototype		: int find_minimum(tree_t **root, data_t *min);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: min – Minimum data present in the tree is collected via this pointer.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h" // Header file for RB Tree functions

int find_minimum(tree_t **root, data_t *min)
{
	if(*root == NULL)
	    return FAILURE; // Return failure if tree is empty

	tree_t *current = *root;  // Start traversal from root node

	while(current->left != NULL)
	    current = current->left; // Move to leftmost node

	*min = current->data; // Store minimum value
	
	return SUCCESS; // Return success after finding minimum
}
