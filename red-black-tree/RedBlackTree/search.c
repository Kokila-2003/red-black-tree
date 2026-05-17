#include "rbt.h"

tree_t *search_node(tree_t *root, data_t item) // Header file for RB Tree declarations
{
    tree_t *current = root; // Start searching from root node

    while(current != NULL) // Traverse until node becomes NULL
    {
        if(item < current->data) // Move left if item is smaller
            current = current->left;

        else if(item > current->data) // Move right if item is greater
            current = current->right;

        else  
            return current; // Return node if data matches
    }

    return NULL;
}

tree_t *find_successor(tree_t *node)
{
    if(node == NULL || node->right == NULL) // Check for invalid successor case
        return NULL;
    
    tree_t *current = node->right; // Move to right subtree

    while(current->left != NULL) // Find leftmost node
    {
        current = current->left;
    }

    return current; // Return inorder successor node
}