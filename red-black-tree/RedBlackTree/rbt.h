/***************************************************************************************************************************************************************
*Title		: This the header file for the Red Black Tree
****************************************************************************************************************************************************************/
#ifndef RBT_H
#define RBT_H

#include <stdio.h> // Standard input and output functions
#include <stdlib.h> // Standard library functions like malloc and free

#define SUCCESS 0 // Macro for successful operation
#define FAILURE -1 // Macro for failed operation

#define RED 0 // RED node color representation
#define BLACK 1 // BLACK node color representation

typedef int data_t; // Define data type for tree data

// Structure definition for RB Tree node
typedef struct node
{
	struct node *left; // Pointer to left child
	data_t data; // Data stored in node
	struct node *right; // Pointer to right child
	struct node *parent; // Pointer to parent node
	int color; // Node color (RED or BLACK)
}tree_t;

/* Function prototypes declaration */

/* INSERT OPERATIONS */

tree_t *create_node(data_t data); // Create new RB Tree node

int insert(tree_t **root, data_t data); // Insert node into RB Tree

void insert_fixup(tree_t **root, tree_t *node); // Fix RB Tree after insertion


/* ROTATION OPERATIONS */

void left_rotate(tree_t **root, tree_t *x); // Perform left rotation

void right_rotate(tree_t **root, tree_t *y); // Perform right rotation


/* SEARCH OPERATION */

tree_t *search_node(tree_t *root, data_t item); // Search node in RB Tree


/* MINIMUM / MAXIMUM OPERATIONS */

int find_minimum(tree_t **root, data_t *min); // Find minimum node value

int find_maximum(tree_t **root, data_t *max); // Find maximum node value


/* DELETE OPERATIONS */

void transplant(tree_t **root, tree_t *u, tree_t *v); // Replace subtree

void delete_fixup(tree_t **root, tree_t *node); // Fix RB Tree after deletion

tree_t *find_successor(tree_t *node); // Find inorder successor

int delete_node(tree_t **root, data_t item); // Delete specific node

int delete_minimum(tree_t **root); // Delete minimum node

int delete_maximum(tree_t **root); // Delete maximum node


/* TRAVERSAL OPERATIONS */

void inorder(tree_t *root); // Inorder traversal

void print_tree(tree_t *root,int space); // Print RB Tree structure

#endif // End of header file