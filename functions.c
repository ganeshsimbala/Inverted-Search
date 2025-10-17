#include "file.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

//validatin the input files
status File_validation(int argc, char *argv[], list **head)
{
    //If no file is passed
    if (argc <= 1)
        return e_not_valid;
    else
    {
        int i = 1;

        while (argv[i] != NULL)
        {
            //Validating the file is a .txt file or not
            if (strstr(argv[i], ".txt") != NULL)
            {
                FILE *fptr = fopen(argv[i], "r");
                //Validating the file is empty file or not
                if (fptr != NULL)
                {
                    fseek(fptr, 0, SEEK_END);
                    if (ftell(fptr) != 0)
                    {
                        //Checking for Duplicates files Passed
                        if (isDuplicate(argv[i], *head) != DUPLICATE)
                        {
                            list *newnode = createNode(argv[i]);
                            if (newnode == NULL)
                                return e_not_valid;
                            if (*head == NULL)
                            {
                                *head = newnode;
                            }
                            else
                            {
                                list *temp = *head;
                                while (temp->link != NULL)
                                {
                                    temp = temp->link;
                                }
                                temp->link = newnode;
                            }
                            printf("INFO : FILE %s IS SUCCESSFULLY STORED INTO THE LIST\n", argv[i]);
                        }
                        else
                            printf("INFO : FILE %s IS A REPEATED FILE\n", argv[i]);
                    }
                    else

                        printf("INFO : FILE %s IS AN EMPTY FILE\n", argv[i]);

                    fclose(fptr);
                }
                else
                    printf("INFO : %s NO SUCH FILE IN THE DIRECTORY\n", argv[i]);
            }
            else
                printf("INFO : %s IS NOT A \'.txt\' FILE\n", argv[i]);

            i++;
        }
    }
    if (*head == NULL)
        return e_not_valid;
    else
        return e_valid;
}
//Function to Find the file is already present in the list or not
int isDuplicate(char *file, list *head)
{
    if (head == NULL)
        return NON_DUPLICATE;
    else
    {
        while (head != NULL)
        {
            if (strcmp(head->filename, file) == 0)
                return DUPLICATE;
            head = head->link;
        }
    }
    return NON_DUPLICATE;
}
//Function to create the files list
list *createNode(char *file)
{
    list *newnode = malloc(sizeof(list));
    if (newnode == NULL)
        return NULL;
    strcpy(newnode->filename, file);
    newnode->link = NULL;
    return newnode;
}
//Intializing the Hash tables with default values
int initializeHT(hash_t HT[])
{
    for (int i = 0; i < 27; i++)
    {
        HT[i].key = i;
        HT[i].link = NULL;
    }
    return SUCCESS;
}
//Print List function
void print_list(list *head)
{
    while (head != NULL)
    {
        printf("%s\n", head->filename);
        head = head->link;
    }
}
//Function to create main node
Main_node *create_Main_node(char *word)
{
    Main_node *newnode = malloc(sizeof(Main_node));
    if (newnode == NULL)
        return NULL;
    newnode->file_count = 1;
    strcpy(newnode->word, word);
    newnode->link = NULL;
    newnode->next = NULL;
    return newnode;
}
//FUnction to create sub node
sub_node *create_sub_node(char *filename)
{
    sub_node *newnode = malloc(sizeof(sub_node));
    if (newnode == NULL)
        return NULL;
    strcpy(newnode->filename, filename);
    newnode->link = NULL;
    newnode->word_count = 1;
    return newnode;
}
//Function to delete the file
void delete_file(char *filename, list **head)
{
    if (*head == NULL)
        return;
    if (strcmp(((*head)->filename), filename) == 0)
    {
        list *temp = (*head)->link;
        free((*head)->link);
        *head = temp;
        return;
    }
    list *temp = *head, *prev = NULL;
    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            prev->link = temp->link;
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->link;
    }
}