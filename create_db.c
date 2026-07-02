#include<stdio.h>
#include"header.h"
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

int create_db(file_list**head,main_node *hashtable[])
{
    //opening file in read mode
    file_list *temp=*head;
    while(temp!=NULL)
    {
        FILE *fp;
        printf("%s\n", temp->filename);
        fp=fopen(temp->filename,"r");
       if(fp==NULL)
       {
            printf("File opening Failied!!\n");
            return FAILURE;
       }
       
       char buffer[20];
       // Read each word from the file
       //while (fscanf(fp,"%s",buffer)!=1)
       while (fscanf(fp,"%s",buffer)==1)
       {
        printf("%s\n", buffer);    
        int index=tolower(buffer[0])-'a';

            if(index<0 || index>25)
            {
                index=26;
            }

        // Traverse main nodes
        main_node *mtemp = hashtable[index];

            while (mtemp != NULL)
            {
                // Word found
                if (strcmp(mtemp->word, buffer) == 0)
                {
                    break;
                }

                mtemp = mtemp->main_link;
            }
     // word exists
            if (mtemp != NULL)
            {
                sub_node *stemp = mtemp->sub_link;

                while (stemp != NULL)
                {
                    // File already exists
                    if (strcmp(stemp->filename, temp->filename) == 0)
                    {
                        stemp->wordcount++;
                        break;
                    }

                    stemp = stemp->sub_link;
                }
            
                // File not present
                if (stemp == NULL)
                {
                    sub_node *new_sub = malloc(sizeof(sub_node));

                    strcpy(new_sub->filename, temp->filename);
                    new_sub->wordcount = 1;
                    new_sub->sub_link = mtemp->sub_link;

                    mtemp->sub_link = new_sub;

                    mtemp->file_count++;
                }
            }
            // creating new node
            else
            {
                // Create main node
                main_node *new_main = malloc(sizeof(main_node));

                strcpy(new_main->word, buffer);
                new_main->file_count = 1;
                new_main->main_link = NULL;

                // Create sub node
                sub_node *new_sub = malloc(sizeof(sub_node));

                strcpy(new_sub->filename, temp->filename);
                new_sub->wordcount = 1;
                new_sub->sub_link = NULL;

                new_main->sub_link = new_sub;

                // Insert into hash table
                if (hashtable[index] == NULL)
                {
                    hashtable[index] = new_main;
                }
                else
                {
                    new_main->main_link = hashtable[index];
                    hashtable[index] = new_main;
                }
            }
        }
          fclose(fp);

        temp=temp->link;
    }

    return SUCCESS;

}