#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "file.h"

//Update database
int Update_Database(hash_t HT[], list **head)
{
    printf("Enter The Database FileName : ");
    char DatabaseFile[50];
    //Taking the Datbase file
    scanf("%s", DatabaseFile);
    //validating for .txt or not
    if (strstr(DatabaseFile, ".txt") == NULL)
    {
        printf("INFO : %s Is not .txt File\n", DatabaseFile);
        return FAILURE;
    }
    FILE *fptr = fopen(DatabaseFile, "r");
    if (fptr == NULL)
    {
        printf("INFO : %s is no such File In Directory\n", DatabaseFile);
        return FAILURE;
    }
    fseek(fptr, 0, SEEK_END);
    //validating the database file for empty file or not
    if (!ftell(fptr))
    {
        printf("INFO : %s a Empty File\n", DatabaseFile);
        return FAILURE;
    }
    fseek(fptr, 0, SEEK_SET);
    char f_char = fgetc(fptr);
    fseek(fptr, -2, SEEK_END);
    char l_char = fgetc(fptr);
    //validating by verifying the first character and the last of the file is # or not
    if (f_char != '#' || l_char != '#')
    {
        printf("INFO : %s Is not a Database File\n", DatabaseFile);
        return FAILURE;
    }
    rewind(fptr);
    int index, file_count = 0;
    char word[100];
    //Storing Back the data back to the hash table
    while (fscanf(fptr,"%*c%d;%[^;];%d;", &index, word, &file_count) == 3)
    {
        Main_node *new_m_node = create_Main_node(word);
        new_m_node->file_count = file_count;
        //Creating an array to store the links of the sub nodes
        sub_node *s_node[file_count];
        for (int i = 0; i < file_count; i++)
        {
            char filename[50];
            int word_count;
            fscanf(fptr,"%d;%[^;];", &word_count, filename);
            s_node[i] = create_sub_node(filename);
            s_node[i]->word_count = word_count;
            //removing the file for which the database is already created if it passed again
            delete_file(filename, head);
        }
        //neglecting the last characters of the file(#,;)
        char buffer[2];
        fscanf(fptr,"%*c%c",&buffer[0]);
        //Linking all the subnodes to their link parts 
        if (file_count == 1)
        {
            new_m_node->link = s_node[0];
        }
        else
        {
            for (int i = 1; i < file_count; i++)
            {
                s_node[i - 1]->link = s_node[i];
            }
            new_m_node->link = s_node[0];
        }

        if (HT[index].link == NULL)
        {
            HT[index].link = new_m_node;
        }
        else
        {
            new_m_node->next = HT[index].link;
            HT[index].link = new_m_node;
        }
    }
    fclose(fptr);
}