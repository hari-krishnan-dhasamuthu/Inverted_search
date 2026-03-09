#ifndef HASH_H
#define HASH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>

#define SUCCESS 0
#define FAILURE -1
#define LIST_EMPTY -2
#define DATA_NOT_FOUND -3
typedef struct sub
{
    char *file;
    int w_count;
    struct sub *sub_link;
} sub_t;
typedef struct main
{
    char *str;
    int count;
    struct sub *sublink;
    struct main *mainlink;
} main_t;
typedef struct node
{
    int index;
    main_t *link;
} hash_t;
typedef struct file
{
    char str[50];
    struct file *link;
} node_t;
int inputvalidation(int argc, char *argv[], node_t **head);
int create_db(hash_t *arr, node_t *head);
int display_db(hash_t *arr);
int update_db(hash_t *arr, node_t *head);
int validation(hash_t *arr, char *name, char *filename, int i);
int openfile(hash_t *arr, char *filename);
int search_db(hash_t *arr, char *word);
int save_db(hash_t *arr, char *file);
int update_db(hash_t *arr, node_t *head);
#endif