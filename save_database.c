#include <stdio.h>
#include "file.h"
#include <string.h>

//Save Datbase Function 
int Save_Database(hash_t HT[])
{
    char filename[50];
    printf("ENTER FILENAME : ");
    //Taking user input or database file name
    scanf("%s",filename);
    //validating the file 
    if (strstr(filename, ".txt") == NULL)
    {
        printf("INFO : %s IS NOT A .txt FILE TO STORE DATA\n",filename);
        return FAILURE;
    }
    FILE *fptr = fopen(filename, "w");
    if(fptr==NULL)
    {
        printf("INFO : FAILED TO OPEN THE FILE\n");
        return FAILURE;
    }
    //saving the Hash table data into the database file
    for (int i = 0; i < 27; i++)
    {
        if (HT[i].link == NULL)
            continue;
        
        Main_node *m_temp=HT[i].link;
        while(m_temp!=NULL)
        {
            fprintf(fptr,"#%d;",i);
            fprintf(fptr,"%s;%d;",m_temp->word,m_temp->file_count);
            sub_node *s_temp=m_temp->link;
            while(s_temp!=NULL)
            {
                fprintf(fptr,"%d;%s;",s_temp->word_count,s_temp->filename);
                if(s_temp->link==NULL)
                    fprintf(fptr,"#\n");
                s_temp=s_temp->link;
            }
            m_temp=m_temp->next;
        }
    }
    fclose(fptr);
    return SUCCESS;
}