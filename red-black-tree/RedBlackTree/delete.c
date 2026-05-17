/*******************************************************************************************************************************************************************
*Title			: Deletion
*Description		: This function performs deleting of the given data from the given Red Black tree.
*Prototype		: int delete(tree_t **root, data_t item); 
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: item – Data to be deleted from the Red Black tree.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h" // Header file for RB Tree operations

void transplant(tree_t **root,
		tree_t *u,
		tree_t *v)
{
	if(u->parent == NULL)
	{
		*root = v; // Replace root node
	}
	else if(u == u->parent->left)
	{
		u->parent->left = v; // Replace left child
	}
	else
	{
		u->parent->right = v; // Replace right child
	}

	if(v != NULL)
	{
		v->parent = u->parent; // Update parent pointer
	}
}



void delete_fixup(tree_t **root, tree_t *node)
{
	tree_t *sibling;

	// Fix double black problem
	while(node != *root && node != NULL &&  node->color == BLACK)
	{
		// LEFT SIDE cases
		if(node == node->parent->left)
		{
			sibling = node->parent->right; // Find sibling node

			// Sibling NULL case
			if(sibling == NULL)
			{
				node = node->parent;
				continue;
			}

			// RED sibling case
			if(sibling->color == RED)
			{
				sibling->color = BLACK;

				node->parent->color = RED;

				left_rotate(root, node->parent); // Rotate left

				sibling = node->parent->right;
			}

			// BLACK sibling with BLACK children
			if((sibling->left == NULL || sibling->left->color == BLACK) && (sibling->right == NULL || sibling->right->color == BLACK))
			{
				sibling->color = RED;

				node = node->parent;
			}
			else
			{
				// INNER child case
				if(sibling->right == NULL || sibling->right->color == BLACK)
				{
					if(sibling->left != NULL)
					{
						sibling->left->color = BLACK;
					}

					sibling->color = RED;

					right_rotate(root,
						     sibling); // Rotate right

					sibling = node->parent->right;
				}

				// OUTER child case
				sibling->color = node->parent->color;

				node->parent->color = BLACK;

				if(sibling->right != NULL)
				{
					sibling->right->color = BLACK;
				}

				left_rotate(root, node->parent); // Final rotation

				node = *root;
			}
		}

		// RIGHT SIDE cases
		else
		{
			sibling = node->parent->left; // Find sibling node

			// Sibling NULL case
			if(sibling == NULL)
			{
				node = node->parent;
				continue;
			}

			// RED sibling case
			if(sibling->color == RED)
			{
				sibling->color = BLACK;

				node->parent->color = RED;

				right_rotate(root, node->parent); // Rotate right

				sibling = node->parent->left;
			}

			// BLACK sibling with BLACK children
			if((sibling->left == NULL || sibling->left->color == BLACK) && (sibling->right == NULL || sibling->right->color == BLACK))
			{
				sibling->color = RED;

				node = node->parent;
			}
			else
			{
				// INNER child case
				if(sibling->left == NULL || sibling->left->color == BLACK)
				{
					if(sibling->right != NULL)
					{
						sibling->right->color = BLACK;
					}

					sibling->color = RED;

					left_rotate(root, sibling); // Rotate left

					sibling = node->parent->left;
				}

				// OUTER child case
				sibling->color = node->parent->color;

				node->parent->color = BLACK;

				if(sibling->left != NULL)
				{
					sibling->left->color = BLACK;
				}

				right_rotate(root, node->parent); // Final rotation

				node = *root;
			}
		}
	}

	if(node != NULL)
	{
		node->color = BLACK; // Ensure node becomes black
	}
}



int delete_node(tree_t **root, data_t item)
{
	tree_t *node;

	node = search_node(*root, item); // Search node to delete

	if(node == NULL)
	{
		return FAILURE; // Return failure if node not found
	}

	tree_t *child;

	int original_color = node->color; // Store original node color

	// CASE 1 : No left child
	if(node->left == NULL)
	{
		child = node->right;

		transplant(root, node, node->right);
	}

	// CASE 2 : No right child
	else if(node->right == NULL)
	{
		child = node->left;

		transplant(root, node, node->left);
	}

	// CASE 3 : Two children
	else
	{
		tree_t *successor;

		successor = find_successor(node); // Find inorder successor

		original_color = successor->color;

		child = successor->right;

		if(successor->parent != node)
		{
			transplant(root, successor, successor->right);

			successor->right = node->right;

			successor->right->parent = successor;
		}

		transplant(root, node, successor);

		successor->left = node->left;

		successor->left->parent = successor;

		successor->color = node->color; // Maintain RB Tree color
	}

	free(node); // Free deleted node memory

	// Fix tree if deleted node was BLACK
	if(original_color == BLACK && child != NULL)
	{
		delete_fixup(root, child);
	}

	// Root should always be BLACK
	if(*root != NULL)
	{
		(*root)->color = BLACK;
	}

	return SUCCESS;
}