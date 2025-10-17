#include<stdlib.h>
#include"file.h"

//Deallocating the main nodes and subnodes for which the memory is dynamically allocated
void Exit(hash_t HT[])
{
    for (int i = 0; i < 27; i++)
    {
        Main_node *m_temp = HT[i].link;
        while (m_temp != NULL)
        {
            sub_node *s_temp = m_temp->link;
            while (s_temp != NULL)
            {
                sub_node *s_del = s_temp;
                s_temp = s_temp->link;
                free(s_del);
            }

            Main_node *m_del = m_temp;
            m_temp = m_temp->next;
            free(m_del);
        }
        HT[i].link = NULL; 
    }
}
