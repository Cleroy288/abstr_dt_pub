#include "set_test.hpp"

#include "../include/set.hpp"
#include <cstdlib>
#include <iostream>
#include <set>

static void check_set_values ( ft::set<int>& ft_set, std::set<int>& std_set, const char* test_name ) {
    ft::set<int>::iterator ft_it;
    std::set<int>::iterator std_it;

    if ( ft_set.size ( ) != std_set.size ( ) || ft_set.empty ( ) != std_set.empty ( ) ) {
        std::cout << "ERROR: set " << test_name << " size values do not match" << std::endl;
        std::exit ( 1 );
    }
    ft_it = ft_set.begin ( );
    std_it = std_set.begin ( );
    while ( ft_it != ft_set.end ( ) && std_it != std_set.end ( ) ) {
        if ( *ft_it != *std_it ) {
            std::cout << "ERROR: set " << test_name << " iterator values do not match" << std::endl;
            std::exit ( 1 );
        }
        ++ft_it;
        ++std_it;
    }
    if ( ft_it != ft_set.end ( ) || std_it != std_set.end ( ) ) {
        std::cout << "ERROR: set " << test_name << " end values do not match" << std::endl;
        std::exit ( 1 );
    }
}

void test_set ( ) {
    int values[6] = {4, 1, 9, 2, 7, 4};
    int i;

    {
        ft::set<int>::key_type ft_key = 42;
        ft::set<int>::value_type ft_value = 42;
        std::set<int>::key_type std_key = 42;
        std::set<int>::value_type std_value = 42;

        if ( ft_key != std_key || ft_value != std_value ) {
            std::cout << "ERROR: set typedef values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK typedef" << std::endl;
        }
    }

    {
        ft::set<int> ft_default;
        std::set<int> std_default;

        if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
            std::cout << "ERROR: set default constructor values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK default constructor" << std::endl;
        }
    }

    {
        ft::set<int> ft_range ( values, values + 6 );
        std::set<int> std_range ( values, values + 6 );

        check_set_values ( ft_range, std_range, "range constructor" );
        std::cout << "OK range constructor" << std::endl;
    }

    {
        ft::set<int> ft_range ( values, values + 6 );
        std::set<int> std_range ( values, values + 6 );
        ft::set<int> ft_copy ( ft_range );
        std::set<int> std_copy ( std_range );

        check_set_values ( ft_copy, std_copy, "copy constructor" );
        std::cout << "OK copy constructor" << std::endl;
    }

    {
        ft::set<int> ft_range ( values, values + 6 );
        std::set<int> std_range ( values, values + 6 );
        ft::set<int> ft_operator;
        std::set<int> std_operator;

        ft_operator = ft_range;
        std_operator = std_range;
        check_set_values ( ft_operator, std_operator, "operator=" );
        std::cout << "OK operator=" << std::endl;
    }

    {
        ft::set<int> ft_data ( values, values + 6 );
        std::set<int> std_data ( values, values + 6 );
        ft::set<int>::allocator_type ft_alloc = ft_data.get_allocator ( );
        std::set<int>::allocator_type std_alloc = std_data.get_allocator ( );
        int* ft_alloc_ptr = ft_alloc.allocate ( 1 );
        int* std_alloc_ptr = std_alloc.allocate ( 1 );

        ft_alloc.construct ( ft_alloc_ptr, 42 );
        std_alloc.construct ( std_alloc_ptr, 42 );
        if ( *ft_alloc_ptr != *std_alloc_ptr ) {
            std::cout << "ERROR: set get_allocator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK get_allocator" << std::endl;
        }
        ft_alloc.destroy ( ft_alloc_ptr );
        std_alloc.destroy ( std_alloc_ptr );
        ft_alloc.deallocate ( ft_alloc_ptr, 1 );
        std_alloc.deallocate ( std_alloc_ptr, 1 );
    }

    {
        ft::set<int> ft_data ( values, values + 6 );
        std::set<int> std_data ( values, values + 6 );
        ft::set<int>::iterator ft_it = ft_data.begin ( );
        ft::set<int>::iterator ft_last = ft_data.end ( );
        std::set<int>::iterator std_it = std_data.begin ( );
        std::set<int>::iterator std_last = std_data.end ( );

        ++ft_it;
        ++std_it;
        --ft_last;
        --std_last;
        if ( *ft_it != *std_it || *ft_last != *std_last ) {
            std::cout << "ERROR: set iterator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK iterator" << std::endl;
        }
    }

    {
        ft::set<int> ft_data ( values, values + 6 );
        std::set<int> std_data ( values, values + 6 );
        ft::set<int>::reverse_iterator ft_rit = ft_data.rbegin ( );
        std::set<int>::reverse_iterator std_rit = std_data.rbegin ( );

        if ( *ft_rit != *std_rit ) {
            std::cout << "ERROR: set reverse iterator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK reverse iterator" << std::endl;
        }
    }

    {
        ft::set<int> ft_data ( values, values + 6 );
        std::set<int> std_data ( values, values + 6 );

        if ( ft_data.size ( ) != std_data.size ( ) || ft_data.empty ( ) != std_data.empty ( ) || ( ft_data.max_size ( ) > 0 ) != ( std_data.max_size ( ) > 0 ) ) {
            std::cout << "ERROR: set size values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK size max_size empty" << std::endl;
        }
    }

    {
        ft::set<int> ft_insert_single;
        std::set<int> std_insert_single;
        ft::pair<ft::set<int>::iterator, bool> ft_insert_result;
        std::pair<std::set<int>::iterator, bool> std_insert_result;

        ft_insert_result = ft_insert_single.insert ( 5 );
        std_insert_result = std_insert_single.insert ( 5 );
        if ( ft_insert_result.second != std_insert_result.second || *ft_insert_result.first != *std_insert_result.first ) {
            std::cout << "ERROR: set insert single result does not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert single" << std::endl;
        }
    }

    {
        ft::set<int> ft_insert_duplicate;
        std::set<int> std_insert_duplicate;
        ft::pair<ft::set<int>::iterator, bool> ft_insert_result;
        std::pair<std::set<int>::iterator, bool> std_insert_result;

        ft_insert_duplicate.insert ( 5 );
        std_insert_duplicate.insert ( 5 );
        ft_insert_result = ft_insert_duplicate.insert ( 5 );
        std_insert_result = std_insert_duplicate.insert ( 5 );
        if ( ft_insert_result.second != std_insert_result.second || ft_insert_duplicate.size ( ) != std_insert_duplicate.size ( ) ) {
            std::cout << "ERROR: set insert duplicate result does not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert duplicate" << std::endl;
        }
    }

    {
        ft::set<int> ft_insert_hint;
        std::set<int> std_insert_hint;
        ft::set<int>::iterator ft_hint_result;
        std::set<int>::iterator std_hint_result;

        ft_insert_hint.insert ( 5 );
        std_insert_hint.insert ( 5 );
        ft_hint_result = ft_insert_hint.insert ( ft_insert_hint.begin ( ), 1 );
        std_hint_result = std_insert_hint.insert ( std_insert_hint.begin ( ), 1 );
        if ( *ft_hint_result != *std_hint_result || ft_insert_hint.size ( ) != std_insert_hint.size ( ) ) {
            std::cout << "ERROR: set insert hint values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert hint" << std::endl;
        }
    }

    {
        ft::set<int> ft_insert_range;
        std::set<int> std_insert_range;

        ft_insert_range.insert ( values, values + 6 );
        std_insert_range.insert ( values, values + 6 );
        check_set_values ( ft_insert_range, std_insert_range, "insert range" );
        std::cout << "OK insert range" << std::endl;
    }

    {
        ft::set<int> ft_erase_iterator ( values, values + 6 );
        std::set<int> std_erase_iterator ( values, values + 6 );

        ft_erase_iterator.erase ( ft_erase_iterator.find ( 4 ) );
        std_erase_iterator.erase ( std_erase_iterator.find ( 4 ) );
        check_set_values ( ft_erase_iterator, std_erase_iterator, "erase iterator" );
        std::cout << "OK erase iterator" << std::endl;
    }

    {
        ft::set<int> ft_erase_key ( values, values + 6 );
        std::set<int> std_erase_key ( values, values + 6 );

        if ( ft_erase_key.erase ( 9 ) != std_erase_key.erase ( 9 ) || ft_erase_key.erase ( 99 ) != std_erase_key.erase ( 99 ) ) {
            std::cout << "ERROR: set erase key result does not match" << std::endl;
            std::exit ( 1 );
        }
        check_set_values ( ft_erase_key, std_erase_key, "erase key" );
        std::cout << "OK erase key" << std::endl;
    }

    {
        ft::set<int> ft_erase_range ( values, values + 6 );
        std::set<int> std_erase_range ( values, values + 6 );

        ft_erase_range.erase ( ft_erase_range.begin ( ), ft_erase_range.find ( 7 ) );
        std_erase_range.erase ( std_erase_range.begin ( ), std_erase_range.find ( 7 ) );
        check_set_values ( ft_erase_range, std_erase_range, "erase range" );
        std::cout << "OK erase range" << std::endl;
    }

    {
        ft::set<int> ft_swap_a;
        ft::set<int> ft_swap_b;
        std::set<int> std_swap_a;
        std::set<int> std_swap_b;

        ft_swap_a.insert ( 1 );
        ft_swap_b.insert ( 8 );
        ft_swap_b.insert ( 9 );
        std_swap_a.insert ( 1 );
        std_swap_b.insert ( 8 );
        std_swap_b.insert ( 9 );
        ft_swap_a.swap ( ft_swap_b );
        std_swap_a.swap ( std_swap_b );
        check_set_values ( ft_swap_a, std_swap_a, "swap a" );
        check_set_values ( ft_swap_b, std_swap_b, "swap b" );
        std::cout << "OK swap" << std::endl;
    }

    {
        ft::set<int> ft_clear ( values, values + 6 );
        std::set<int> std_clear ( values, values + 6 );

        ft_clear.clear ( );
        std_clear.clear ( );
        check_set_values ( ft_clear, std_clear, "clear" );
        std::cout << "OK clear" << std::endl;
    }

    {
        ft::set<int> ft_data ( values, values + 6 );
        std::set<int> std_data ( values, values + 6 );

        if ( ft_data.key_comp ( )( 1, 2 ) != std_data.key_comp ( )( 1, 2 ) || ft_data.value_comp ( )( 1, 2 ) != std_data.value_comp ( )( 1, 2 ) ) {
            std::cout << "ERROR: set compare values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK key_comp value_comp" << std::endl;
        }
    }

    {
        ft::set<int> ft_data ( values, values + 6 );
        std::set<int> std_data ( values, values + 6 );

        if ( *ft_data.find ( 7 ) != *std_data.find ( 7 ) || ft_data.count ( 7 ) != std_data.count ( 7 ) || ft_data.count ( 99 ) != std_data.count ( 99 ) ) {
            std::cout << "ERROR: set find count values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK find count" << std::endl;
        }
    }

    {
        ft::set<int> ft_data ( values, values + 6 );
        std::set<int> std_data ( values, values + 6 );

        if ( *ft_data.lower_bound ( 3 ) != *std_data.lower_bound ( 3 ) || *ft_data.upper_bound ( 4 ) != *std_data.upper_bound ( 4 ) ) {
            std::cout << "ERROR: set bound values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK lower_bound upper_bound" << std::endl;
        }
    }

    {
        ft::set<int> ft_data ( values, values + 6 );
        std::set<int> std_data ( values, values + 6 );
        ft::pair<ft::set<int>::iterator, ft::set<int>::iterator> ft_equal_range;
        std::pair<std::set<int>::iterator, std::set<int>::iterator> std_equal_range;

        ft_equal_range = ft_data.equal_range ( 4 );
        std_equal_range = std_data.equal_range ( 4 );
        if ( *ft_equal_range.first != *std_equal_range.first || *ft_equal_range.second != *std_equal_range.second ) {
            std::cout << "ERROR: set equal_range values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK equal_range" << std::endl;
        }
    }

    {
        ft::set<int> ft_rel_a;
        ft::set<int> ft_rel_b;
        std::set<int> std_rel_a;
        std::set<int> std_rel_b;

        ft_rel_a.insert ( 1 );
        ft_rel_b.insert ( 2 );
        std_rel_a.insert ( 1 );
        std_rel_b.insert ( 2 );
        if ( ( ft_rel_a == ft_rel_b ) != ( std_rel_a == std_rel_b ) || ( ft_rel_a != ft_rel_b ) != ( std_rel_a != std_rel_b ) || ( ft_rel_a < ft_rel_b ) != ( std_rel_a < std_rel_b ) || ( ft_rel_a <= ft_rel_b ) != ( std_rel_a <= std_rel_b ) || ( ft_rel_a > ft_rel_b ) != ( std_rel_a > std_rel_b ) || ( ft_rel_a >= ft_rel_b ) != ( std_rel_a >= std_rel_b ) ) {
            std::cout << "ERROR: set relational operator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK relational operators" << std::endl;
        }
    }

    {
        ft::set<int> ft_rb;
        std::set<int> std_rb;

        i = 0;
        while ( i < 2000 ) {
            ft_rb.insert ( i );
            std_rb.insert ( i );
            ++i;
        }
        i = 0;
        while ( i < 2000 ) {
            ft_rb.erase ( i );
            std_rb.erase ( i );
            ++i;
        }
        check_set_values ( ft_rb, std_rb, "red black ordered insert erase" );
        std::cout << "OK red black ordered insert erase" << std::endl;
    }
}
