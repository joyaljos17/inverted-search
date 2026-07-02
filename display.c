#include<stdio.h>
#include"header.h"

void display_database(main_node *hashtable[])
{
    printf("%-10s %-15s %-15s %-15s %-10s\n","Index","Word","Filecount","Filename","Wordcount");
    printf("--------------------------------------------------------------------\n");

    for(int i = 0; i < 27; i++)
    {
        main_node *mtemp = hashtable[i];

        while(mtemp != NULL)
        {
            sub_node *stemp = mtemp->sub_link;

            // First subnode with mainnode data
            if(stemp != NULL)
            {
                printf("%-10d %-15s %-15d %-15s %-10d\n",i,mtemp->word,mtemp->file_count,stemp->filename,stemp->wordcount);
                stemp = stemp->sub_link;
            }

            //subnodes
            while(stemp != NULL)
            {
                printf("%-10s %-15s %-15s %-15s %-10d\n","","","",stemp->filename,stemp->wordcount);
                stemp = stemp->sub_link;
            }

            mtemp = mtemp->main_link;
        }
    }
}