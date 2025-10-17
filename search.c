#include <string.h>
#include <stdio.h>
#include "file.h"
#include <stddef.h>
#include <ctype.h>
#include "file.h"

/*
Output :
if It is Present
  Word is present in 2 files
  in file1.txt word is present 2 times
  IN file2.txt word is present 3 times
if Not Present
    The Word is not Present
*/

// search for the word in the database
int Search(hash_t HT[])
{
  char *word;
  printf("Enter the word To search : ");
  // Taking user input for the word to search
  scanf("%s", word);
  int key;
  // Genearting the indexes based on the word entered
  if ((word[0] >= 'a' && word[0] <= 'z') || (word[0] >= 'A' && word[0] <= 'Z'))
    key = tolower(word[0]) - 'a';
  else
    key = 26;
  if (HT[key].link == NULL)
    return 1;
  Main_node *m_temp = HT[key].link;
  // searching  for the word in the hash table
  while (m_temp != NULL)
  {
    // if word is in the hash table Displaying where it is present
    if (strcmp(word, m_temp->word) == 0)
    {
      printf("INFO : The Word \'%s\' is Present in %d File(s)\n", m_temp->word, m_temp->file_count);
      sub_node *s_temp = m_temp->link;
      while (s_temp != NULL)
      {
        printf(">In %s The Word \'%s\' is Present %d Time(s)<\n", s_temp->filename, m_temp->word, s_temp->word_count);
        s_temp = s_temp->link;
      }
      return SUCCESS;
    }
    m_temp = m_temp->next;
  }
  printf("INFO : The Word %s Is Not Present the Database\n", word);
  return 1;
}