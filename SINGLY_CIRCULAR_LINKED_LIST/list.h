#ifndef _LIST_CIRCULAR__H
#define _LIST_CIRCULAR__H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<assert.h>

typedef enum status
{
    SUCCESS     = 1,
    TRUE        = 1,
    FALSE       = 0,
    LIST_DATA_NOT_FOUND = 2,
    LIST_EMPTY = 3
}status_t;

typedef struct node node_t;
typedef node_t list_t;
typedef int len_t;
typedef int data_t;

struct node{
    int data;
    struct node* next;
};
node_t* create_list(void);

status_t insert_start(list_t* p_list , data_t new_data);
status_t insert_end(list_t* p_list , data_t new_data);
status_t insert_before(list_t* p_list , data_t existing_data , data_t new_data);
status_t insert_after(list_t* p_list , data_t existing_data , data_t new_data);

status_t get_start(list_t* p_list , data_t* p_start_data);
status_t get_end(list_t* p_list , data_t* p_end_data);

status_t pop_start(list_t* p_list , data_t* p_start_data);
status_t pop_end(list_t* p_list , data_t* p_end_data);
status_t remove_start(list_t* p_list);
status_t remove_end(list_t* p_list );
status_t remove_data(list_t* p_list,data_t r_data);

status_t find(list_t* p_list ,data_t f_data);
status_t is_list_empty(list_t* p_list);
len_t get_list_length(list_t* p_list);
void show(list_t* p_list , const char* msg);

status_t destroy_list(list_t** pp_list);

list_t* concat_list_version1(list_t* p_list_1 , list_t* p_list_2);
status_t concat_list_version2(list_t* p_list_1 , list_t** pp_list_2);
data_t* to_array(list_t* p_list ,len_t* p_array_length);
list_t* to_list(data_t* p_array , len_t array_len);
list_t* get_reversed_list(list_t* p_list);
list_t* merge_list(list_t* p_list1 , list_t* p_list2);
status_t inplace_reversal(list_t** pp_list);
static node_t* get_node(data_t new_data);
static void* xmalloc(size_t size);
static node_t* search_node(list_t* p_list , data_t s_data);

#endif