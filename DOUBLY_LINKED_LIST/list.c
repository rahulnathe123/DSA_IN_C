#include "list.h"

node_t* create_list(void)
{
    return get_node(0);
}

status_t insert_start(list_t* p_list , data_t new_data)
{
    generic_insert(p_list , get_node(new_data),p_list->next);
    return (SUCCESS);
}

status_t insert_end(list_t* p_list , data_t new_data)
{
    node_t* p_run = NULL;
    p_run = p_list;
    while(p_run->next!=NULL)
    {
        p_run = p_run->next;
    }
    generic_insert(p_run , get_node(new_data),p_run->next);
    return (SUCCESS);
}

status_t insert_after(list_t* p_list , data_t existing_data , data_t new_data)
{
    node_t* s_node = NULL;
    s_node = search_node(p_list , existing_data);
    if(s_node == NULL)
    {
        return (LIST_DATA_NOT_FOUND);
    }
    generic_insert(s_node , get_node(new_data),s_node->next);
    return (SUCCESS);
}

status_t insert_before(list_t* p_list , data_t existing_data,data_t new_data)
{
    node_t* s_node = NULL;
    s_node = search_node(p_list , existing_data);
    if(s_node == NULL)
    {
        return (LIST_DATA_NOT_FOUND);
    }
    generic_insert(s_node->prev , get_node(new_data),s_node);
    return (SUCCESS);
}

status_t get_start(list_t* p_list , data_t* p_start_data)
{
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    *p_start_data = p_list->next->data;
    return (SUCCESS);
}

status_t get_end(list_t* p_list , data_t *p_end_data)
{
    node_t* p_run = NULL;
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    p_run = p_list;
    while(p_run->next != NULL)
    {
        p_run = p_run->next;
    }
    *p_end_data = p_run->data;
    return (SUCCESS);
}

status_t pop_start(list_t* p_list , data_t* p_start_data)
{
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    *p_start_data = p_list->next->data;
    generic_delete(p_list->next);
    return (SUCCESS);
}

status_t pop_end(list_t* p_list , data_t* p_end_data)
{
    node_t* p_run = NULL;
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    p_run =p_list->next;
    while(p_run->next!= NULL)
    {
        p_run = p_run->next;
    }
    *p_end_data = p_run->data;
    generic_delete(p_run);
    return (SUCCESS);
}

status_t remove_start(list_t* p_list )
{
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    generic_delete(p_list->next);
    return SUCCESS;
}

status_t remove_end(list_t* p_list)
{
    node_t* p_run = NULL;
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    p_run = p_list->next;
    while(p_run->next!= NULL)
    {
        p_run = p_run->next;
    }
    generic_delete(p_run);
    return (SUCCESS);
}

status_t remove_data(list_t* p_list,data_t r_data)
{
    node_t* s_node = NULL;
    s_node = search_node(p_list , r_data);
    if(s_node == NULL)
    {
        return (LIST_DATA_NOT_FOUND);
    }
    generic_delete(s_node);
    return (SUCCESS);
}

status_t find(list_t* p_list , data_t f_data)
{
    node_t* s_node = NULL;
    s_node = search_node(p_list , f_data);
    if(s_node == NULL)
    {
        return FALSE;
    }
    return TRUE;
}

status_t is_list_empty(list_t* p_list )
{
    return (p_list->next == NULL && p_list->prev == NULL);
}

len_t get_list_length(list_t* p_list)
{
    data_t len = 0;
    node_t* p_run = NULL;
    p_run = p_list->next;
    while(p_run!=NULL)
    {
        len++;
        p_run = p_run->next;
    }
    return len;
}

void show(list_t* p_list ,const char* msg)
{
    node_t* p_run = NULL;
    if(msg)
    {
        puts(msg);
    }
    p_run = p_list->next;
    printf("\n[START] <-> ");
    while(p_run!=NULL)
    {
        printf("[%d] <-> ",p_run->data);
        p_run = p_run ->next;
    }
    printf("[END]\n");
}

status_t destroy_list(list_t** pp_list)
{
    list_t* p_list = NULL;
    node_t* p_run = NULL;
    node_t* p_run_next = NULL;

    p_list = *pp_list;
    p_run = p_list->next;
    p_run_next = p_list;
    while(p_run!=NULL)
    {
        p_run_next = p_run->next;
        free(p_run);
        p_run = p_run_next;
    }
    free(p_list);
    p_list = NULL;
    *pp_list = NULL;
    return (SUCCESS);
}

static void generic_insert(node_t* p_beg , node_t* p_mid , node_t* p_end)
{
    p_mid->next = p_end;
    p_mid->prev = p_beg;

    if(p_beg!= NULL)
    {
        p_beg->next = p_mid;
    }
    if(p_end!= NULL)
    {
        p_end->prev = p_mid;
    }

}
static void generic_delete(node_t* p_delete_node)
{
    if(p_delete_node == NULL)
    {
        return ;
    }
    if(p_delete_node->prev!=NULL)
    {
        p_delete_node->prev->next = p_delete_node->next;
    }
    if(p_delete_node->next !=NULL)
    {
        p_delete_node->next->prev = p_delete_node->prev;
    }
    free(p_delete_node);
    p_delete_node = NULL;
}

static node_t* get_node(data_t new_data)
{
    node_t* p_node = NULL;
    p_node = (node_t*)xmalloc(sizeof(node_t));
    p_node->data = new_data;
    p_node->next = NULL;
    p_node->prev = NULL;
    return (p_node);
}

static node_t* search_node(list_t* p_list , data_t s_data)
{
    node_t* p_run = NULL;
    
    p_run = p_list->next;
    while(p_run!= NULL)
    {
        if(p_run->data == s_data)
        {
            return p_run;
        }
        p_run = p_run ->next;
    }
    return NULL;
}

static void* xmalloc(size_t size)
{
    void* p = NULL;
    p = malloc(size);
    if(p==NULL)
    {
        puts("Out of memory\n");
        exit(EXIT_FAILURE);
    }
    return (p);
}

status_t concat_list_version_1(list_t* p_list1,list_t* p_list2 , list_t** pp_list3)
{
    list_t* p_list3 = *pp_list3;
    list_t* p_run1 = NULL;
    list_t* p_run2 = NULL;
    list_t* p_run3 = NULL;

    p_run1 = p_list1->next;
    p_run2 = p_list2->next;
    p_run3 = p_list3;
    while(p_run1!=NULL)
    {
        generic_insert(p_run3 , get_node(p_run1->data),p_run3->next);
        p_run3 = p_run3->next;
        p_run1 = p_run1->next;
    }
    while(p_run2!=NULL)
    {
        generic_insert(p_run3 , get_node(p_run2->data),p_run3->next);
        p_run3 = p_run3->next;
        p_run2 = p_run2->next;
    }
    return (SUCCESS);
}

status_t concat_list_version_2(list_t* p_list1 , list_t** pp_list2)
{
    list_t* p_list2 = *pp_list2;
    node_t* p_run2 = p_list2->next;
   // node_t* p_run2_next = p_list2;
    node_t* p_run1 = NULL;
    p_run1 = p_list1;
    if(is_list_empty(p_list2))
    {
        free(p_list2);
        p_list2 = NULL;
        *pp_list2 = NULL;
        return SUCCESS;
    }
    
    while(p_run1->next != NULL)
    {
        p_run1 = p_run1->next;
    }
    p_run1->next = p_run2;
    p_run2->prev = p_run1;

    free(p_list2);
    p_list2 = NULL;
    *pp_list2 = NULL;
    return (SUCCESS);
}

list_t* merge_list(list_t* p_list1 , list_t* p_list2)
{
    list_t* p_list3 = create_list();
    node_t* p_run3 = NULL;

    node_t* p_run1 = NULL;
    node_t* p_run2  = NULL;

    p_run3 = p_list3;
    
    p_run1 = p_list1->next;
    p_run2 = p_list2->next;

    while(p_run1!=NULL && p_run2!=NULL)
    {
        if(p_run1->data < p_run2->data)
        {
            generic_insert(p_run3 , get_node(p_run1->data),p_run3->next);
            p_run3 = p_run3->next;
            // insert_end(p_list3 , p_run1->data);
            p_run1 = p_run1->next;
        }
        else{
            generic_insert(p_run3 , get_node(p_run2->data),p_run3->next);
            p_run3 = p_run3->next;
            //insert_end(p_list3 , p_run2->data);
            p_run2 = p_run2->next;
        }
    }
    while(p_run1!=NULL)
    {
        generic_insert(p_run3 , get_node(p_run1->data),p_run3->next);
        p_run3 = p_run3->next;
        //insert_end(p_list3 , p_run1->data);
        p_run1 = p_run1->next;
    }
    while(p_run2!=NULL)
    {
        generic_insert(p_run3 , get_node(p_run2->data),p_run3->next);
        p_run3 = p_run3->next;
        //  insert_end(p_list3 , p_run1->data);
        p_run2 = p_run2->next;
    }
    return (p_list3);
}

status_t to_array(list_t* p_list , data_t** pp_array , len_t* array_length )
{
    data_t* p_array = NULL; 

    *array_length = get_list_length(p_list);
    p_array = (data_t*)xmalloc(*array_length);
    node_t* p_run = NULL;
    p_run = p_list->next;
    int i = 0;
    while(p_run!=NULL)
    {
        p_array[i] = p_run->data;
        p_run = p_run->next;
        i++;
    }
    *pp_array = p_array;
    return (SUCCESS);
}

status_t to_list(data_t* p_array , len_t array_length , list_t** pp_list)
{
    list_t* p_list= create_list();
    node_t* p_run = NULL;
    p_run = p_list;
    for(int data = 0;data<array_length;data++)
    {
        //insert_end(p_list , p_array[data]);
        generic_insert(p_run , get_node(p_array[data]),p_run->next);
        p_run = p_run->next;
    }
    *pp_list = p_list;
    return (SUCCESS);
}

status_t get_reversed_list(list_t* p_list  ,list_t** pp_reversed_list)
{
    list_t* p_reversed_list = *pp_reversed_list;
    node_t* p_run = NULL;
    p_run = p_list->next;
    while(p_run!=NULL)
    {
        insert_start(p_reversed_list , p_run->data);
        p_run = p_run->next;
    }
    return (SUCCESS);
}


status_t inplace_reversal(list_t** pp_list)
{
    list_t* p_list = *pp_list;
    node_t* run = NULL;
    node_t* run_next = NULL;
    node_t* original_first = NULL;

    if(p_list->next == NULL || p_list->next->next == NULL)
    {
        return SUCCESS;
    }

    run = p_list->next->next;
    original_first = p_list->next;
    while(run != NULL)
    {
        run_next = run->next;
        run->next = p_list->next;
        run->prev = p_list;
        p_list->next->prev = run;
        p_list->next = run;
        run = run_next;
    }
    original_first ->next =  NULL; 
    return (SUCCESS);
}
