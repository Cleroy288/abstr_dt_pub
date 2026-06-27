#include "list_test.hpp"

#include "../include/list.hpp"
#include <cstdlib>
#include <iostream>
#include <list>

struct is_even {
    bool operator() ( int value ) const {
        return ( value % 2 == 0 );
    }
};

struct same_mod_10 {
    bool operator() ( int lhs, int rhs ) const {
        return ( lhs % 10 == rhs % 10 );
    }
};

struct reverse_less {
    bool operator() ( int lhs, int rhs ) const {
        return ( lhs > rhs );
    }
};

struct list_throwing_value {
    static int alive;
    static int copies_before_throw;

    list_throwing_value ( ) {
        ++alive;
    }

    list_throwing_value ( const list_throwing_value& ) {
        if ( copies_before_throw == 0 )
            throw 1;
        --copies_before_throw;
        ++alive;
    }

    ~list_throwing_value ( ) {
        --alive;
    }
};

int list_throwing_value::alive = 0;
int list_throwing_value::copies_before_throw = 0;

void test_list ( ) {
    int values[8] = {4, 9, 1, 7, 7, 3, 12, 0};
    int sorted_a[4] = {1, 3, 5, 7};
    int sorted_b[4] = {2, 4, 6, 8};
    int desc_a[4] = {9, 7, 5, 3};
    int desc_b[4] = {8, 6, 4, 2};

    ft::list<int> ft_default;
    std::list<int> std_default;

    if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
        std::cout << "ERROR: list default constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK default constructor" << std::endl;
    }

    ft::list<int> ft_fill ( 3, 42 );
    std::list<int> std_fill ( 3, 42 );

    if ( ft_fill.size ( ) != std_fill.size ( ) || ft_fill.front ( ) != std_fill.front ( ) || ft_fill.back ( ) != std_fill.back ( ) ) {
        std::cout << "ERROR: list fill constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK fill constructor" << std::endl;
    }

    {
        list_throwing_value value;
        bool exception_caught;

        exception_caught = false;
        list_throwing_value::copies_before_throw = 3;
        try {
            ft::list<list_throwing_value> failed_list ( 5, value );
        }
        catch (...) {
            exception_caught = true;
        }
        if ( exception_caught == false || list_throwing_value::alive != 1 ) {
            std::cout << "ERROR: list constructor leaked values after exception" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK constructor exception cleanup" << std::endl;
        }
    }

    ft::list<int> ft_range ( values, values + 8 );
    std::list<int> std_range ( values, values + 8 );

    if ( ft_range.size ( ) != std_range.size ( ) || ft_range.front ( ) != std_range.front ( ) || ft_range.back ( ) != std_range.back ( ) ) {
        std::cout << "ERROR: list range constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK range constructor" << std::endl;
    }

    ft::list<int> ft_copy ( ft_range );
    std::list<int> std_copy ( std_range );

    if ( ft_copy.size ( ) != std_copy.size ( ) || ft_copy.front ( ) != std_copy.front ( ) || ft_copy.back ( ) != std_copy.back ( ) ) {
        std::cout << "ERROR: list copy constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK copy constructor" << std::endl;
    }

    ft::list<int> ft_operator;
    std::list<int> std_operator;

    ft_operator = ft_copy;
    std_operator = std_copy;
    if ( ft_operator.size ( ) != std_operator.size ( ) || ft_operator.front ( ) != std_operator.front ( ) || ft_operator.back ( ) != std_operator.back ( ) ) {
        std::cout << "ERROR: list operator= values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator=" << std::endl;
    }

    ft::list<int> ft_assign_count;
    std::list<int> std_assign_count;

    ft_assign_count.assign ( 4, 9 );
    std_assign_count.assign ( 4, 9 );
    if ( ft_assign_count.size ( ) != std_assign_count.size ( ) || ft_assign_count.front ( ) != std_assign_count.front ( ) || ft_assign_count.back ( ) != std_assign_count.back ( ) ) {
        std::cout << "ERROR: list assign count values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK assign count" << std::endl;
    }

    ft::list<int> ft_assign_range;
    std::list<int> std_assign_range;

    ft_assign_range.assign ( values, values + 5 );
    std_assign_range.assign ( values, values + 5 );
    if ( ft_assign_range.size ( ) != std_assign_range.size ( ) || ft_assign_range.front ( ) != std_assign_range.front ( ) || ft_assign_range.back ( ) != std_assign_range.back ( ) ) {
        std::cout << "ERROR: list assign range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK assign range" << std::endl;
    }

    ft::list<int>::allocator_type ft_alloc = ft_assign_range.get_allocator ( );
    std::list<int>::allocator_type std_alloc = std_assign_range.get_allocator ( );
    int* ft_alloc_ptr = ft_alloc.allocate ( 1 );
    int* std_alloc_ptr = std_alloc.allocate ( 1 );

    ft_alloc.construct ( ft_alloc_ptr, 42 );
    std_alloc.construct ( std_alloc_ptr, 42 );
    if ( *ft_alloc_ptr != *std_alloc_ptr ) {
        std::cout << "ERROR: list get_allocator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK get_allocator" << std::endl;
    }
    ft_alloc.destroy ( ft_alloc_ptr );
    std_alloc.destroy ( std_alloc_ptr );
    ft_alloc.deallocate ( ft_alloc_ptr, 1 );
    std_alloc.deallocate ( std_alloc_ptr, 1 );

    ft::list<int>::iterator ft_it = ft_range.begin ( );
    std::list<int>::iterator std_it = std_range.begin ( );

    ++ft_it;
    ++std_it;
    if ( *ft_it != *std_it || *( --ft_range.end ( ) ) != *( --std_range.end ( ) ) ) {
        std::cout << "ERROR: list iterator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK iterator" << std::endl;
    }

    ft::list<int>::reverse_iterator ft_rit = ft_range.rbegin ( );
    std::list<int>::reverse_iterator std_rit = std_range.rbegin ( );

    if ( *ft_rit != *std_rit ) {
        std::cout << "ERROR: list reverse iterator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK reverse iterator" << std::endl;
    }

    if ( ft_range.size ( ) != std_range.size ( ) || ft_range.empty ( ) != std_range.empty ( ) || ( ft_range.max_size ( ) > 0 ) != ( std_range.max_size ( ) > 0 ) || ft_range.front ( ) != std_range.front ( ) || ft_range.back ( ) != std_range.back ( ) ) {
        std::cout << "ERROR: list size/front/back values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK size max_size empty front back" << std::endl;
    }

    ft::list<int> ft_push;
    std::list<int> std_push;

    ft_push.push_back ( 1 );
    ft_push.push_back ( 2 );
    ft_push.push_front ( 9 );
    ft_push.pop_back ( );
    ft_push.pop_front ( );
    std_push.push_back ( 1 );
    std_push.push_back ( 2 );
    std_push.push_front ( 9 );
    std_push.pop_back ( );
    std_push.pop_front ( );
    if ( ft_push.size ( ) != std_push.size ( ) || ft_push.front ( ) != std_push.front ( ) || ft_push.back ( ) != std_push.back ( ) ) {
        std::cout << "ERROR: list push pop values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK push pop" << std::endl;
    }

    ft::list<int> ft_insert_single ( values, values + 5 );
    std::list<int> std_insert_single ( values, values + 5 );
    ft::list<int>::iterator ft_insert_single_pos = ft_insert_single.begin ( );
    std::list<int>::iterator std_insert_single_pos = std_insert_single.begin ( );

    ++ft_insert_single_pos;
    ++std_insert_single_pos;
    ft_insert_single.insert ( ft_insert_single_pos, 42 );
    std_insert_single.insert ( std_insert_single_pos, 42 );
    ft::list<int>::iterator ft_insert_single_check = ft_insert_single.begin ( );
    std::list<int>::iterator std_insert_single_check = std_insert_single.begin ( );
    ++ft_insert_single_check;
    ++std_insert_single_check;
    if ( ft_insert_single.size ( ) != std_insert_single.size ( ) || *ft_insert_single_check != *std_insert_single_check ) {
        std::cout << "ERROR: list insert single values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert single" << std::endl;
    }

    ft::list<int> ft_insert_count ( values, values + 5 );
    std::list<int> std_insert_count ( values, values + 5 );
    ft::list<int>::iterator ft_insert_count_pos = ft_insert_count.begin ( );
    std::list<int>::iterator std_insert_count_pos = std_insert_count.begin ( );

    ++ft_insert_count_pos;
    ++std_insert_count_pos;
    ft_insert_count.insert ( ft_insert_count_pos, 3, 77 );
    std_insert_count.insert ( std_insert_count_pos, 3, 77 );
    ft::list<int>::iterator ft_insert_count_check = ft_insert_count.begin ( );
    std::list<int>::iterator std_insert_count_check = std_insert_count.begin ( );
    ++ft_insert_count_check;
    ++std_insert_count_check;
    if ( ft_insert_count.size ( ) != std_insert_count.size ( ) || *ft_insert_count_check != *std_insert_count_check ) {
        std::cout << "ERROR: list insert count values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert count" << std::endl;
    }

    ft::list<int> ft_insert_range ( values, values + 5 );
    std::list<int> std_insert_range ( values, values + 5 );

    ft_insert_range.insert ( ft_insert_range.end ( ), sorted_a, sorted_a + 4 );
    std_insert_range.insert ( std_insert_range.end ( ), sorted_a, sorted_a + 4 );
    if ( ft_insert_range.size ( ) != std_insert_range.size ( ) || ft_insert_range.back ( ) != std_insert_range.back ( ) ) {
        std::cout << "ERROR: list insert range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert range" << std::endl;
    }

    ft::list<int> ft_erase_single ( values, values + 5 );
    std::list<int> std_erase_single ( values, values + 5 );
    ft::list<int>::iterator ft_erase_single_pos = ft_erase_single.begin ( );
    std::list<int>::iterator std_erase_single_pos = std_erase_single.begin ( );

    ++ft_erase_single_pos;
    ++std_erase_single_pos;
    ft_erase_single.erase ( ft_erase_single_pos );
    std_erase_single.erase ( std_erase_single_pos );
    if ( ft_erase_single.size ( ) != std_erase_single.size ( ) || ft_erase_single.front ( ) != std_erase_single.front ( ) || ft_erase_single.back ( ) != std_erase_single.back ( ) ) {
        std::cout << "ERROR: list erase single values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK erase single" << std::endl;
    }

    ft::list<int> ft_erase_range ( values, values + 5 );
    std::list<int> std_erase_range ( values, values + 5 );
    ft::list<int>::iterator ft_erase_first = ft_erase_range.begin ( );
    ft::list<int>::iterator ft_erase_last = ft_erase_range.begin ( );
    std::list<int>::iterator std_erase_first = std_erase_range.begin ( );
    std::list<int>::iterator std_erase_last = std_erase_range.begin ( );

    ++ft_erase_first;
    ++std_erase_first;
    ++ft_erase_last;
    ++ft_erase_last;
    ++ft_erase_last;
    ++std_erase_last;
    ++std_erase_last;
    ++std_erase_last;
    ft_erase_range.erase ( ft_erase_first, ft_erase_last );
    std_erase_range.erase ( std_erase_first, std_erase_last );
    if ( ft_erase_range.size ( ) != std_erase_range.size ( ) || ft_erase_range.front ( ) != std_erase_range.front ( ) || ft_erase_range.back ( ) != std_erase_range.back ( ) ) {
        std::cout << "ERROR: list erase range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK erase range" << std::endl;
    }

    ft::list<int> ft_swap_a ( 2, 1 );
    ft::list<int> ft_swap_b ( 3, 9 );
    std::list<int> std_swap_a ( 2, 1 );
    std::list<int> std_swap_b ( 3, 9 );

    ft_swap_a.swap ( ft_swap_b );
    std_swap_a.swap ( std_swap_b );
    ft::swap ( ft_swap_a, ft_swap_b );
    std::swap ( std_swap_a, std_swap_b );
    if ( ft_swap_a.size ( ) != std_swap_a.size ( ) || ft_swap_a.back ( ) != std_swap_a.back ( ) || ft_swap_b.size ( ) != std_swap_b.size ( ) || ft_swap_b.back ( ) != std_swap_b.back ( ) ) {
        std::cout << "ERROR: list swap values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK swap" << std::endl;
    }

    ft::list<int> ft_resize ( values, values + 5 );
    std::list<int> std_resize ( values, values + 5 );

    ft_resize.resize ( 7, 99 );
    std_resize.resize ( 7, 99 );
    ft_resize.resize ( 4 );
    std_resize.resize ( 4 );
    if ( ft_resize.size ( ) != std_resize.size ( ) || ft_resize.front ( ) != std_resize.front ( ) || ft_resize.back ( ) != std_resize.back ( ) ) {
        std::cout << "ERROR: list resize values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK resize" << std::endl;
    }

    ft::list<int> ft_clear ( values, values + 5 );
    std::list<int> std_clear ( values, values + 5 );

    ft_clear.clear ( );
    std_clear.clear ( );
    if ( ft_clear.size ( ) != std_clear.size ( ) || ft_clear.empty ( ) != std_clear.empty ( ) ) {
        std::cout << "ERROR: list clear values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK clear" << std::endl;
    }

    ft::list<int> ft_splice_all_a ( sorted_a, sorted_a + 2 );
    ft::list<int> ft_splice_all_b ( sorted_b, sorted_b + 2 );
    std::list<int> std_splice_all_a ( sorted_a, sorted_a + 2 );
    std::list<int> std_splice_all_b ( sorted_b, sorted_b + 2 );

    ft_splice_all_a.splice ( ft_splice_all_a.end ( ), ft_splice_all_b );
    std_splice_all_a.splice ( std_splice_all_a.end ( ), std_splice_all_b );
    if ( ft_splice_all_a.size ( ) != std_splice_all_a.size ( ) || ft_splice_all_b.empty ( ) != std_splice_all_b.empty ( ) || ft_splice_all_a.back ( ) != std_splice_all_a.back ( ) ) {
        std::cout << "ERROR: list splice whole values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK splice whole" << std::endl;
    }

    ft::list<int> ft_splice_one_a ( sorted_a, sorted_a + 2 );
    ft::list<int> ft_splice_one_b ( sorted_b, sorted_b + 3 );
    std::list<int> std_splice_one_a ( sorted_a, sorted_a + 2 );
    std::list<int> std_splice_one_b ( sorted_b, sorted_b + 3 );
    ft::list<int>::iterator ft_splice_one_pos = ft_splice_one_b.begin ( );
    std::list<int>::iterator std_splice_one_pos = std_splice_one_b.begin ( );

    ++ft_splice_one_pos;
    ++std_splice_one_pos;
    ft_splice_one_a.splice ( ft_splice_one_a.begin ( ), ft_splice_one_b, ft_splice_one_pos );
    std_splice_one_a.splice ( std_splice_one_a.begin ( ), std_splice_one_b, std_splice_one_pos );
    if ( ft_splice_one_a.size ( ) != std_splice_one_a.size ( ) || ft_splice_one_b.size ( ) != std_splice_one_b.size ( ) || ft_splice_one_a.front ( ) != std_splice_one_a.front ( ) ) {
        std::cout << "ERROR: list splice single values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK splice single" << std::endl;
    }

    ft::list<int> ft_splice_range_a ( sorted_a, sorted_a + 2 );
    ft::list<int> ft_splice_range_b ( sorted_b, sorted_b + 4 );
    std::list<int> std_splice_range_a ( sorted_a, sorted_a + 2 );
    std::list<int> std_splice_range_b ( sorted_b, sorted_b + 4 );
    ft::list<int>::iterator ft_splice_range_first = ft_splice_range_b.begin ( );
    ft::list<int>::iterator ft_splice_range_last = ft_splice_range_b.begin ( );
    std::list<int>::iterator std_splice_range_first = std_splice_range_b.begin ( );
    std::list<int>::iterator std_splice_range_last = std_splice_range_b.begin ( );

    ++ft_splice_range_last;
    ++ft_splice_range_last;
    ++std_splice_range_last;
    ++std_splice_range_last;
    ft_splice_range_a.splice ( ft_splice_range_a.end ( ), ft_splice_range_b, ft_splice_range_first, ft_splice_range_last );
    std_splice_range_a.splice ( std_splice_range_a.end ( ), std_splice_range_b, std_splice_range_first, std_splice_range_last );
    if ( ft_splice_range_a.size ( ) != std_splice_range_a.size ( ) || ft_splice_range_b.size ( ) != std_splice_range_b.size ( ) || ft_splice_range_a.back ( ) != std_splice_range_a.back ( ) ) {
        std::cout << "ERROR: list splice range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK splice range" << std::endl;
    }

    int remove_values[5] = {1, 2, 2, 3, 2};
    ft::list<int> ft_remove ( remove_values, remove_values + 5 );
    std::list<int> std_remove ( remove_values, remove_values + 5 );

    ft_remove.remove ( 2 );
    std_remove.remove ( 2 );
    if ( ft_remove.size ( ) != std_remove.size ( ) || ft_remove.front ( ) != std_remove.front ( ) || ft_remove.back ( ) != std_remove.back ( ) ) {
        std::cout << "ERROR: list remove values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK remove" << std::endl;
    }

    ft::list<int> ft_remove_if ( values, values + 8 );
    std::list<int> std_remove_if ( values, values + 8 );

    ft_remove_if.remove_if ( is_even ( ) );
    std_remove_if.remove_if ( is_even ( ) );
    if ( ft_remove_if.size ( ) != std_remove_if.size ( ) || ft_remove_if.front ( ) != std_remove_if.front ( ) || ft_remove_if.back ( ) != std_remove_if.back ( ) ) {
        std::cout << "ERROR: list remove_if values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK remove_if" << std::endl;
    }

    int unique_values[6] = {1, 1, 2, 2, 3, 3};
    ft::list<int> ft_unique ( unique_values, unique_values + 6 );
    std::list<int> std_unique ( unique_values, unique_values + 6 );

    ft_unique.unique ( );
    std_unique.unique ( );
    if ( ft_unique.size ( ) != std_unique.size ( ) || ft_unique.front ( ) != std_unique.front ( ) || ft_unique.back ( ) != std_unique.back ( ) ) {
        std::cout << "ERROR: list unique values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK unique" << std::endl;
    }

    int unique_pred_values[5] = {1, 11, 2, 12, 3};
    ft::list<int> ft_unique_pred ( unique_pred_values, unique_pred_values + 5 );
    std::list<int> std_unique_pred ( unique_pred_values, unique_pred_values + 5 );

    ft_unique_pred.unique ( same_mod_10 ( ) );
    std_unique_pred.unique ( same_mod_10 ( ) );
    if ( ft_unique_pred.size ( ) != std_unique_pred.size ( ) || ft_unique_pred.front ( ) != std_unique_pred.front ( ) || ft_unique_pred.back ( ) != std_unique_pred.back ( ) ) {
        std::cout << "ERROR: list unique predicate values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK unique predicate" << std::endl;
    }

    ft::list<int> ft_merge_a ( sorted_a, sorted_a + 4 );
    ft::list<int> ft_merge_b ( sorted_b, sorted_b + 4 );
    std::list<int> std_merge_a ( sorted_a, sorted_a + 4 );
    std::list<int> std_merge_b ( sorted_b, sorted_b + 4 );

    ft_merge_a.merge ( ft_merge_b );
    std_merge_a.merge ( std_merge_b );
    if ( ft_merge_a.size ( ) != std_merge_a.size ( ) || ft_merge_b.empty ( ) != std_merge_b.empty ( ) || ft_merge_a.front ( ) != std_merge_a.front ( ) || ft_merge_a.back ( ) != std_merge_a.back ( ) ) {
        std::cout << "ERROR: list merge values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK merge" << std::endl;
    }

    ft::list<int> ft_merge_comp_a ( desc_a, desc_a + 4 );
    ft::list<int> ft_merge_comp_b ( desc_b, desc_b + 4 );
    std::list<int> std_merge_comp_a ( desc_a, desc_a + 4 );
    std::list<int> std_merge_comp_b ( desc_b, desc_b + 4 );

    ft_merge_comp_a.merge ( ft_merge_comp_b, reverse_less ( ) );
    std_merge_comp_a.merge ( std_merge_comp_b, reverse_less ( ) );
    if ( ft_merge_comp_a.size ( ) != std_merge_comp_a.size ( ) || ft_merge_comp_b.empty ( ) != std_merge_comp_b.empty ( ) || ft_merge_comp_a.front ( ) != std_merge_comp_a.front ( ) || ft_merge_comp_a.back ( ) != std_merge_comp_a.back ( ) ) {
        std::cout << "ERROR: list merge compare values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK merge compare" << std::endl;
    }

    ft::list<int> ft_sort ( values, values + 8 );
    std::list<int> std_sort ( values, values + 8 );

    ft_sort.sort ( );
    std_sort.sort ( );
    if ( ft_sort.size ( ) != std_sort.size ( ) || ft_sort.front ( ) != std_sort.front ( ) || ft_sort.back ( ) != std_sort.back ( ) ) {
        std::cout << "ERROR: list sort values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK sort" << std::endl;
    }

    ft::list<int> ft_sort_comp ( values, values + 8 );
    std::list<int> std_sort_comp ( values, values + 8 );

    ft_sort_comp.sort ( reverse_less ( ) );
    std_sort_comp.sort ( reverse_less ( ) );
    if ( ft_sort_comp.size ( ) != std_sort_comp.size ( ) || ft_sort_comp.front ( ) != std_sort_comp.front ( ) || ft_sort_comp.back ( ) != std_sort_comp.back ( ) ) {
        std::cout << "ERROR: list sort compare values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK sort compare" << std::endl;
    }

    ft::list<int> ft_reverse ( values, values + 8 );
    std::list<int> std_reverse ( values, values + 8 );

    ft_reverse.reverse ( );
    std_reverse.reverse ( );
    if ( ft_reverse.size ( ) != std_reverse.size ( ) || ft_reverse.front ( ) != std_reverse.front ( ) || ft_reverse.back ( ) != std_reverse.back ( ) ) {
        std::cout << "ERROR: list reverse values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK reverse" << std::endl;
    }

    ft::list<int> ft_cmp_a;
    ft::list<int> ft_cmp_b;
    std::list<int> std_cmp_a;
    std::list<int> std_cmp_b;

    ft_cmp_a.push_back ( 1 );
    ft_cmp_a.push_back ( 2 );
    ft_cmp_b.push_back ( 1 );
    ft_cmp_b.push_back ( 3 );
    std_cmp_a.push_back ( 1 );
    std_cmp_a.push_back ( 2 );
    std_cmp_b.push_back ( 1 );
    std_cmp_b.push_back ( 3 );
    if ( ( ft_cmp_a == ft_cmp_b ) != ( std_cmp_a == std_cmp_b ) || ( ft_cmp_a != ft_cmp_b ) != ( std_cmp_a != std_cmp_b ) || ( ft_cmp_a < ft_cmp_b ) != ( std_cmp_a < std_cmp_b ) || ( ft_cmp_a <= ft_cmp_b ) != ( std_cmp_a <= std_cmp_b ) || ( ft_cmp_a > ft_cmp_b ) != ( std_cmp_a > std_cmp_b ) || ( ft_cmp_a >= ft_cmp_b ) != ( std_cmp_a >= std_cmp_b ) ) {
        std::cout << "ERROR: list relational operator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK relational operators" << std::endl;
    }
}
