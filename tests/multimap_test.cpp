#include "multimap_test.hpp"

#include "../include/map.hpp"
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>

static void check_multimap_values ( ft::multimap<int, std::string>& ft_map, std::multimap<int, std::string>& std_map, const char* test_name ) {
    ft::multimap<int, std::string>::iterator ft_it;
    std::multimap<int, std::string>::iterator std_it;

    if ( ft_map.size ( ) != std_map.size ( ) || ft_map.empty ( ) != std_map.empty ( ) ) {
        std::cout << "ERROR: multimap " << test_name << " size values do not match" << std::endl;
        std::exit ( 1 );
    }
    ft_it = ft_map.begin ( );
    std_it = std_map.begin ( );
    while ( ft_it != ft_map.end ( ) && std_it != std_map.end ( ) ) {
        if ( ft_it->first != std_it->first || ft_it->second != std_it->second ) {
            std::cout << "ERROR: multimap " << test_name << " iterator values do not match" << std::endl;
            std::exit ( 1 );
        }
        ++ft_it;
        ++std_it;
    }
    if ( ft_it != ft_map.end ( ) || std_it != std_map.end ( ) ) {
        std::cout << "ERROR: multimap " << test_name << " end values do not match" << std::endl;
        std::exit ( 1 );
    }
}

void test_multimap ( ) {
    ft::pair<const int, std::string> ft_values[6] = {
        ft::make_pair ( 4, std::string ( "four" ) ),
        ft::make_pair ( 1, std::string ( "one" ) ),
        ft::make_pair ( 4, std::string ( "four again" ) ),
        ft::make_pair ( 2, std::string ( "two" ) ),
        ft::make_pair ( 7, std::string ( "seven" ) ),
        ft::make_pair ( 4, std::string ( "four last" ) )
    };
    std::pair<const int, std::string> std_values[6] = {
        std::make_pair ( 4, std::string ( "four" ) ),
        std::make_pair ( 1, std::string ( "one" ) ),
        std::make_pair ( 4, std::string ( "four again" ) ),
        std::make_pair ( 2, std::string ( "two" ) ),
        std::make_pair ( 7, std::string ( "seven" ) ),
        std::make_pair ( 4, std::string ( "four last" ) )
    };
    int i;

    {
        ft::multimap<int, std::string>::key_type ft_key = 42;
        ft::multimap<int, std::string>::mapped_type ft_mapped = "value";
        ft::multimap<int, std::string>::value_type ft_value ( 42, "value" );
        std::multimap<int, std::string>::key_type std_key = 42;
        std::multimap<int, std::string>::mapped_type std_mapped = "value";
        std::multimap<int, std::string>::value_type std_value ( 42, "value" );

        if ( ft_key != std_key || ft_mapped != std_mapped || ft_value.first != std_value.first || ft_value.second != std_value.second ) {
            std::cout << "ERROR: multimap typedef values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK typedef" << std::endl;
        }
    }

    {
        ft::multimap<int, std::string> ft_default;
        std::multimap<int, std::string> std_default;

        if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
            std::cout << "ERROR: multimap default constructor values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK default constructor" << std::endl;
        }
    }

    {
        ft::multimap<int, std::string> ft_range ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_range ( std_values, std_values + 6 );

        check_multimap_values ( ft_range, std_range, "range constructor" );
        std::cout << "OK range constructor" << std::endl;
    }

    {
        ft::multimap<int, std::string> ft_range ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_range ( std_values, std_values + 6 );
        ft::multimap<int, std::string> ft_copy ( ft_range );
        std::multimap<int, std::string> std_copy ( std_range );

        check_multimap_values ( ft_copy, std_copy, "copy constructor" );
        std::cout << "OK copy constructor" << std::endl;
    }

    {
        ft::multimap<int, std::string> ft_range ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_range ( std_values, std_values + 6 );
        ft::multimap<int, std::string> ft_operator;
        std::multimap<int, std::string> std_operator;

        ft_operator = ft_range;
        std_operator = std_range;
        check_multimap_values ( ft_operator, std_operator, "operator=" );
        std::cout << "OK operator=" << std::endl;
    }

    {
        ft::multimap<int, std::string> ft_data ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_data ( std_values, std_values + 6 );
        ft::multimap<int, std::string>::allocator_type ft_alloc = ft_data.get_allocator ( );
        std::multimap<int, std::string>::allocator_type std_alloc = std_data.get_allocator ( );
        ft::multimap<int, std::string>::value_type* ft_alloc_ptr = ft_alloc.allocate ( 1 );
        std::multimap<int, std::string>::value_type* std_alloc_ptr = std_alloc.allocate ( 1 );

        ft_alloc.construct ( ft_alloc_ptr, ft::multimap<int, std::string>::value_type ( 3, "three" ) );
        std_alloc.construct ( std_alloc_ptr, std::multimap<int, std::string>::value_type ( 3, "three" ) );
        if ( ft_alloc_ptr->first != std_alloc_ptr->first || ft_alloc_ptr->second != std_alloc_ptr->second ) {
            std::cout << "ERROR: multimap get_allocator values do not match" << std::endl;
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
        ft::multimap<int, std::string> ft_data ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_data ( std_values, std_values + 6 );
        ft::multimap<int, std::string>::iterator ft_it = ft_data.begin ( );
        std::multimap<int, std::string>::iterator std_it = std_data.begin ( );

        ++ft_it;
        ++std_it;
        if ( ft_it->first != std_it->first || ft_it->second != std_it->second || ( --ft_data.end ( ) )->first != ( --std_data.end ( ) )->first ) {
            std::cout << "ERROR: multimap iterator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK iterator" << std::endl;
        }
    }

    {
        ft::multimap<int, std::string> ft_data ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_data ( std_values, std_values + 6 );
        ft::multimap<int, std::string>::reverse_iterator ft_rit = ft_data.rbegin ( );
        std::multimap<int, std::string>::reverse_iterator std_rit = std_data.rbegin ( );

        if ( ft_rit->first != std_rit->first || ft_rit->second != std_rit->second ) {
            std::cout << "ERROR: multimap reverse iterator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK reverse iterator" << std::endl;
        }
    }

    {
        ft::multimap<int, std::string> ft_data ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_data ( std_values, std_values + 6 );

        if ( ft_data.size ( ) != std_data.size ( ) || ft_data.empty ( ) != std_data.empty ( ) || ( ft_data.max_size ( ) > 0 ) != ( std_data.max_size ( ) > 0 ) ) {
            std::cout << "ERROR: multimap size values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK size max_size empty" << std::endl;
        }
    }

    {
        ft::multimap<int, std::string> ft_insert;
        std::multimap<int, std::string> std_insert;
        ft::multimap<int, std::string>::iterator ft_insert_result;
        std::multimap<int, std::string>::iterator std_insert_result;

        ft_insert_result = ft_insert.insert ( ft::make_pair ( 5, std::string ( "five" ) ) );
        std_insert_result = std_insert.insert ( std::make_pair ( 5, std::string ( "five" ) ) );
        ft_insert.insert ( ft::make_pair ( 5, std::string ( "five again" ) ) );
        std_insert.insert ( std::make_pair ( 5, std::string ( "five again" ) ) );
        if ( ft_insert_result->first != std_insert_result->first || ft_insert.count ( 5 ) != std_insert.count ( 5 ) ) {
            std::cout << "ERROR: multimap insert duplicate result does not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert duplicate" << std::endl;
        }
    }

    {
        ft::multimap<int, std::string> ft_insert_hint;
        std::multimap<int, std::string> std_insert_hint;
        ft::multimap<int, std::string>::iterator ft_hint_result;
        std::multimap<int, std::string>::iterator std_hint_result;

        ft_insert_hint.insert ( ft::make_pair ( 5, std::string ( "five" ) ) );
        std_insert_hint.insert ( std::make_pair ( 5, std::string ( "five" ) ) );
        ft_hint_result = ft_insert_hint.insert ( ft_insert_hint.begin ( ), ft::make_pair ( 1, std::string ( "one" ) ) );
        std_hint_result = std_insert_hint.insert ( std_insert_hint.begin ( ), std::make_pair ( 1, std::string ( "one" ) ) );
        if ( ft_hint_result->first != std_hint_result->first || ft_insert_hint.size ( ) != std_insert_hint.size ( ) ) {
            std::cout << "ERROR: multimap insert hint values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert hint" << std::endl;
        }
    }

    {
        ft::multimap<int, std::string> ft_insert_range;
        std::multimap<int, std::string> std_insert_range;

        ft_insert_range.insert ( ft_values, ft_values + 6 );
        std_insert_range.insert ( std_values, std_values + 6 );
        check_multimap_values ( ft_insert_range, std_insert_range, "insert range" );
        std::cout << "OK insert range" << std::endl;
    }

    {
        ft::multimap<int, std::string> ft_erase ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_erase ( std_values, std_values + 6 );

        ft_erase.erase ( ft_erase.find ( 1 ) );
        std_erase.erase ( std_erase.find ( 1 ) );
        if ( ft_erase.erase ( 4 ) != std_erase.erase ( 4 ) || ft_erase.erase ( 99 ) != std_erase.erase ( 99 ) ) {
            std::cout << "ERROR: multimap erase result does not match" << std::endl;
            std::exit ( 1 );
        }
        check_multimap_values ( ft_erase, std_erase, "erase" );
        std::cout << "OK erase" << std::endl;
    }

    {
        ft::multimap<int, std::string> ft_erase_range ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_erase_range ( std_values, std_values + 6 );

        ft_erase_range.erase ( ft_erase_range.begin ( ), ft_erase_range.find ( 7 ) );
        std_erase_range.erase ( std_erase_range.begin ( ), std_erase_range.find ( 7 ) );
        check_multimap_values ( ft_erase_range, std_erase_range, "erase range" );
        std::cout << "OK erase range" << std::endl;
    }

    {
        ft::multimap<int, std::string> ft_swap_a;
        ft::multimap<int, std::string> ft_swap_b;
        std::multimap<int, std::string> std_swap_a;
        std::multimap<int, std::string> std_swap_b;

        ft_swap_a.insert ( ft::make_pair ( 1, std::string ( "one" ) ) );
        ft_swap_b.insert ( ft::make_pair ( 8, std::string ( "eight" ) ) );
        ft_swap_b.insert ( ft::make_pair ( 8, std::string ( "eight again" ) ) );
        std_swap_a.insert ( std::make_pair ( 1, std::string ( "one" ) ) );
        std_swap_b.insert ( std::make_pair ( 8, std::string ( "eight" ) ) );
        std_swap_b.insert ( std::make_pair ( 8, std::string ( "eight again" ) ) );
        ft_swap_a.swap ( ft_swap_b );
        std_swap_a.swap ( std_swap_b );
        check_multimap_values ( ft_swap_a, std_swap_a, "swap a" );
        ft_swap_b.clear ( );
        std_swap_b.clear ( );
        check_multimap_values ( ft_swap_b, std_swap_b, "clear" );
        std::cout << "OK swap clear" << std::endl;
    }

    {
        ft::multimap<int, std::string> ft_data ( ft_values, ft_values + 6 );
        std::multimap<int, std::string> std_data ( std_values, std_values + 6 );

        if ( ft_data.key_comp ( )( 1, 2 ) != std_data.key_comp ( )( 1, 2 ) || ft_data.value_comp ( )( *ft_data.begin ( ), *( ft_data.begin ( ) ) ) != std_data.value_comp ( )( *std_data.begin ( ), *( std_data.begin ( ) ) ) ) {
            std::cout << "ERROR: multimap compare values do not match" << std::endl;
            std::exit ( 1 );
        }
        if ( ft_data.find ( 4 )->first != std_data.find ( 4 )->first || ft_data.count ( 4 ) != std_data.count ( 4 ) ) {
            std::cout << "ERROR: multimap find count values do not match" << std::endl;
            std::exit ( 1 );
        }
        if ( ft_data.lower_bound ( 3 )->first != std_data.lower_bound ( 3 )->first || ft_data.upper_bound ( 4 )->first != std_data.upper_bound ( 4 )->first ) {
            std::cout << "ERROR: multimap bound values do not match" << std::endl;
            std::exit ( 1 );
        }
        if ( ft_data.equal_range ( 4 ).first->first != std_data.equal_range ( 4 ).first->first || ft_data.equal_range ( 4 ).second->first != std_data.equal_range ( 4 ).second->first ) {
            std::cout << "ERROR: multimap equal_range values do not match" << std::endl;
            std::exit ( 1 );
        }
        std::cout << "OK compare find count bounds" << std::endl;
    }

    {
        ft::multimap<int, std::string> ft_rel_a;
        ft::multimap<int, std::string> ft_rel_b;
        std::multimap<int, std::string> std_rel_a;
        std::multimap<int, std::string> std_rel_b;

        ft_rel_a.insert ( ft::make_pair ( 1, std::string ( "one" ) ) );
        ft_rel_b.insert ( ft::make_pair ( 2, std::string ( "two" ) ) );
        std_rel_a.insert ( std::make_pair ( 1, std::string ( "one" ) ) );
        std_rel_b.insert ( std::make_pair ( 2, std::string ( "two" ) ) );
        if ( ( ft_rel_a == ft_rel_b ) != ( std_rel_a == std_rel_b ) || ( ft_rel_a != ft_rel_b ) != ( std_rel_a != std_rel_b ) || ( ft_rel_a < ft_rel_b ) != ( std_rel_a < std_rel_b ) || ( ft_rel_a <= ft_rel_b ) != ( std_rel_a <= std_rel_b ) || ( ft_rel_a > ft_rel_b ) != ( std_rel_a > std_rel_b ) || ( ft_rel_a >= ft_rel_b ) != ( std_rel_a >= std_rel_b ) ) {
            std::cout << "ERROR: multimap relational operator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK relational operators" << std::endl;
        }
    }

    {
        ft::multimap<int, std::string> ft_rb;
        std::multimap<int, std::string> std_rb;

        i = 0;
        while ( i < 1000 ) {
            ft_rb.insert ( ft::make_pair ( i % 25, std::string ( "value" ) ) );
            std_rb.insert ( std::make_pair ( i % 25, std::string ( "value" ) ) );
            ++i;
        }
        i = 0;
        while ( i < 25 ) {
            if ( ft_rb.erase ( i ) != std_rb.erase ( i ) ) {
                std::cout << "ERROR: multimap red black erase count does not match" << std::endl;
                std::exit ( 1 );
            }
            ++i;
        }
        check_multimap_values ( ft_rb, std_rb, "red black duplicate insert erase" );
        std::cout << "OK red black duplicate insert erase" << std::endl;
    }
}
