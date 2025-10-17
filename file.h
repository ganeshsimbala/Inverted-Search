#ifndef HEADER_H
#define HEADER_H
#define DUPLICATE -1
#define NON_DUPLICATE -2
#define SUCCESS 1
#define FAILURE 0


typedef enum validation
{
    e_valid,
    e_not_valid
} status;
typedef struct sub_node
{
    int word_count;
    char filename[50];
    struct sub_node *link;
} sub_node;
typedef struct Main_node
{
    int file_count;
    char word[100];
    sub_node *link;
    struct Main_node *next;
} Main_node;
typedef struct list
{
    char filename[50];
    struct list *link;
} list;
typedef struct hash_t
{
    int key;
    Main_node *link;
} hash_t;

int initializeHT(hash_t HT[]);
status File_validation(int argc, char *argv[], list **head);
int isDuplicate(char *file, list *head);
// creating Node for Linked Lists
list *createNode(char *file);
void print_list(list *head);
void delete_file(char *filename,list **head);

sub_node *create_sub_node(char *filename);
Main_node *create_Main_node(char *word);

int display_Database(hash_t HT[]);
int create_DataBase(list *head, hash_t HT[]);
int Save_Database(hash_t HT[]);
int Search(hash_t HT[]);
int Update_Database(hash_t HT[],list **head);
void Exit(hash_t HT[]);
#endif