#include "hash.h"
int search_db(hash_t *arr, char *word)
{
    int c;
    if (word[0] >= 'a' && word[0] <= 'z') // Calculate the index in the hash table for the first character of the word, and handle cases where the first character is not an alphabetic character
    {
        c = (word[0] - 'a') % 26;
    }
    else if (word[0] >= 'A' && word[0] <= 'Z') // Calculate the index in the hash table for the first character of the word, and handle cases where the first character is not an alphabetic character
    {
        c = (word[0] - 'A') % 26;
    }
    else
    {
        c = 26; // If the first character of the word is not an alphabetic character, assign it to a separate index (26) in the hash table
    }
    if (arr[c].link == 0)
    {
        return DATA_NOT_FOUND; // If the index in the hash table is empty, return a value indicating that the word was not found in the database
    }
    int flag = 1;
    main_t *temp = arr[c].link;
    while (temp)
    {
        if (strcmp(temp->str, word) == 0)
        {
            flag = 0;
            printf("%s is present in %d file(s):\n", temp->str, temp->count); // If the word is found in the database, display the word and the number of files it is present in, and then traverse the sublink to display the file information for that word

            sub_t *temp1 = temp->sublink;

            while (temp1) // Traverse the sublink to display the file information for the word, and handle the case where there are multiple files for the same word
            {
                printf("In File: %s  %d times(s)\n", temp1->file, temp1->w_count);
                temp1 = temp1->sub_link;
            }
            return SUCCESS;
        }
        temp = temp->mainlink;
    }
    if (flag == 1)
    {
        return DATA_NOT_FOUND; // If the word is not found in the database after traversing the linked list at the index in the hash table, return a value indicating that the word was not found in the database
    }
}