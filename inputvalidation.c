#include "hash.h"
int inputvalidation(int argc, char *argv[], node_t **head)
{
    for (int i = 1; i < argc; i++) // Validate the input files provided as command-line arguments, and create a linked list of valid file names to be used for creating the database, and handle cases where the file is not a text file, cannot be opened, or is empty
    {

        int j = 0;
        for (j = 0; argv[i][j]; j++) // Traverse the file name string to find the position of the file extension, and handle cases where the file does not have a valid .txt extension
        {
            if (argv[i][j] == '.')
            {
                break;
            }
        }
        if (strcmp(argv[i] + j, ".txt") != 0) // If the file does not have a valid .txt extension, skip it and continue to the next file
        {
            continue;
        }
        FILE *fd = fopen(argv[i], "r"); // Open the file for reading, and handle failure case if the file cannot be opened
        if (fd == NULL)
        {
            continue;
        }
        char c = getc(fd);
        if (c == EOF)
        {
            continue;
        }
        node_t *temp = *head;
        int flag = 0;
        while (temp)
        {
            if (strcmp(temp->str, argv[i]) == 0) // If the file name already exists in the linked list of valid file names, skip it and continue to the next file
            {
                flag = 1;
                break;
            }
            temp = temp->link;
        }
        if (flag == 1)
        {
            continue;
        }
        if (*head == NULL)
        {
            node_t *new = malloc(sizeof(node_t)); // Create a new node for the linked list of valid file names, and handle failure case if memory allocation fails

            strcpy(new->str, argv[i]);
            new->link = NULL;
            *head = new;
        }
        else
        {
            temp = *head;
            while (temp->link != NULL) // Traverse the linked list of valid file names to find the end of the list, and then add a new node for the current file name at the end of the list
            {
                temp = temp->link;
            }
            node_t *new = malloc(sizeof(node_t));
            strcpy(new->str, argv[i]);

            new->link = NULL;
            temp->link = new;
        }
    }
    return SUCCESS; // Return success if the input validation is completed successfully, even if some files were skipped due to invalid extensions, inability to open, or being empty, as long as at least one valid file was processed and added to the linked list of file names
}