#include "list.h"

node_t* create_list(void)
{
    node_t* head_node = get_node(0);
    head_node->next = head_node;
    return (head_node);
}

status_t insert_start(list_t* p_list , data_t new_data)
{
    node_t* new_node = NULL;
    new_node = get_node(new_data);
    new_node->next = p_list->next;
    p_list->next = new_node;
    return (SUCCESS);
}

status_t insert_end(list_t* p_list , data_t new_data)
{
    node_t* new_node  = NULL;
    node_t* p_run = NULL;
    p_run = p_list;
    while(p_run->next!= p_list)
    {
        p_run = p_run->next;
    }
    new_node = get_node(new_data);
    new_node->next = p_run->next;
    p_run->next = new_node;
    return (SUCCESS);
}

status_t insert_after(list_t* p_list , data_t existing_data , data_t new_data)
{
    node_t* run = NULL;
    node_t* new_node = NULL;

    run = search_node(p_list , existing_data);
    if(run == NULL)
    {
        return (LIST_DATA_NOT_FOUND);
    }
    new_node = get_node(new_data);
    new_node->next = run->next;
    run->next = new_node;
    return (SUCCESS);
}

status_t insert_before(list_t* p_list , data_t existing_data , data_t new_data)
{
    node_t* p_run = NULL;
    node_t* new_node = NULL;
    node_t* p_run_previous = NULL;

    p_run = p_list->next;
    p_run_previous = p_list;
    while(p_run!= p_list)
    {
        if(p_run ->data == existing_data)
        {
            break;
        }
        p_run_previous = p_run;
        p_run = p_run->next;
    }
    if(p_run==p_list)
    {
        return (LIST_DATA_NOT_FOUND);
    }
    new_node = get_node(new_data);
    new_node->next = p_run;
    p_run_previous->next = new_node;
    return (SUCCESS);
}

status_t get_start(list_t* p_list , data_t* p_start_data)
{
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    *p_start_data = p_list->next->data;
    return SUCCESS;
}

status_t get_end(list_t* p_list  ,data_t* p_end_data)
{
    node_t* p_run = NULL;
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    p_run = p_list;
    while(p_run->next!=p_list)
    {
        p_run = p_run->next;
    }
    *p_end_data = p_run->data;
    return (SUCCESS);
}

status_t pop_start(list_t* p_list , data_t* p_start_data)
{
    node_t* delete_node = NULL;
    node_t* delete_previous = NULL;
    node_t* delete_next = NULL;

    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    *p_start_data = p_list->next->data;
    delete_node = p_list->next;
    delete_previous = p_list;
    delete_next = p_list->next->next;
    delete_previous->next = delete_next;
    free(delete_node);
    delete_node = NULL;
    return (SUCCESS);
}

status_t pop_end(list_t* p_list , data_t* p_end_data)
{
    node_t* p_run = NULL;
    node_t* p_run_previous = NULL;

    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    p_run = p_list->next;
    p_run_previous = p_list;
    while(p_run->next!= p_list)
    {
        p_run_previous = p_run;
        p_run = p_run->next;
    }
    *p_end_data = p_run->data;
    p_run_previous->next = p_run->next;
    free(p_run);
    p_run = NULL;
    return (SUCCESS);
}

status_t remove_start(list_t* p_list)
{
    node_t* delete_node = NULL;
    node_t* delete_previous = NULL;
    node_t* delete_next = NULL;
    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    delete_node = p_list->next;
    delete_previous = p_list;
    delete_next = p_list->next->next;
    delete_previous->next = delete_next;
    free(delete_node);
    delete_node = NULL;
    return (SUCCESS);
}

status_t remove_end(list_t* p_list )
{
    node_t* p_run = NULL;
    node_t* p_run_previous = NULL;

    if(is_list_empty(p_list))
    {
        return (LIST_EMPTY);
    }
    p_run = p_list->next;
    p_run_previous = p_run;
    while(p_run->next!=p_list)
    {
        p_run_previous = p_run ;
        p_run= p_run->next;
    }
    p_run_previous->next = p_run->next;
    free(p_run);
    p_run = NULL;
    return (SUCCESS);
}

status_t remove_data(list_t* p_list ,data_t r_data)
{
    node_t* p_run = NULL;
    node_t* p_run_previous = NULL;
    p_run = p_list->next;
    p_run_previous = p_list;
    while(p_run!= p_list)
    {
        if(p_run->data == r_data)
        {
            break;
        }
        p_run_previous = p_run;
        p_run = p_run->next;
    }
    if(p_run == p_list)
    {
        return (LIST_DATA_NOT_FOUND);
    }
    p_run_previous->next = p_run->next;
    free(p_run);
    p_run = NULL;
    return (SUCCESS);
}

status_t find(list_t* p_list , data_t f_data)
{
    node_t* p_run = NULL;
    p_run= p_list->next;
    while(p_run!= p_list)
    {
        if(p_run->data == f_data)
        {
            return (TRUE);
        }
        p_run = p_run->next;
    }
    return (FALSE);
}

status_t is_list_empty(list_t* p_list )
{
    return (p_list->next == p_list);
}

len_t get_list_length(list_t* p_list)
{
    node_t* p_run = NULL;
    p_run = p_list->next;
    len_t length =0;
    while(p_run!= p_list)
    {
        length++;
        p_run = p_run->next;
    }
    return length;
}

void show(list_t* p_list , const char* msg)
{
    node_t* p_run = NULL;
    if(msg)
    {
        puts(msg);
    }
    p_run = p_list->next;
    printf("\n[START] -> ");
    while(p_run!=p_list)
    {
        printf("[%d] -> ",p_run->data);
        p_run = p_run->next;
    }
    printf("[END] \n");

}

status_t destroy_list(list_t** pp_list)
{
    node_t* p_list  = NULL;
    node_t* p_run = NULL;
    node_t* p_run_next = NULL;
    p_list = *pp_list;
    p_run = p_list->next;
    p_run_next = p_run;
    while(p_run!=p_list)
    {
        p_run_next = p_run->next;
        free(p_run);
        p_run =p_run_next;
    }
    free(p_list);
    p_list = NULL;
    *pp_list = NULL;
    return (SUCCESS);
}   

static node_t* get_node(data_t new_data)
{
    node_t* p_node = NULL;

    p_node =(node_t*)xmalloc(sizeof(node_t));
    p_node->data = new_data;
    p_node->next = NULL;
    return (p_node);
}

static void* xmalloc(size_t size)
{
    void* p = NULL;
    p = malloc(size);
    if(p == NULL)
    {
        puts("xmalloc : out of memory");
        exit(EXIT_FAILURE);
    }
    return (p);
}

static node_t* search_node(list_t* p_list , data_t s_data)
{
    node_t* p_run = NULL;
    p_run = p_list->next;
    while(p_run!= p_list)
    {
        if(p_run->data == s_data)
        {
            return p_run;
        }
        p_run = p_run->next;
    }
    return (NULL);
}

list_t* concat_list_version1(list_t* p_list_1 , list_t* p_list_2)
{
    list_t* p_list_3 = create_list();
    node_t* p_run_list = NULL;
    node_t* p_run_list3 = NULL;
    p_run_list3 = p_list_3;
    p_run_list = p_list_1->next;
    while(p_run_list != p_list_1)
    {
        node_t* p_node = get_node(p_run_list->data);
        p_run_list3->next = p_node;
        p_run_list = p_run_list->next;
        p_run_list3 =p_run_list3->next;
    }

    p_run_list = p_list_2->next;
    while(p_run_list!=p_list_2)
    {
        node_t* p_node = get_node(p_run_list->data);
        p_run_list3->next = p_node;
        p_run_list = p_run_list->next;
        p_run_list3 = p_run_list3->next;
    }
    p_run_list3->next = p_list_3;
    return (p_list_3);
}

status_t concat_list_version2(list_t* p_list_1 , list_t** pp_list_2)
{
    list_t* p_list_2 = NULL;
    p_list_2 = *pp_list_2;
    node_t* p_run = NULL;
    node_t* p_run_next = NULL;
    node_t* p_run1 = NULL;
    
    if(is_list_empty(p_list_2))
    {
        free(p_list_2);
        p_list_2 = NULL;
        *pp_list_2 = NULL;
        return SUCCESS;
    }
    p_run1 = p_list_1;
    p_run = p_list_2->next;
    p_run_next = p_list_2;

    while(p_run1->next!=p_list_1)
    {
        p_run1 = p_run1->next;
    }
    while(p_run!= p_list_2)
    {
        node_t* p_node = get_node(p_run->data);
        p_run_next = p_run->next;
        p_run1->next = p_node;
        free(p_run);
        p_run = p_run_next;
        p_run1 = p_run1->next;
    }
    p_run1->next = p_list_1;
    free(p_list_2);
    p_list_2 = NULL;
    *pp_list_2 = NULL;
    return (SUCCESS);
}

data_t* to_array(list_t* p_list , len_t* p_array_length)
{
    node_t* p_run = NULL;
    data_t* p_array = NULL;
    *p_array_length = get_list_length(p_list);
    p_array = (data_t*)xmalloc(*p_array_length * sizeof(data_t));
    
    p_run = p_list->next;
    int i = 0;
    while(p_run!= p_list)
    {
        p_array[i] = p_run->data;
        i++;
        p_run = p_run->next;
    }
    return (p_array);
}

list_t* to_list(data_t* p_array , len_t array_len)
{
    list_t* p_list = create_list();
    node_t* p_run = NULL;
    p_run = p_list;
    for(int i = 0;i<array_len;i++)
    {
        node_t* p_node = get_node(p_array[i]);
        p_node->next =p_run->next;
        p_run->next = p_node;
        //insert_end(p_list , p_array[i]);
        p_run = p_run->next;

    }
    return (p_list);
}

list_t* get_reversed_list(list_t* p_list)
{
    list_t* p_new_list = create_list();
    node_t* p_run = NULL;
    p_run = p_list->next;
    while(p_run!= p_list)
    {
        insert_start(p_new_list , p_run->data);
        p_run = p_run->next;
    }
    return (p_new_list);
}

list_t* merge_list(list_t* p_list1, list_t* p_list2)
{
    list_t* p_list3 = create_list();
    
    node_t* p_run1 = NULL;
    node_t* p_run2 = NULL;

    node_t* p_run3 = NULL;

    p_run1 = p_list1->next;
    p_run2 = p_list2->next;
    
    p_run3 = p_list3;

    while(p_run1!= p_list1 && p_run2!= p_list2)
    {
        if(p_run1->data < p_run2->data)
        {
            insert_end(p_list3 , p_run1->data);
            p_run1 = p_run1->next;
        }
        else{
            insert_end(p_list3 , p_run2->data);
            p_run2 = p_run2->next;
        }
    }
    while(p_run1!= p_list1)
    {
        insert_end(p_list3 , p_run1->data);
        p_run1 = p_run1->next;
    }
    while(p_run2!=p_list2)
    {
        insert_end(p_list3 , p_run2->data);
        p_run2 = p_run2->next;
    }
    return p_list3;
}

status_t inplace_reversal(list_t** pp_list)
{
    list_t* p_list = *pp_list;
    node_t* run = NULL;
    node_t* run_next = NULL;
    node_t* original_first = NULL;

    if(p_list->next == p_list || p_list->next->next == p_list)
    {
        return SUCCESS;
    }

    run = p_list->next->next;
    original_first = p_list->next;
    while(run!= p_list)
    {
        run_next = run->next;
        run->next = p_list->next;
        p_list->next = run;
        run = run_next;
    }
    original_first->next = p_list;
    return (SUCCESS);
}