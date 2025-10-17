#include "file.h"
#include <stdio.h>

Main_node M_node;
sub_node s_node;
int main(int argc, char *argv[])
{
    list *head = NULL;
    hash_t HT[27];
    //Validating the Input files
    if ((File_validation(argc, argv, &head)) == e_valid)
        printf("INFO : SUCCESSFULLY VALIDATED INPUT FILES AND STORED\n");
    else
    {
        printf("INFO : FAILED TO VALIDATE INPUT ARGUMENTS\n");
        printf("Pass Like : ./a.out <file.txt> ...\n");

        return 1;
    }
    //Loading default values into the Hashtable
    if (initializeHT(HT) == SUCCESS)
        printf("INFO : HASH TABLE CREATED SUCCESSFULLY\n");
    int create_flag = 1, update_flag = 1, create_update_flag = 0;
#if 1
    while (1)
    {
        int option;
        printf("Select Operation\n");
        printf(" 1.Create DataBase\n 2.Display DataBase\n 3.Search In DataBase\n 4.Update DataBase\n 5.Save DataBase\n 6.Exit\nEnter your Choice : ");
        scanf("%d", &option);
        switch (option)
        {
        case 1:
        //create Database
            if (create_flag == 1 || create_update_flag == 1)
            {
                create_DataBase(head, HT);
                create_flag = 0;
                create_update_flag = 2;
            }
            else
            {
                printf("INFO : Can't Perform Create Database,List Empty or Already Database Created\n");
            }
            break;
        case 2:
        //display database
            display_Database(HT);
            break;
        case 3:
        //search for the word in the database
            Search(HT);
            break;
        case 4:
        //Update database
            if (update_flag == 1 && create_update_flag == 0)
            {
                Update_Database(HT, &head);
                printf("Data Base Updated\n");
                update_flag = 0;
                create_update_flag = 1;
            }
            else
            {
                printf("INFO : Database is Up-to-Date\n");
            }
            break;
        case 5:
        //Save database
            Save_Database(HT);
            break;
        case 6:
        //Exit From Execution
            Exit(HT);
            return 0;
        default:
            printf("Invalid Option\n");
        }
    }
#endif
}