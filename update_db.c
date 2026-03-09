#include "hash.h"

int update_db(hash_t *arr, node_t *head)
{

    char backup_file[100];
    printf("Enter backup file name: ");
    scanf("%s", backup_file);

    FILE *fp = fopen(backup_file, "r"); // Open the backup file for reading, and handle failure case if the file cannot be opened
    if (!fp)
    {
        perror("fopen"); // Print an error message if the file cannot be opened, and return a failure value
        return FAILURE;
    }

    char ch;

    // read until EOF
    while (fscanf(fp, " %c", &ch) == 1) // Traverse the backup file to read the contents and update the hash table accordingly, and handle the case where the file is not in the expected format
    {
        // printf("1\n");
        if (ch != '#')
            continue;
        // printf("2\n");

        int index;
        fscanf(fp, "%d;", &index);

        // read all words under this index
        while (1)
        {
            // printf("3\n");
            char word[100];
            int file_count;

            // try reading word;file_count;
            if (fscanf(fp, "%[^;];%d;", word, &file_count) != 2) // If the word and file count cannot be read in the expected format, break out of the loop to move on to the next index in the hash table
                break;

            // printf("4\n");

            main_t *m_new = malloc(sizeof(main_t));
            // printf("4.1\n");
            if (!m_new)
            {
                fclose(fp);
                return FAILURE;
            }
            word[99] = '\0';
            m_new->str = strdup(word);
            // printf("4.2\n");
            m_new->count = file_count;
            // printf("4.3\n");
            m_new->sublink = NULL;
            // printf("4.4\n");
            m_new->mainlink = NULL;
            // printf("4.5\n");

            // printf("5\n");

            sub_t *sub_tail = NULL;

            // printf("6\n");

            for (int i = 0; i < file_count; i++) // For each word read from the backup file, read the associated file information and create new main_t and sub_t nodes to update the hash table with the word and file information, and handle failure cases for memory allocation
            {
                // printf("7\n");
                char fname[100];
                int w_count;

                fscanf(fp, "%[^;];%d;", fname, &w_count);

                // remove from file list if present
                node_t *prev = NULL;
                node_t *temp = head;
                while (temp)
                {
                    // printf("8\n");
                    if (strcmp(temp->str, fname) == 0)
                    {
                        if (prev)
                            prev->link = temp->link;
                        else
                            head = temp->link;
                        free(temp);
                        break;
                    }
                    prev = temp;
                    temp = temp->link;
                }

                sub_t *s_new = malloc(sizeof(sub_t)); // Create a new sub_t node for the file information, and handle failure case for memory allocation
                // printf("9\n");
                if (!s_new)
                {
                    fclose(fp);
                    return FAILURE;
                }
                s_new->file = strdup(fname);
                s_new->w_count = w_count;
                s_new->sub_link = NULL;

                if (!m_new->sublink)
                    m_new->sublink = sub_tail = s_new;
                else
                {
                    sub_tail->sub_link = s_new;
                    sub_tail = s_new;
                }
            }

            // insert into hash table
            if (!arr[index].link) // If the index in the hash table is empty, insert the new main_t node for the word at that index, and if there are already nodes at that index, traverse the linked list to find the end of the list and add the new main_t node for the word at the end of the list
                arr[index].link = m_new;
            else
            {
                main_t *t = arr[index].link;
                while (t->mainlink)
                    t = t->mainlink;
                t->mainlink = m_new;
            }
            int c = fgetc(fp);

            if (c == '#' || c == EOF) // If the next character after reading the word and file information is a '#' or the end of the file is reached, break out of the loop to move on to the next index in the hash table
            {
                break;
            }

            ungetc(c, fp);
        }
    }

    fclose(fp);
    printf("Database updated successfully\n"); // Print a success message after the database has been updated successfully
    return SUCCESS;
}