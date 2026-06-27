#include "multiset_test.hpp"

#include "../include/set.hpp"
#include <cstdlib>
#include <iostream>
#include <set>

static void check_multiset_values ( ft::multiset<int>& ft_set, std::multiset<int>& std_set, const char* test_name ) {
    ft::multiset<int>::iterator ft_it;
    std::multiset<int>::iterator std_it;

    if ( ft_set.size ( ) != std_set.size ( ) || ft_set.empty ( ) != std_set.empty ( ) ) {
        std::cout << "ERROR: multiset " << test_name << " size values do not match" << std::endl;
        std::exit ( 1 );
    }
    ft_it = ft_set.begin ( );
    std_it = std_set.begin ( );
    while ( ft_it != ft_set.end ( ) && std_it != std_set.end ( ) ) {
        if ( *ft_it != *std_it ) {
            std::cout << "ERROR: multiset " << test_name << " iterator values do not match" << std::endl;
            std::exit ( 1 );
        }
        ++ft_it;
        ++std_it;
    }
    if ( ft_it != ft_set.end ( ) || std_it != std_set.end ( ) ) {
        std::cout << "ERROR: multiset " << test_name << " end values do not match" << std::endl;
        std::exit ( 1 );
    }
}

void test_multiset ( ) {
    int values[7] = {4, 1, 9, 4, 2, 7, 4};
    int i;

    {
        ft::multiset<int>::key_type ft_key = 42;
        ft::multiset<int>::value_type ft_value = 42;
        std::multiset<int>::key_type std_key = 42;
        std::multiset<int>::value_type std_value = 42;

        if ( ft_key != std_key || ft_value != std_value ) {
            std::cout << "ERROR: multiset typedef values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK typedef" << std::endl;
        }
    }

    {
        ft::multiset<int> ft_default;
        std::multiset<int> std_default;

        if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
            std::cout << "ERROR: multiset default constructor values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK default constructor" << std::endl;
        }
    }

    {
        ft::multiset<int> ft_range ( values, values + 7 );
        std::multiset<int> std_range ( values, values + 7 );

        check_multiset_values ( ft_range, std_range, "range constructor" );
        std::cout << "OK range constructor" << std::endl;
    }

    {
        ft::multiset<int> ft_range ( values, values + 7 );
        std::multiset<int> std_range ( values, values + 7 );
        ft::multiset<int> ft_copy ( ft_range );
        std::multiset<int> std_copy ( std_range );

        check_multiset_values ( ft_copy, std_copy, "copy constructor" );
        std::cout << "OK copy constructor" << std::endl;
    }

    {
        ft::multiset<int> ft_range ( values, values + 7 );
        std::multiset<int> std_range ( values, values + 7 );
        ft::multiset<int> ft_operator;
        std::multiset<int> std_operator;

        ft_operator = ft_range;
        std_operator = std_range;
        check_multiset_values ( ft_operator, std_operator, "operator=" );
        std::cout << "OK operator=" << std::endl;
    }

    {
        ft::multiset<int> ft_data ( values, values + 7 );
        std::multiset<int> std_data ( values, values + 7 );
        ft::multiset<int>::allocator_type ft_alloc = ft_data.get_allocator ( );
        std::multiset<int>::allocator_type std_alloc = std_data.get_allocator ( );
        int* ft_alloc_ptr = ft_alloc.allocate ( 1 );
        int* std_alloc_ptr = std_alloc.allocate ( 1 );

        ft_alloc.construct ( ft_alloc_ptr, 42 );
        std_alloc.construct ( std_alloc_ptr, 42 );
        if ( *ft_alloc_ptr != *std_alloc_ptr ) {
            std::cout << "ERROR: multiset get_allocator values do not match" << std::endl;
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
        ft::multiset<int> ft_data ( values, values + 7 );
        std::multiset<int> std_data ( values, values + 7 );
        ft::multiset<int>::iterator ft_it = ft_data.begin ( );
        ft::multiset<int>::iterator ft_last = ft_data.end ( );
        std::multiset<int>::iterator std_it = std_data.begin ( );
        std::multiset<int>::iterator std_last = std_data.end ( );

        ++ft_it;
        ++std_it;
        --ft_last;
        --std_last;
        if ( *ft_it != *std_it || *ft_last != *std_last ) {
            std::cout << "ERROR: multiset iterator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK iterator" << std::endl;
        }
    }

    {
        ft::multiset<int> ft_data ( values, values + 7 );
        std::multiset<int> std_data ( values, values + 7 );
        ft::multiset<int>::reverse_iterator ft_rit = ft_data.rbegin ( );
        std::multiset<int>::reverse_iterator std_rit = std_data.rbegin ( );

        if ( *ft_rit != *std_rit ) {
            std::cout << "ERROR: multiset reverse iterator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK reverse iterator" << std::endl;
        }
    }

    {
        ft::multiset<int> ft_data ( values, values + 7 );
        std::multiset<int> std_data ( values, values + 7 );

        if ( ft_data.size ( ) != std_data.size ( ) || ft_data.empty ( ) != std_data.empty ( ) || ( ft_data.max_size ( ) > 0 ) != ( std_data.max_size ( ) > 0 ) ) {
            std::cout << "ERROR: multiset size values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK size max_size empty" << std::endl;
        }
    }

    {
        ft::multiset<int> ft_insert;
        std::multiset<int> std_insert;
        ft::multiset<int>::iterator ft_insert_result;
        std::multiset<int>::iterator std_insert_result;

        ft_insert_result = ft_insert.insert ( 5 );
        std_insert_result = std_insert.insert ( 5 );
        ft_insert.insert ( 5 );
        std_insert.insert ( 5 );
        if ( *ft_insert_result != *std_insert_result || ft_insert.count ( 5 ) != std_insert.count ( 5 ) ) {
            std::cout << "ERROR: multiset insert duplicate result does not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert duplicate" << std::endl;
        }
    }

    {
        ft::multiset<int> ft_insert_hint;
        std::multiset<int> std_insert_hint;
        ft::multiset<int>::iterator ft_hint_result;
        std::multiset<int>::iterator std_hint_result;

        ft_insert_hint.insert ( 5 );
        std_insert_hint.insert ( 5 );
        ft_hint_result = ft_insert_hint.insert ( ft_insert_hint.begin ( ), 1 );
        std_hint_result = std_insert_hint.insert ( std_insert_hint.begin ( ), 1 );
        if ( *ft_hint_result != *std_hint_result || ft_insert_hint.size ( ) != std_insert_hint.size ( ) ) {
            std::cout << "ERROR: multiset insert hint values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert hint" << std::endl;
        }
    }

    {
        ft::multiset<int> ft_insert_range;
        std::multiset<int> std_insert_range;

        ft_insert_range.insert ( values, values + 7 );
        std_insert_range.insert ( values, values + 7 );
        check_multiset_values ( ft_insert_range, std_insert_range, "insert range" );
        std::cout << "OK insert range" << std::endl;
    }

    {
        ft::multiset<int> ft_erase ( values, values + 7 );
        std::multiset<int> std_erase ( values, values + 7 );

        ft_erase.erase ( ft_erase.find ( 1 ) );
        std_erase.erase ( std_erase.find ( 1 ) );
        if ( ft_erase.erase ( 4 ) != std_erase.erase ( 4 ) || ft_erase.erase ( 99 ) != std_erase.erase ( 99 ) ) {
            std::cout << "ERROR: multiset erase result does not match" << std::endl;
            std::exit ( 1 );
        }
        check_multiset_values ( ft_erase, std_erase, "erase" );
        std::cout << "OK erase" << std::endl;
    }

    {
        ft::multiset<int> ft_erase_range ( values, values + 7 );
        std::multiset<int> std_erase_range ( values, values + 7 );

        ft_erase_range.erase ( ft_erase_range.begin ( ), ft_erase_range.find ( 7 ) );
        std_erase_range.erase ( std_erase_range.begin ( ), std_erase_range.find ( 7 ) );
        check_multiset_values ( ft_erase_range, std_erase_range, "erase range" );
        std::cout << "OK erase range" << std::endl;
    }

    {
        ft::multiset<int> ft_swap_a;
        ft::multiset<int> ft_swap_b;
        std::multiset<int> std_swap_a;
        std::multiset<int> std_swap_b;

        ft_swap_a.insert ( 1 );
        ft_swap_b.insert ( 8 );
        ft_swap_b.insert ( 8 );
        std_swap_a.insert ( 1 );
        std_swap_b.insert ( 8 );
        std_swap_b.insert ( 8 );
        ft_swap_a.swap ( ft_swap_b );
        std_swap_a.swap ( std_swap_b );
        check_multiset_values ( ft_swap_a, std_swap_a, "swap a" );
        ft_swap_b.clear ( );
        std_swap_b.clear ( );
        check_multiset_values ( ft_swap_b, std_swap_b, "clear" );
        std::cout << "OK swap clear" << std::endl;
    }

    {
        ft::multiset<int> ft_data ( values, values + 7 );
        std::multiset<int> std_data ( values, values + 7 );

        if ( ft_data.key_comp ( )( 1, 2 ) != std_data.key_comp ( )( 1, 2 ) || ft_data.value_comp ( )( 1, 2 ) != std_data.value_comp ( )( 1, 2 ) ) {
            std::cout << "ERROR: multiset compare values do not match" << std::endl;
            std::exit ( 1 );
        }
        if ( *ft_data.find ( 4 ) != *std_data.find ( 4 ) || ft_data.count ( 4 ) != std_data.count ( 4 ) ) {
            std::cout << "ERROR: multiset find count values do not match" << std::endl;
            std::exit ( 1 );
        }
        if ( *ft_data.lower_bound ( 3 ) != *std_data.lower_bound ( 3 ) || *ft_data.upper_bound ( 4 ) != *std_data.upper_bound ( 4 ) ) {
            std::cout << "ERROR: multiset bound values do not match" << std::endl;
            std::exit ( 1 );
        }
        if ( *ft_data.equal_range ( 4 ).first != *std_data.equal_range ( 4 ).first || *ft_data.equal_range ( 4 ).second != *std_data.equal_range ( 4 ).second ) {
            std::cout << "ERROR: multiset equal_range values do not match" << std::endl;
            std::exit ( 1 );
        }
        std::cout << "OK compare find count bounds" << std::endl;
    }

    {
        ft::multiset<int> ft_rel_a;
        ft::multiset<int> ft_rel_b;
        std::multiset<int> std_rel_a;
        std::multiset<int> std_rel_b;

        ft_rel_a.insert ( 1 );
        ft_rel_b.insert ( 2 );
        std_rel_a.insert ( 1 );
        std_rel_b.insert ( 2 );
        if ( ( ft_rel_a == ft_rel_b ) != ( std_rel_a == std_rel_b ) || ( ft_rel_a != ft_rel_b ) != ( std_rel_a != std_rel_b ) || ( ft_rel_a < ft_rel_b ) != ( std_rel_a < std_rel_b ) || ( ft_rel_a <= ft_rel_b ) != ( std_rel_a <= std_rel_b ) || ( ft_rel_a > ft_rel_b ) != ( std_rel_a > std_rel_b ) || ( ft_rel_a >= ft_rel_b ) != ( std_rel_a >= std_rel_b ) ) {
            std::cout << "ERROR: multiset relational operator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK relational operators" << std::endl;
        }
    }

    {
        ft::multiset<int> ft_rb;
        std::multiset<int> std_rb;

        i = 0;
        while ( i < 1000 ) {
            ft_rb.insert ( i % 25 );
            std_rb.insert ( i % 25 );
            ++i;
        }
        i = 0;
        while ( i < 25 ) {
            if ( ft_rb.erase ( i ) != std_rb.erase ( i ) ) {
                std::cout << "ERROR: multiset red black erase count does not match" << std::endl;
                std::exit ( 1 );
            }
            ++i;
        }
        check_multiset_values ( ft_rb, std_rb, "red black duplicate insert erase" );
        std::cout << "OK red black duplicate insert erase" << std::endl;
    }
}
