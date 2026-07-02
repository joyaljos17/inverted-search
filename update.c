#include<stdio.h>
#include"header.h"
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

int update_database(main_node *hashtable[])
{
    char filename[50];

    printf("Enter backup file name : ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "r");

    if(fp == NULL)
    {
        printf("File not found\n");
        return FAILURE;
    }

    while(1)
    {
        int index, file_count;
        char word[50];

        // read main node data
        if(fscanf(fp," #%d;%[^;];%d;",&index, word, &file_count) != 3)
        {
            break;
        }

        main_node *mnew = malloc(sizeof(main_node));

        if(mnew == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        strcpy(mnew->word, word);
        mnew->file_count = file_count;
        mnew->main_link = NULL;
        mnew->sub_link = NULL;

        sub_node *last = NULL;

        while(1)
        {
            char ch;

            fscanf(fp, "%c", &ch);

            // end marker
            if(ch == '#')
            {
                break;
            }

            // go one step back
            fseek(fp, -1, SEEK_CUR);

            char fname[50];
            int wcount;

            fscanf(fp, "%[^;];%d;",fname, &wcount);

            sub_node *snew = malloc(sizeof(sub_node));

            if(snew == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            strcpy(snew->filename, fname);
            snew->wordcount = wcount;
            snew->sub_link = NULL;

            if(mnew->sub_link == NULL)
            {
                mnew->sub_link = snew;
            }
            else
            {
                last->sub_link = snew;
            }

            last = snew;
        }

        // insert into hash table
        if(hashtable[index] == NULL)
        {
            hashtable[index] = mnew;
        }
        else
        {
            main_node *temp = hashtable[index];

            while(temp->main_link != NULL)
            {
                temp = temp->main_link;
            }

            temp->main_link = mnew;
        }
    }

    fclose(fp);

    return SUCCESS;
}