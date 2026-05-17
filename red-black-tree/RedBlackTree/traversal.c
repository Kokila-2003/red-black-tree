#include "rbt.h"

void inorder(tree_t *root) // Header file for RB Tree functions
{
    if(root == NULL) // Stop recursion if tree is empty
        return;

    inorder(root->left); // Traverse left subtree
    
    printf("%d(%c) ", root->data, root->color == RED ? 'R' : 'B'); // Print node data and color

    inorder(root->right); // Traverse right subtree
}

void print_tree(tree_t *root, int space)
{
    if(root == NULL) // Return if node is NULL
    {
        return;
    }

    space += 10; // Increase spacing for tree structure

    print_tree(root->right, space);

    printf("\n");

    for(int i = 10; i < space; i++) // Print spaces for formatting
    {
        printf(" ");
    }

    printf("%d(%c)\n",
           root->data,
           root->color == RED ? 'R' : 'B'); // Print node data and color

    print_tree(root->left, space); // Print left subtree
}