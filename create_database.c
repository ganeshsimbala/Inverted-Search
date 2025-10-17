#include "file.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stddef.h>

//Creating Data base
int create_DataBase(list *head, hash_t HT[])
{
    //Validating that is there any files to proceed
    //if there is no file just return
    if (head == NULL)
    {
        printf("List is Empty\n");
        return FAILURE;
    }
    //else continue with creating the database
    while (head != NULL)
    {
        //Opening the file in read mode , to read words one by one
        FILE *fptr = fopen(head->filename, "r");
        char word[100];

        while (fscanf(fptr, "%s", word) == 1)
        {
            int index;
            //Generating indexes based on their first charcter
            if ((word[0] >= 'a' && word[0] <= 'z') || (word[0] >= 'A' && word[0] <= 'Z'))
                index = tolower(word[0]) - 'a';
            else
                index = 26;
            //Calling create node functions to ceate main and sub node for the word
            Main_node *new_M_node = create_Main_node(word);
            sub_node *new_s_node = create_sub_node(head->filename);

            //If the index is NULL just insert the main node at that node
            if (HT[index].link == NULL)
            {
                new_M_node->link = new_s_node;
                HT[index].link = new_M_node;
            }
            //If there's a node already present INsert the main node at last
            else
            {
                int flag = 0;
                Main_node *m_temp = HT[index].link, *m_prev = HT[index].link;
                //Verifying that Not to store the word Multiple times
                while (m_temp != NULL)
                {
                    if (strcmp(word, m_temp->word) == 0)
                    {
                        flag = 1;
                        break;
                    }
                    m_prev = m_temp;
                    m_temp = m_temp->next;
                }
                //If Word is already Present 
                if (flag)
                {
                    sub_node *s_temp = m_temp->link, *s_prev = m_temp->link;
                    int flag = 0;
                    //Check for The word is Within the same file or not
                    while (s_temp != NULL)
                    {
                        if (strcmp(s_temp->filename, head->filename) == 0)
                        {
                            flag = 1;
                            break;
                        }
                        s_prev = s_temp;
                        s_temp = s_temp->link;
                    }
                    //If the word is present in same file INcrease Word count
                    if (flag)
                        (s_temp->word_count)++;
                    //If Word id not in the same file CReate a sub node with current file name
                    else
                    {
                        new_s_node->link = s_prev->link;
                        s_prev->link = new_s_node;
                        (m_temp->file_count)++;
                    }
                }
                // If word is not present in the Hash table Just INsert the word into the Hash Table
                else
                {
                    new_M_node->next = m_prev->next;
                    m_prev->next = new_M_node;
                    new_M_node->link = new_s_node;
                }
            }
        }
        //Closing the file pointer
        fclose(fptr);
        printf("INFO : SUCCESSFUL CREATION OF DATABASE FOR %s FILE\n", head->filename);
        //Moving to the next file
        head = head->link;
    }
    return SUCCESS;
}