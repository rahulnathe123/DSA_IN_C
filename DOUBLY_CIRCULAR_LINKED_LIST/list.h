#ifndef _DOUBLY_CIRCULAR_LIST__H
#define _DOUBLY_CIRCULAR_LIST__H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<assert.h>

typedef enum status{
    SUCCESS     = 1,
    TRUE        = 1,
    FALSE       = 0,
    LIST_DATA_NOT_FOUND = 2,
    LIST_EMPTY      = 3
}status_t;

typedef int data_t;
typedef int len_t;
typedef struct node node_t;
typedef node_t list_t;

struct node{
    int data;
    struct node* next;
    struct node* prev;
};

node_t* create_list(void);

status_t insert_start(list_t* p_list , data_t new_data);
status_t insert_end(list_t* p_list ,data_t new_data);
status_t insert_after(list_t* p_list , data_t existing_data ,data_t new_data);
status_t insert_before(list_t* p_list , data_t existing_data , data_t new_data);

status_t get_start(list_t* p_list ,data_t* p_start_data);
status_t get_end(list_t* p_list , data_t* p_end_data);
status_t pop_start(list_t* p_list ,data_t* p_start_data);
status_t pop_end(list_t* p_list ,data_t* p_end_data);
status_t remove_start(list_t* p_list );
status_t remove_end(list_t* p_list);
status_t remove_data(list_t* p_list , data_t r_data);

status_t find(list_t* p_list , data_t f_data);
status_t is_list_empty(list_t* p_list);
len_t get_list_length(list_t* p_list);
void show(list_t* p_list , const char* msg);

status_t destroy_list(list_t** pp_list);

static void generic_insert(node_t* p_beg , node_t* p_mid , node_t* p_end);
static void generic_delete(node_t* p_delete_node);
static node_t* get_node(data_t new_data);
static node_t* search_node(list_t* p_list , data_t s_data);
static void* xmalloc(size_t size);

status_t concat_list_version_1(list_t* p_list1 , list_t* p_list2 , list_t** pp_list3);
status_t concat_list_version_2(list_t* p_list1 , list_t** pp_list_2);
status_t merge_list(list_t* p_list1 , list_t* p_list2,list_t** pp_list3);
status_t to_array(list_t* p_list , data_t** pp_array , data_t* length);
status_t to_list(data_t* p_array, data_t length , list_t** pp_list);
status_t get_reversed_list(list_t* p_list , list_t** pp_reverse_list);
status_t inplace_reversal(list_t** pp_list);
#endif