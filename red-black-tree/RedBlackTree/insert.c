/*******************************************************************************************************************************************************************
*Title			: Insertion
*Description		: This function performs inserting the new data into the given Red Black tree.
*Prototype		: int insert(tree_t **root, data_t item);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: item – New data to be inserted into the Red Black tree.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h" // Header file for RB Tree functions

int insert(tree_t **root, data_t item)
{
	tree_t *new = create_node(item); // Create new node

	if(new == NULL)
	    return FAILURE; // Return failure if memory allocation fails

	//tree empty
	if(*root == NULL)
	{
		*root = new; // Make new node as root

		new->color = BLACK; // Root node should always be black

		return SUCCESS;
	}	

	// BST traversal to find insertion position

	tree_t *current = *root;
	tree_t *parent = NULL;

	while(current != NULL)
	{
		parent = current;  // Store parent node

		if(current->data > item)
		    current = current->left; // Move left

		else if(current->data < item)
		    current = current->right; // Move right

		else
		    return FAILURE;		// Duplicate data not allowed
	}

	new->parent = parent; // Assign parent to new node

	// Attach node to left or right side

	if(item > parent->data)
	    parent->right = new;

	else
	    parent->left = new;	

    insert_fixup(root, new); // Balance RB Tree after insertion

	return SUCCESS;	
}

tree_t *create_node(data_t data)
{
	tree_t *new = malloc(sizeof(tree_t)); // Allocate memory for new node

	if(new == NULL)
	{
		return NULL; // Return NULL if allocation fails
	}

	new->data = data; // Store data in node

	new->left = NULL;
	new->right = NULL;

	new->parent = NULL;

	new->color = RED; // New node is always inserted as RED

	return new;

}

void insert_fixup(tree_t **root, tree_t *node)
{
	tree_t *parent;
	tree_t *grandparent;
	tree_t *uncle;

	// Fix violations while parent is RED
	while(node != *root && node->parent->color == RED)
	{
		parent = node->parent;

		grandparent = parent->parent;

		// LEFT side cases
		if(parent == grandparent->left)
		{
		    uncle = grandparent->right; // Find uncle node

			// Recoloring case
			if(uncle != NULL && uncle->color == RED)
			{
				parent->color = BLACK;

				uncle->color = BLACK;

				grandparent->color = RED;

				node = grandparent;  // Move node upward
			}
			else
			{
				// Left Right rotation case
				if(node == parent->right)
				{
					left_rotate(root, parent);

					node = parent;

					parent = node->parent;
				}

				parent->color = BLACK;

				grandparent->color = RED;

				right_rotate(root, grandparent); // Right rotation
			}
		}
		else // RIGHT side cases
		{
		    uncle = grandparent->left; // Find uncle node

			// Recoloring case
			if(uncle != NULL && uncle->color == RED)
			{
				parent->color = BLACK;

				uncle->color = BLACK;

				grandparent->color = RED;

				node = grandparent; // Move node upward
			}
			else
			{
				// Right Left rotation case
				if(node == parent->left)
				{
					right_rotate(root, parent);

					node = parent;

					parent = node->parent;
				}

				parent->color = BLACK;

				grandparent->color = RED;

				left_rotate(root, grandparent); // Left rotation
			}
		}
	}
	(*root)->color = BLACK; // Ensure root is always black
}