#include "hash.h"
int validation(hash_t *arr, char *name, char *filename, int i)
{
    main_t *temp = arr[i].link; // Traverse the linked list at the index 'i' in the hash table to check if the word already exists, and if so, update the count and file information accordingly
    while (temp)
    {
        if (strcmp(temp->str, name) == 0) // If the word already exists in the database, update the count and file information
        {
            sub_t *temp1 = temp->sublink;
            while (temp1)
            {
                if (strcmp(temp1->file, filename) == 0) // If the file already exists in the sublink, update the word count for that file
                {
                    temp1->w_count++;
                    return 1;
                }
                temp1 = temp1->sub_link;
            }
            temp->count++;
            sub_t *new1 = malloc(sizeof(sub_t)); // If the file does not exist in the sublink, create a new sublink for that file and set the word count to 1
            if (new1 == NULL)
            {
                return FAILURE;
            }
            new1->file = malloc(sizeof(char) * 100); // Allocate memory for the file name in the new sublink, and handle failure case
            if (new1->file == NULL)
            {
                free(new1);
                return FAILURE;
            }
            strcpy(new1->file, filename); // Copy the file name to the new sublink, and set the word count to 1
            new1->w_count = 1;
            sub_t *temp2 = temp->sublink;
            if (temp2 == NULL)
            {
                temp->sublink = new1;
                return 1;
            }
            else
            {
                while (temp2->sub_link != NULL) // Traverse the sublink to find the end of the list and add the new sublink for the file at the end of the list
                {
                    temp2 = temp2->sub_link;
                }
                temp2->sub_link = new1;
                return 1;
            }
        }
        temp = temp->mainlink; // If the word does not exist in the linked list at index 'i', continue traversing the list until the end is reached
    }
    return 0;
}
int openfile(hash_t *arr, char *filename)
{
    FILE *fp = fopen(filename, "r"); // Open the file for reading, and handle failure case if the file cannot be opened
    if (fp == NULL)
    {
        return FAILURE;
    }
    char write[100];
    while (fscanf(fp, "%s", write) != EOF) // Read each word from the file, and for each word, determine the appropriate index in the hash table based on the first character of the word, and then call the validation function to update the database with the word and file information
    {
        int i;
        if (write[0] >= 'a' && write[0] <= 'z') // If the first character of the word is a lowercase letter, calculate the index in the hash table based on the ASCII value of the character, and handle non-alphabetic characters by assigning them to a separate index (26)
        {
            i = (write[0] - 'a') % 26;
        }
        else if (write[0] >= 'A' && write[0] <= 'Z') // If the first character of the word is an uppercase letter, calculate the index in the hash table based on the ASCII value of the character, and handle non-alphabetic characters by assigning them to a separate index (26)
        {
            i = (write[0] - 'A') % 26;
        }
        else
        {
            i = 26;
        }
        if (validation(arr, write, filename, i)) // Call the validation function to update the database with the word and file information, and if the function returns a non-zero value, continue to the next word without further processing
        {
            continue;
        }
        write[99] = '\0';
        if (arr[i].link == NULL)
        {
            main_t *new = malloc(sizeof(main_t)); // If the index in the hash table is empty, create a new main_t node for the word and initialize its fields, and then create a new sub_t node for the file information and link it to the main_t node
            if (new == NULL)
            {
                return FAILURE;
            }
            new->str = malloc(sizeof(char) * 100); // Allocate memory for the word in the new main_t node, and handle failure case
            if (new->str == NULL)
            {
                free(new);
                return FAILURE;
            }
            strcpy(new->str, write); // Copy the word to the new main_t node, and initialize the count and file information for the new node
            new->count = 1;
            new->sublink = NULL;
            new->mainlink = NULL;
            arr[i].link = new;
            sub_t *new1 = malloc(sizeof(sub_t)); // Create a new sub_t node for the file information, and handle failure case
            if (new1 == NULL)
            {
                free(new->str);
                free(new);
                return FAILURE;
            }
            new1->file = malloc(sizeof(char) * 100); // Allocate memory for the file name in the new sub_t node, and handle failure case
            if (new1 == NULL)
            {
                return FAILURE;
            }
            strcpy(new1->file, filename); // Copy the file name to the new sub_t node, and set the word count to 1
            new1->w_count = 1;
            new1->sub_link = NULL;
            new->sublink = new1;
        }
        else
        {
            main_t *new = malloc(sizeof(main_t));
            if (new == NULL)
            {
                return FAILURE;
            }
            new->count++;
            new->str = malloc(sizeof(char) * 100);
            if (new->str == NULL)
            {
                free(new);
                return FAILURE;
            }
            strcpy(new->str, write);
            new->count = 1;
            new->sublink = NULL;
            main_t *temp = arr[i].link;
            while (temp->mainlink != NULL) // If the index in the hash table is not empty, traverse the linked list at that index to find the end of the list, and then add a new main_t node for the word at the end of the list, and then create a new sub_t node for the file information and link it to the new main_t node
            {
                temp = temp->mainlink;
            }
            temp->mainlink = new;
            sub_t *new1 = malloc(sizeof(sub_t)); // Create a new sub_t node for the file information, and handle failure case
            if (new1 == NULL)
            {
                free(new->str);
                free(new);
                return FAILURE;
            }
            new1->file = malloc(sizeof(char) * 100);
            if (new1 == NULL)
            {
                return FAILURE;
            }
            strcpy(new1->file, filename);
            new1->w_count = 1;
            sub_t *temp1 = new->sublink;
            if (temp1 == NULL)
            {
                new->sublink = new1;
            }
            else
            {
                while (temp1->sub_link != NULL) // Traverse the sublink to find the end of the list and add the new sublink for the file at the end of the list
                {
                    temp1 = temp1->sub_link;
                }
                temp1->sub_link = new1;
            }
        }
    }
    fclose(fp);
}
int create_db(hash_t *arr, node_t *head)
{
    if (head == NULL)
    {

        return FAILURE;
    }
    while (head)
    {
        openfile(arr, head->str); // Open each file in the linked list of file names and populate the hash table with the word and file information, and handle failure case if any file cannot be opened
        head = head->link;
    }
    printf("DATABASE created successfully! \n\n"); // Print a success message after the database has been created successfully

    return SUCCESS;
}