#include "file.h"
#include <stdio.h>
#include <stddef.h>
int display_Database(hash_t HT[])
{
    printf("-----------------------------------------------------------------------------------------------------\n");
    printf("| %-10s | %-15s | %-10s | %-10s | %-10s |\n", "INDEX", "WORD", "FILE COUNT", "FILE NAME", "WORD COUNT");
    printf("-----------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < 27; i++)
    {
        //Skipping through the indexes which are not containing any word
        if (HT[i].link == NULL)
            continue;
        else
        {
            //If The index contains words,traversing until the last word present in that index
            Main_node *m_temp = HT[i].link;

            while (m_temp != NULL)
            {
                printf("| %-10d | %-15s| %-13d|", i, m_temp->word, m_temp->file_count);
                sub_node *s_temp = m_temp->link;
                //To traverese where and the word is present at
                while (s_temp != NULL)
                {
                    printf("%12s |%10d |", s_temp->filename, s_temp->word_count);
                    s_temp = s_temp->link;
                }
                printf("\n");
                //Moving to next address
                m_temp = m_temp->next;
            }
        }
    }
    printf("-----------------------------------------------------------------------------------------------------\n");
    return SUCCESS;
}