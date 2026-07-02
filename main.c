#include "header.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    file_list *head = NULL;
    main_node *hashtable[27] = {NULL};

    int db_created = 0;
    int db_updated = 0;

    if(validation(argc, argv, &head) == FAILURE)
    {
        return FAILURE;
    }

    printf("File name added\n");
    print_list(&head);

    while(1)
    {
        int option;

        printf("\n1.Create Database\n");
        printf("2.Display\n");
        printf("3.Search\n");
        printf("4.Save\n");
        printf("5.Update\n");
        printf("6.Exit\n");

        printf("Enter your choice : ");
        scanf("%d", &option);

        switch(option)
        {
            case 1:
            {
                // only a.out passed
                if(argc == 1)
                {
                    printf("No files passed\n");
                    printf("Create database not possible\n");
                    break;
                }
                // first time create
                if(db_created == 0 && db_updated == 0)
                {
                    if(create_db(&head, hashtable) == SUCCESS)
                    {
                        printf("Database created successfully\n");
                        db_created = 1;
                    }
                    else
                    {
                        printf("Database creation failed\n");
                    }
                }

                // after update allow adding new files
                else if(db_updated == 1)
                {
                    if(create_db(&head, hashtable) == SUCCESS)
                    {
                        printf("New files added to database successfully\n");
                        db_created = 1;
                    }
                    else
                    {
                        printf("No new files added\n");
                    }
                }

                else
                {
                    printf("Database already created\n");
                }

                break;
            }

            case 2:
            {
                if(db_created || db_updated)
                {
                    display_database(hashtable);
                }
                else
                {
                    printf("Create or Update database first\n");
                }

                break;
            }

            case 3:
            {
                if(db_created || db_updated)
                {
                    search_database(hashtable);
                }
                else
                {
                    printf("Create or Update database first\n");
                }

                break;
            }

            case 4:
            {
                if(db_created || db_updated)
                {
                    save_database(hashtable);
                }
                else
                {
                    printf("Create or Update database first\n");
                }

                break;
            }

            case 5:
            {
                if(db_created == 0 && db_updated == 0)
                {
                    if(update_database(hashtable) == SUCCESS)
                    {
                        printf("Database updated successfully\n");
                        db_updated = 1;
                    }
                    else
                    {
                        printf("Database update failed\n");
                    }
                }
                else
                {
                    printf("Update can be done only once initially\n");
                    printf("After update, use Create Database to add new files\n");
                }

                break;
            }

            case 6:
            {
                return SUCCESS;
            }

            default:
            {
                printf("Enter proper choice\n");
            }
        }
    }
}