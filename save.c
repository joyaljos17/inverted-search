#include<stdio.h>
#include"header.h"
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

void save_database(main_node *hashtable[])
{
    char filename[50];
    char choice;

    FILE *check_fp;
    FILE *fp;

    while(1)
    {
        printf("Enter backup file name : ");
        scanf("%s", filename);

        int len = strlen(filename);

        // validate .txt extension
        if(len <= 4 || strcmp(&filename[len - 4], ".txt") != 0)
        {
            printf("Invalid file! Enter filename with .txt extension\n");
            continue;
        }

        // check whether file already exists
        check_fp = fopen(filename, "r");

        if(check_fp != NULL)
        {
            fclose(check_fp);

            printf("File already exists!\n");
            printf("Do you want to overwrite? (y/n) : ");
            scanf(" %c", &choice);

            if(choice == 'y' || choice == 'Y')
            {
                break;
            }
            else
            {
                continue;
            }
        }
        else
        {
            break;
        }
    }

    fp = fopen(filename, "w");

    if(fp == NULL)
    {
        printf("Error opening file\n");
        return;
    }

    for(int i = 0; i < 27; i++)
    {
        main_node *mtemp = hashtable[i];

        while(mtemp != NULL)
        {
            // print main node details once
            fprintf(fp,
                    "#%d;%s;%d;",
                    i,
                    mtemp->word,
                    mtemp->file_count);

            sub_node *stemp = mtemp->sub_link;

            // print all subnodes in same line
            while(stemp != NULL)
            {
                fprintf(fp,
                        "%s;%d;",
                        stemp->filename,
                        stemp->wordcount);

                stemp = stemp->sub_link;
            }

            fprintf(fp, "#\n");

            mtemp = mtemp->main_link;
        }
    }

    fclose(fp);

    printf("Database saved successfully into %s\n", filename);
}