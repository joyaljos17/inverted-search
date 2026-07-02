#ifndef HEADER_H
#define HEADER_H

#define FAILURE 0
#define SUCCESS 1

// linked list used to store the file names
typedef struct file_list
{
    char filename[20];
    struct file_list *link;

} file_list;


// sub node for storing the file name
typedef struct sub_node
{
    char filename[20];
    int wordcount;
    struct sub_node *sub_link;

} sub_node;


// main node
typedef struct main_node
{
    char word[20];              // store the word
    int file_count;

    sub_node *sub_link;

    struct main_node *main_link;

} main_node;



// Function declarations
int validation(int argc, char *argv[], file_list **head);

int insert_filelist(file_list **head, char *list);

int print_list(file_list **head);

int create_db(file_list **head, main_node *hashtable[]);

void display_database(main_node *hashtable[]);
void search_database(main_node *hashtable[]);
void save_database(main_node *hashtable[]);
int update_database(main_node *hashtable[]);

#endif