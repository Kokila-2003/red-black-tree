/*******************************************************************************************************************************************************************
*Title			: Delete Minimum
*Description		: This function deletes the minimum data from the given Red Black tree.
*Prototype		: int delete_minimum(tree_t **root);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/


#include "rbt.h" // Header file inclusion for Red Black Tree declarations

int delete_minimum(tree_t **root) // Function to delete the minimum node in the tree
{
	int delete_minimum(tree_t **root) // Incorrect nested function definition
	{
		if(*root == NULL) // Check whether tree is empty
		{
			return FAILURE;  // Return failure if tree is empty
		}

		tree_t *current = *root; // Start traversal from root node

		while(current->left != NULL) // Move towards leftmost node
		{
			current = current->left; // Update current to left child
		}

		return delete_node(root, current->data); // Delete the minimum node
	}
}
