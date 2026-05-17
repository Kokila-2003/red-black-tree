#include "rbt.h" // Header file for RB Tree operations

void left_rotate(tree_t **root, tree_t *x)
{
    tree_t *y = x->right; // Store right child of x

    x->right = y->left; // Move y's left subtree to x's right

    if(y->left != NULL)
        y->left->parent = x; // Update parent of moved subtree

    y->parent = x->parent; // Link y with x's parent
    
    if(x->parent == NULL)
        *root = y; // Update root if x was root node

    else if(x == x->parent->left)
        x->parent->left = y; // Attach y to left side

    else 
        x->parent->right = y; // Make x as left child of y
    
    y->left = x; // Make x as left child of y
    
    x->parent = y; // Update parent of x
}


void right_rotate(tree_t **root, tree_t *y)
{
    tree_t *x = y->left; // Store left child of y

    y->left = x->right; // Move x's right subtree to y's left

    if(x->right != NULL)
        x->right->parent = y; // Update parent of moved subtree

    x->parent = y->parent; // Link x with y's parent
    
    if(y->parent == NULL)
        *root = x; // Update root if y was root node

    else if(y == y->parent->left)
        y->parent->left = x; // Attach x to left side

    else 
        y->parent->right = x; // Attach x to right side
    
    x->right = y; // Make y as right child of x
    
    y->parent = x;  // Update parent of y
}