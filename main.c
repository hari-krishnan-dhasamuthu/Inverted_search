#include "hash.h"
/*
NAME                : Harikrishnan D

START DATE          : 23-02-2026

END DATE            : 01-03-2026

PROJECT DESCRIPTION : Inverted Search

FILES PRESENT       : main.c
                      create_db.c
                      update_db.c
                      search_db.c
                      display_db.c
                      save_db.c

Problem Statement   :

---> Searching for a specific word across multiple text files manually is time-consuming and inefficient.
---> There is a need for an application that can index words from multiple files and allow fast searching and retrieval of information such as file names and word frequency.

---> The Inverted Search project solves this problem by using a hash table–based inverted index, enabling efficient storage, search, and display of words across files.

Objectives          :

---> To develop an application that performs inverted search on multiple text files.

---> To efficiently store and manage words using a hash table.

---> To maintain the list of files in which each word appears.

---> To calculate and store the frequency of each word per file.

---> To provide a menu-driven interface for user interaction.

---> To display the indexed data in a neat and readable format.


Requirement Details             :

---> User will provide multiple text file names as command-line arguments while executing the program.

---> Application will validate the input files to ensure they exist and are readable.

---> Application will read each file word by word.

---> Application will ignore case sensitivity and special characters while processing words.

---> Application will store words in a hash table based on the first character of the word.

---> For each unique word:

        ---> Application will maintain the number of files in which the word appears.

        ---> Application will maintain the count of occurrences of the word in each file.

---> Application will provide the following menu options:

        ---> Create database

        ---> Display database

        ---> Search a word

        ---> Update database from backup file

        ---> Save database to a file

        ---> Exit

---> When the user selects the Display Database option, the application will display:

        ---> Hash table index

        ---> Word

        ---> Number of files containing the word

        ---> File names and word count per file

---> Application will display the output in a structured and user-friendly format on the terminal.

Sample Input/Output   :
2
[7]  [Hari] 2 file/s:File:file.txt 1 timesFile:file1.txt 1 times[hari] 1 file/s:File:file.txt 2 times
[18]  [siva] 1 file/s:File:file1.txt 1 times
[25]  [z] 1 file/s:File:file.txt 1 times
[26]  [&] 1 file/s:File:file.txt 1 times[|] 1 file/s:File:file.txt 1 times

*/
int main(int argc, char *argv[])
{
    if (argc < 2) // Check if at least one file name is provided as a command-line argument
    {
        printf("Please provide the file name as a command line argument.\n");
        return FAILURE;
    }
    node_t *head = NULL;
    inputvalidation(argc, argv, &head); // Validate the input files and create a linked list of file names
    hash_t arr[27];
    for (int i = 0; i < 27; i++) // Initialize the hash table array
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }
    int choice;
    int flag = 0;
    int flag1 = 0;
    while (1)
    {
        printf("Select your choice among following options:\n");
        printf("1. Create DATABASE\n");
        printf("2. Display Database\n");
        printf("3. Update DATABASE\n");
        printf("4. Search\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");
        printf("Enter your choice:\n");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            if (flag == 0) // Check if the database has already been created to prevent duplicate creation
            {
                create_db(arr, head); // Create the database by reading the files and populating the hash table
                flag = 1;
            }
            else
            {
                printf("\nDatabase already created\n\n");
            }
            break;
        case 2:
            display_db(arr); // Display the contents of the database in a structured format
            break;
        case 3:
            if (flag == 1 || flag1 == 1) //  Check if the database has been created or updated before allowing updates to prevent errors
            {
                printf("\nDatabase already created\n\n");
            }
            else
            {
                if (update_db(arr, head) == FAILURE) // Update the database by reading from a backup file and populating the hash table, handle failure case
                {
                    printf("Error updating database\n");
                    return FAILURE;
                }
                flag1 = 1;
            }
            break;
        case 4:
            printf("Enter the word you want search: ");
            char arr3[100];
            scanf(" %s", arr3);
            if (search_db(arr, arr3) == DATA_NOT_FOUND) // Search for the specified word in the database and handle the case where the word is not found
            {
                printf("\n%s is not present in the database\n\n", arr3);
            }
            break;
        case 5:
            char arr4[100];
            printf("Enter the file name to save data:");
            scanf("%s", arr4);
            save_db(arr, arr4); // Save the current state of the database to a specified file, allowing for future retrieval and updates
            break;
        case 6:
            printf("Exiting...\n"); // Exit the program gracefully, ensuring that any necessary cleanup is performed before termination
            exit(0);
            break;

        default:
            break;
        }
    }
}