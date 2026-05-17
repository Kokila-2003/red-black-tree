/**************************************************************************************************************************************************************
*Title		: main function(Driver function)
*Description	: This function is used as the driver function for the all the functions
***************************************************************************************************************************************************************/

#include "rbt.h" // Header file for RB Tree operations

int main()
{
    tree_t *root = NULL; // Initialize root node

    // Variables for data storage
    data_t data;
    data_t minimum;
    data_t maximum;

    int operation; // Variable for menu choice
    char option; // Variable to continue program

    do
    {
        // Display menu options
        printf("\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Find Minimum\n");
        printf("4. Delete Minimum\n");
        printf("5. Find Maximum\n");
        printf("6. Delete Maximum\n");

        printf("Enter your choice : ");
        scanf("%d", &operation); // Read user choice

        switch(operation)
        {
            case 1: // Insert node operation

                printf("Enter the data to be inserted into the RB Tree: ");
                scanf("%d", &data);

                if(insert(&root, data) == SUCCESS) // Insert data into tree
                {
                    printf("Insertion Success\n");

                    print_tree(root, 0); // Display updated tree
                }
                else
                {
                    printf("Insertion Failed\n");
                }

                break;


            case 2: // Delete node operation

                printf("Enter the data to be deleted from the RB Tree: ");
                scanf("%d", &data);

                if(delete_node(&root, data) == SUCCESS) // Delete node from tree
                {
                    printf("Deletion Success\n");

                    print_tree(root, 0);  // Display updated tree
                }
                else
                {
                    printf("Data Not Found\n");
                }

                break;


            case 3: // Find minimum node

                if(find_minimum(&root, &minimum) == SUCCESS)
                {
                    printf("Minimum data : %d\n",
                           minimum);

                    print_tree(root, 0); // Display tree
                }
                else
                {
                    printf("Tree Empty\n");
                }

                break;


            case 4: // Delete minimum node

                if(delete_minimum(&root) == SUCCESS)
                {
                    printf("Minimum Deleted\n");

                    print_tree(root, 0); // Display updated tree
                }
                else
                {
                    printf("Tree Empty\n");
                }

                break;


            case 5: // Find maximum node

                if(find_maximum(&root, &maximum) == SUCCESS)
                {
                    printf("Maximum data : %d\n", maximum);

                    print_tree(root, 0); // Display tree
                }
                else
                {
                    printf("Tree Empty\n");
                }

                break;


            case 6: // Delete maximum node

                if(delete_maximum(&root) == SUCCESS)
                {
                    printf("Maximum Deleted\n");

                    print_tree(root, 0); // Display updated tree
                }
                else
                {
                    printf("Tree Empty\n");
                }

                break;


            default: // Invalid menu choice

                printf("Invalid Choice\n");
        }

        printf("\nWant to continue? Press [yY | nN]: ");
        scanf(" %c", &option); // Read continue option

    }while(option == 'y' || option == 'Y'); // Repeat until user exits

    return 0;  // End of program
}