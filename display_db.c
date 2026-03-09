#include "hash.h"
int display_db(hash_t *arr)
{
    int flag = 0;
    for (int i = 0; i < 27; i++) // Traverse the hash table array to display the contents of the database in a structured format, and handle the case where the database is empty
    {
        if (arr[i].link != NULL) //  If the index in the hash table is not empty, traverse the linked list at that index to display the word and its count, and then traverse the sublink to display the file information for that word
        {
            flag = 1;
            main_t *temp = arr[i].link;
            int n = 0;

            while (temp) // Traverse the linked list at index 'i' to display the word and its count, and then traverse the sublink to display the file information for that word, and handle the case where there are multiple words at the same index in the hash table
            {
                if (n == 0)
                {
                    printf("[%d]  [%s] %d ", i, temp->str, temp->count);
                    n = 1;
                }
                else
                {
                    printf("[%s] %d ", temp->str, temp->count); // If there are multiple words at the same index in the hash table, display them in the same line with their counts
                }

                sub_t *temp1 = temp->sublink;
                printf("file/s:");
                while (temp1) // Traverse the sublink to display the file information for the word, and handle the case where there are multiple files for the same word
                {
                    printf("File:%s %d times", temp1->file, temp1->w_count);
                    temp1 = temp1->sub_link;
                }
                temp = temp->mainlink;
            }
        }
        else
        {
            continue; // If the index in the hash table is empty, continue to the next index without displaying anything
        }
        printf("\n");
    }
    if (flag == 0)
    {
        printf("Database is empty\n"); // If the database is empty, display a message indicating that there are no entries in the database
    }
    return SUCCESS;
}