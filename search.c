#include<stdio.h>
#include"header.h"
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
void search_database(main_node *hashtable[])
{
    char word[20];
    printf("Enter the word to search: ");
    scanf("%s", word);

    int index = tolower(word[0]) - 'a';
    if (index < 0 || index > 25)
    {
        index = 26; 
    }

    main_node *mtemp = hashtable[index];
    while (mtemp != NULL)
    {
        if (strcmp(mtemp->word, word) == 0)
        {
            printf("Word found: %s\n", mtemp->word);
            printf("Index: %d\n", index);
            sub_node *stemp = mtemp->sub_link;
            while (stemp != NULL)
            {
                printf("File: %s, Count: %d\n", stemp->filename, stemp->wordcount);
                stemp = stemp->sub_link;
            }
            return;
        }
        mtemp = mtemp->main_link;
    }
    printf("Word not found in the database.\n");
}