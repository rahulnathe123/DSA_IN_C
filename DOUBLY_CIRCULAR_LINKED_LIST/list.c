#include "list.h"

node_t* create_list(void)
{
    node_t* head_node = get_node(0);
    head_node->next = head_node;
    head_node->prev = head_node;
    return (head_node);
}

status_t insert_start(list_t* p_list , data_t new_data)
{
    generic_insert(p_list , get_node(new_data),p_list->next);
    return (SUCCESS);
}

status_t insert_end(list_t* p_list ,data_t new_data)
{
    generic_insert(p_list->prev , get_node(new_data),p_list);
    return (SUCCESS);
}

status_t insert_before(list_t* p_list , data_t existing_data , data_t new_data)
{
    node_t* s_node = NULL;
    s_node  = search_node(p_list , existing_data);
    if(s_node == NULL)
    {
        return (LIST_DATA_NOT_FOUND);
    }
    generic_insert(s_node->prev , get_node(new_data),s_node);
    return (SUCCESS);
}

status_t insert_after(list_t* p_list , data_t existing_data ,data_t new_data)
{
    node_t* s_node = NULL;
    s_node = search_node(p_list , existing_data);
    if(s_node == NULL)
    {
        return (LIST_DATA_NOT_FOUND);
    }
    generic_insert(s_node  , get_node(new_data),s_node->next);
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

status_t get_end(list_t* p_list ,data_t* p_end_data)
{
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    *p_end_data = p_list->prev->data;
    return (SUCCESS);
}

status_t pop_start(list_t* p_list ,data_t* p_start_data)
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
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    *p_end_data = p_list->prev->data;
    generic_delete(p_list->prev);
    return (SUCCESS);
}

status_t remove_start(list_t* p_list)
{
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    generic_delete(p_list->next);
    return (SUCCESS);
}

status_t remove_end(list_t* p_list)
{
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    generic_delete(p_list->prev);
    return (SUCCESS);
}

status_t remove_data(list_t* p_list,data_t r_data)
{
    node_t* s_node = NULL;
    s_node = search_node(p_list ,r_data);
    if(s_node == NULL)
    {
        return (LIST_DATA_NOT_FOUND);
    }
    generic_delete(s_node);
    return (SUCCESS);
}

status_t  find(list_t* p_list , data_t f_data)
{
    node_t* s_node= NULL;
    s_node = search_node(p_list , f_data);
    if(s_node == NULL)
    {
        return (FALSE);
    }
    return (TRUE);
}

status_t is_list_empty(list_t* p_list)
{
    return (p_list->prev == p_list && p_list->next == p_list);
}

len_t get_list_length(list_t* p_list)
{
    data_t len = 0;
    node_t* p_run = NULL;
    p_run = p_list->next;
    while(p_run!=p_list)
    {
        len++;
        p_run = p_run->next;
    }
    return (len);
}

void show(list_t* p_list ,const char* msg)
{
    node_t* p_run = NULL;
    if(msg)
    {
        puts(msg);
    }
    printf("\n[START] <-> ");
    p_run = p_list->next;
    while(p_run != p_list)
    {
        printf("[%d] <-> ",p_run->data);
        p_run = p_run->next;
    }
    printf("[END]\n");
}

status_t destroy_list(list_t** pp_list)
{
    node_t* p_run = NULL;
    node_t* p_run_next = NULL;
    list_t* p_list = *pp_list;

    p_run = p_list->next;
    p_run_next = p_list;
    while(p_run!=p_list)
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
    p_mid->prev =p_beg;
    p_beg->next= p_mid;
    p_end->prev = p_mid;
}

static void generic_delete(node_t* p_delete_node)
{
    if(p_delete_node == NULL)
    {
        return;
    }
    p_delete_node->prev->next = p_delete_node->next;
    p_delete_node->next->prev = p_delete_node->prev;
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
    while(p_run!=p_list)
    {
        if(p_run->data == s_data)
        {
            return (p_run);
        }
        p_run = p_run->next;
    }
    return (NULL);
}

static void* xmalloc(size_t size)
{
    void* p = NULL;

    p = malloc(size);
    if(p == NULL)
    {
        puts("malloc : fatal : Out of memory\n");
        exit(EXIT_FAILURE);
    }
    return (p);
}

status_t concat_list_version_1(list_t* p_list1 , list_t* p_list2,list_t** pp_merge_list)
{
    list_t* p_list3 = create_list();
    list_t* p_run = NULL;
    list_t* p_run3 = NULL;
    p_run = p_list1->next;
    p_run3 = p_list3;
    while(p_run!=p_list1)
    {
        insert_end(p_list3 , p_run->data );
        p_run = p_run->next;
    } 
    p_run = p_list2->next;
    while(p_run!=p_list2)
    {
        insert_end(p_list3 , p_run->data);
        p_run =p_run->next;
    }
    *pp_merge_list = p_list3;
    return (SUCCESS);
}

status_t concat_list_version_2(list_t* p_list1 , list_t** pp_list2)
{
    list_t* p_list2 = NULL;
    p_list2 = *pp_list2;

    if(is_list_empty(p_list2))
    {
        free(p_list2);
        p_list2 = NULL;
        *pp_list2 = NULL;
    }

    p_list1->prev->next = p_list2->next;
    p_list2->prev->next = p_list1;

    free(p_list2);
    p_list2 = NULL;
    *pp_list2 = NULL;
    
    return (SUCCESS);
}

status_t merge_list(list_t* p_list1 , list_t* p_list2 , list_t** pp_list)
{
    list_t* merge_list1 = create_list();
    
    node_t* p_run1 = NULL;
    node_t* p_run2 = NULL;

    p_run1 = p_list1->next;
    p_run2 = p_list2->next;

    while(p_run1!=p_list1 && p_run2!=p_list2)
    {
        if(p_run1->data < p_run2->data)
        {
            insert_end(merge_list1 , p_run1->data);
            p_run1 = p_run1->next;
        }
        else{
            insert_end(merge_list1 , p_run2->data);
            p_run2 = p_run2->next;
        }
    }

    while(p_run1!=p_list1)
    {
        insert_end(merge_list1, p_run1->data);
        p_run1 = p_run1->next;
    }
    while(p_run2!=p_list2)
    {
        insert_end(merge_list1 , p_run2->data);
        p_run2 = p_run2->next;
    }
    *pp_list = merge_list1  ;
    return (SUCCESS);
}

status_t to_array(list_t* p_list , data_t** pp_array , data_t* arr_length)
{
    node_t* p_run = NULL;
    data_t* p_array = NULL;
    *arr_length = get_list_length(p_list);
    p_array = (data_t*)xmalloc(*arr_length * sizeof(data_t));
    p_run = p_list->next;
    int i = 0;
    while(p_run!=p_list)
    {
        p_array[i] = p_run->data;
        p_run = p_run->next;
        i++;
    }
    *pp_array = p_array;
    return (SUCCESS);
}

status_t to_list(data_t* p_array , data_t arr_length, list_t** pp_list)
{
    list_t* p_list = NULL;
    p_list = create_list();
    for(int i = 0 ; i<arr_length ;i++)
    {
        insert_end(p_list , p_array[i]);
    }
    *pp_list = p_list;
    return (SUCCESS);
}

status_t get_reversed_list(list_t* p_list , list_t** pp_reversed_list)
{
    list_t* p_reversed_list = NULL;
    p_reversed_list = create_list();
    node_t* p_run = NULL;
    p_run = p_list->next;
    while(p_run!=p_list)
    {
        insert_start(p_reversed_list , p_run->data);
        p_run = p_run->next;
    }
    *pp_reversed_list = p_reversed_list;
    return (SUCCESS);
}

status_t inplace_reversal(list_t** pp_list)
{
    list_t* p_list = *pp_list;
    node_t* run = NULL;
    node_t* run_next = NULL;
    node_t* original_first = NULL;

    if(p_list->next == p_list || p_list->next->next == p_list)
    {
        return (SUCCESS);
    }
    run = p_list->next->next;
    //run_next = p_list->next->next;
    original_first = p_list->next;
    while(run != p_list)
    {
        run_next = run->next;
        run->next = p_list->next;
        run->prev = p_list;
        p_list->next->prev = run;
        p_list->next = run;
        run = run_next;
    }
    original_first->next = p_list;
    p_list->prev = original_first;
    return (SUCCESS);
}