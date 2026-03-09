#include "hash.h"
int save_db(hash_t *arr, char *file)
{

    FILE *fd = fopen(file, "w"); // Open the file for writing, and handle failure case if the file cannot be opened
    if (fd == NULL)
    {
        printf("Error opening file! \n");
        return FAILURE;
    }

    for (int i = 0; i < 27; i++)
    {
        if (arr[i].link == NULL)
        {
            continue;
        }
        fprintf(fd, "#%d;", i);
        main_t *temp = arr[i].link;
        while (temp) // Traverse the linked list at index 'i' in the hash table to write the word and its count to the file, and then traverse the sublink to write the file information for that word to the file, and handle the case where there are multiple words at the same index in the hash table
        {
            fprintf(fd, "%s;%d;", temp->str, temp->count);
            sub_t *sub_temp = temp->sublink;
            while (sub_temp) // Traverse the sublink to write the file information for the word to the file, and handle the case where there are multiple files for the same word
            {
                fprintf(fd, "%s;%d;", sub_temp->file, sub_temp->w_count);
                sub_temp = sub_temp->sub_link;
            }
            //   fprintf(fd, "#\n");
            temp = temp->mainlink;
        }
        fprintf(fd, "#\n");
    }
    fclose(fd);
    printf("DATABASE saved successfully! \n\n"); // Print a success message after the database has been saved successfully
    return SUCCESS;
}
