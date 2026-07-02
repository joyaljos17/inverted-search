#include"header.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int validation(int argc,char *argv[],file_list **head)
{
    // int flag=0;

    // if(argc<2)
    // {
    //     printf("Invalid number of arguments\n");
    //     return FAILURE;
    // }

    for(int i=1;i<argc;i++)
    {
        char *list=argv[i];

        char *ptr =strchr(list,'.');

        if(ptr==NULL ||strcmp(ptr,".txt")!=0)
        {
            printf("Invalid file name\n");
            continue;
        }

        FILE *fp;
        fp=fopen(list,"r");
        if(fp==NULL)
        {
            printf("File not opened\n");
            continue;;
        }
        
        fseek(fp,0,SEEK_END);

           if(ftell(fp)==0)
           {
            printf("The file is empty\n");
            fclose(fp);
            continue;
           }

        fclose(fp);
        insert_filelist(head,list);
        // flag=1;
    }
//    if(flag==0)
//    {
//         return FAILURE;
//    }
  
    return SUCCESS;

  
}
int insert_filelist(file_list**head,char *list)
{
    file_list *new=malloc(sizeof(file_list));
    new->link=NULL;
    strcpy(new->filename,list);

    if(*head==NULL)
    {
        *head=new;
        return SUCCESS;
    }

    file_list*temp=*head;
    while (temp->link!=NULL)
    {
        temp=temp->link;

    }
    temp->link=new;
    return SUCCESS;
}

int print_list(file_list **head)
{
    file_list *temp=*head;
    if(temp==NULL)
    {
        printf("The list is empty\n");
    }
   else
    {
        while(temp!=NULL)
        {
            printf("%s->",temp->filename);
            temp=temp->link;
        }
        printf("NULL\n");
        
    }

}