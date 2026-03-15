#include "list.h"

int main(void)
{
     list_t* p_list = NULL; 
    data_t data; 
    data_t first_data; 
    data_t last_data; 
    status_t status; 
    const char* line = "\n--------------------------------------------------------------------\n";


    p_list = create_list(); 
    assert(p_list != NULL); 

    assert(is_list_empty(p_list) == TRUE); 
    assert(get_start(p_list, &first_data) == LIST_EMPTY);
    assert(get_end(p_list, &last_data) == LIST_EMPTY); 
    assert(pop_start(p_list, &first_data) == LIST_EMPTY); 
    assert(pop_end(p_list, &last_data) == LIST_EMPTY); 
    assert(remove_start(p_list) == LIST_EMPTY);
    assert(remove_end(p_list) == LIST_EMPTY); 
    assert(get_list_length(p_list) == 0); 
    
    show(p_list, "Empty list(just after creation):"); 

    //  Insert data at start 
    for(data = 1; data <= 5; ++data)
        assert(insert_start(p_list, data*10) == SUCCESS); 
    show(p_list, "After insert_start():");

    //  Insert data at end 
    for(data = 6; data <= 10; ++data)
        assert(insert_end(p_list, data*10) == SUCCESS); 
    show(p_list, "After insert_end():"); 
    puts(line);
    //  Insert after : wrong data 
    assert(insert_after(p_list, -100, 1000) == LIST_DATA_NOT_FOUND);
    
    //  Insert before : wrong data 
    assert(insert_before(p_list, -300, 2000) == LIST_DATA_NOT_FOUND); 

    //  Insert after and insert before : SUCCESS cases 
    assert(insert_after(p_list, 50, 1000) == SUCCESS); 
    show(p_list, "After successful insert_after():"); 

    assert(insert_before(p_list, 50, 2000) == SUCCESS); 
    show(p_list, "After successful insert_before():"); 

    //  Get & pop functions 
    show(p_list, "Before get_start():");
    status = get_start(p_list, &first_data);
    assert(status == SUCCESS); 
    printf("Start data = %d\n", first_data); 
    show(p_list, "After get_start():"); 
    
    show(p_list, "Before get_end():"); 
    status = get_end(p_list, &last_data); 
    assert(status == SUCCESS); 
    printf("Last data = %d\n", last_data); 
    show(p_list, "After get_end():"); 

    show(p_list, "Before pop_start():"); 
    status = pop_start(p_list, &first_data); 
    assert(status == SUCCESS); 
    printf("Start data = %d\n", first_data); 
    show(p_list, "After pop_start():"); 

    show(p_list, "Before pop_end():"); 
    status = pop_end(p_list, &last_data); 
    assert(status == SUCCESS); 
    printf("Last data = %d\n", last_data); 
    show(p_list, "After pop_end():"); 

    //  Remove functions 
    show(p_list, "Before remove_start():"); 
    assert(remove_start(p_list) == SUCCESS); 
    show(p_list, "After remove_start():"); 

    show(p_list, "Before remove_end():");
    assert(remove_end(p_list) == SUCCESS); 
    show(p_list, "After remove_end():"); 

    //  remove_data() : Wrong case 
    assert(remove_data(p_list, -200) == LIST_DATA_NOT_FOUND); 
    //  remove_data(): SUCCESS case 
    show(p_list, "Before remove_data():");
    assert(remove_data(p_list, 20) == SUCCESS);
    show(p_list, "After remove_data():"); 

    //  Miscallaneous functions 

    //  find : Wrong case 
    status = find(p_list, -700); 
    if(status == FALSE)
        puts("-700 is not found in list"); 
    else 
        puts("find():unexpected error:-700"); 

    //  find : SUCCESS case 
    status = find(p_list, 1000); 
    if(status == SUCCESS)
        puts("1000 is found in list");
    else 
        puts("find():unexpected error:1000"); 

    //  Length function 
    len_t length = get_list_length(p_list); 
    printf("Length of non-empty list = %d\n", length); 


    //  is empty test 
    assert(is_list_empty(p_list) == FALSE); 
    puts("List is not empty at this point"); 

    puts(line);

    list_t* p_list1 = create_list();
    list_t* p_list2 = create_list();
    list_t* p_list3 = NULL;
    for(data = 0;data<5;data++)
    {
        assert(insert_end(p_list1 , (data+1)*10) == SUCCESS);
        assert(insert_end(p_list2 , (data+1)*100) == SUCCESS);
    }

    puts(line);
    show(p_list1 , "After inserting 5 elements at the end of the list in p_list1");
    puts(line);
    show(p_list2 , "After inserting 5 elements at the end of the list in p_list2");
    p_list3 = create_list();
    assert(concat_list_version_1(p_list1 ,p_list2,&p_list3) == SUCCESS);
    puts(line);
    show(p_list3  ,"After concating list using version1 result is ");
    puts(line);
    assert(insert_start(p_list1 , 1000) == SUCCESS);
    assert(insert_end(p_list2,2000) == SUCCESS);
    show(p_list1 , "After inserting 1000 list1");
    puts(line);
    show(p_list2 , "After inserting 2000 list2");
    puts(line);
    show(p_list3 ,"After updating list 1 and list expecting not affecting list 3");
    puts(line);

    assert(concat_list_version_2(p_list3 , &p_list2) == SUCCESS);
    show(p_list3 , "After concat list version 2 called list 3 showing");
    puts(line);
    assert(p_list2 == NULL); 

    data_t* p_array = NULL;
    length = 0;
    assert(to_array(p_list3 , &p_array,&length) == SUCCESS);
    printf("\nPrinting array after list to array operation complete\n");
    for(data = 0 ; data<length;data++)
    {
        printf("%d ",p_array[data]);
    }
    puts(line);

    list_t* p_list4 = NULL;
    assert(to_list(p_array , length , &p_list4) == SUCCESS);
    show(p_list4 , "After demonstrating to_list() function \n");
    puts(line);

    list_t* reverse_list = create_list();
    assert(get_reversed_list(p_list4 , &reverse_list) == SUCCESS);
    show(reverse_list,"After reversing list");

    puts(line);
    list_t* sorted_list1 = create_list();
    list_t* sorted_list2 = create_list();

    for(data = 0;data<5;data++)
    {
        assert(insert_end(sorted_list1 , (data+1)*10 ) == SUCCESS);
        assert(insert_end(sorted_list2 , (data+1)*10 + 5) == SUCCESS);
    }
    show(sorted_list1 , "Sorted List 1 : ");
    puts(line);
    show(sorted_list2 , "Sorted list 2 : ");
    puts(line);
    list_t* sorted_list3 = NULL;
    assert(merge_list(sorted_list1 , sorted_list2,&sorted_list3) == SUCCESS);
    show(sorted_list3 , "Sorted List 3 : ");

    assert(inplace_reversal(&sorted_list3)==SUCCESS);
    show(sorted_list3 , "After inplace Reversal Sorted List 3 : ");
    //  List destruction 
    status = destroy_list(&p_list); 
    assert(status == SUCCESS && p_list == NULL); 
    puts("List destroyed and tested successfully"); 

    return (EXIT_SUCCESS);
}