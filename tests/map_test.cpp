#include "map_test.hpp"

#include "../include/map.hpp"
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>

static void check_map_values ( ft::map<int, std::string>& ft_map, std::map<int, std::string>& std_map, const char* test_name ) {
    ft::map<int, std::string>::iterator ft_it;
    std::map<int, std::string>::iterator std_it;

    if ( ft_map.size ( ) != std_map.size ( ) || ft_map.empty ( ) != std_map.empty ( ) ) {
        std::cout << "ERROR: map " << test_name << " size values do not match" << std::endl;
        std::exit ( 1 );
    }
    ft_it = ft_map.begin ( );
    std_it = std_map.begin ( );
    while ( ft_it != ft_map.end ( ) && std_it != std_map.end ( ) ) {
        if ( ft_it->first != std_it->first || ft_it->second != std_it->second ) {
            std::cout << "ERROR: map " << test_name << " iterator values do not match" << std::endl;
            std::exit ( 1 );
        }
        ++ft_it;
        ++std_it;
    }
    if ( ft_it != ft_map.end ( ) || std_it != std_map.end ( ) ) {
        std::cout << "ERROR: map " << test_name << " end values do not match" << std::endl;
        std::exit ( 1 );
    }
}

void test_map ( ) {
    ft::pair<const int, std::string> ft_values[5] = {
        ft::make_pair ( 4, std::string ( "four" ) ),
        ft::make_pair ( 1, std::string ( "one" ) ),
        ft::make_pair ( 9, std::string ( "nine" ) ),
        ft::make_pair ( 2, std::string ( "two" ) ),
        ft::make_pair ( 7, std::string ( "seven" ) )
    };
    std::pair<const int, std::string> std_values[5] = {
        std::make_pair ( 4, std::string ( "four" ) ),
        std::make_pair ( 1, std::string ( "one" ) ),
        std::make_pair ( 9, std::string ( "nine" ) ),
        std::make_pair ( 2, std::string ( "two" ) ),
        std::make_pair ( 7, std::string ( "seven" ) )
    };
    int i;

    ft::map<int, std::string>::key_type ft_key = 42;
    ft::map<int, std::string>::mapped_type ft_mapped = "value";
    ft::map<int, std::string>::value_type ft_value ( 42, "value" );
    std::map<int, std::string>::key_type std_key = 42;
    std::map<int, std::string>::mapped_type std_mapped = "value";
    std::map<int, std::string>::value_type std_value ( 42, "value" );

    if ( ft_key != std_key || ft_mapped != std_mapped || ft_value.first != std_value.first || ft_value.second != std_value.second ) {
        std::cout << "ERROR: map typedef values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK typedef" << std::endl;
    }

    ft::map<int, std::string> ft_default;
    std::map<int, std::string> std_default;

    if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
        std::cout << "ERROR: map default constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK default constructor" << std::endl;
    }

    ft::map<int, std::string> ft_range ( ft_values, ft_values + 5 );
    std::map<int, std::string> std_range ( std_values, std_values + 5 );

    check_map_values ( ft_range, std_range, "range constructor" );
    std::cout << "OK range constructor" << std::endl;

    ft::map<int, std::string> ft_copy ( ft_range );
    std::map<int, std::string> std_copy ( std_range );

    check_map_values ( ft_copy, std_copy, "copy constructor" );
    std::cout << "OK copy constructor" << std::endl;

    ft::map<int, std::string> ft_operator;
    std::map<int, std::string> std_operator;

    ft_operator = ft_copy;
    std_operator = std_copy;
    check_map_values ( ft_operator, std_operator, "operator=" );
    std::cout << "OK operator=" << std::endl;

    ft::map<int, std::string>::allocator_type ft_alloc = ft_range.get_allocator ( );
    std::map<int, std::string>::allocator_type std_alloc = std_range.get_allocator ( );
    ft::map<int, std::string>::value_type* ft_alloc_ptr = ft_alloc.allocate ( 1 );
    std::map<int, std::string>::value_type* std_alloc_ptr = std_alloc.allocate ( 1 );

    ft_alloc.construct ( ft_alloc_ptr, ft::map<int, std::string>::value_type ( 3, "three" ) );
    std_alloc.construct ( std_alloc_ptr, std::map<int, std::string>::value_type ( 3, "three" ) );
    if ( ft_alloc_ptr->first != std_alloc_ptr->first || ft_alloc_ptr->second != std_alloc_ptr->second ) {
        std::cout << "ERROR: map get_allocator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK get_allocator" << std::endl;
    }
    ft_alloc.destroy ( ft_alloc_ptr );
    std_alloc.destroy ( std_alloc_ptr );
    ft_alloc.deallocate ( ft_alloc_ptr, 1 );
    std_alloc.deallocate ( std_alloc_ptr, 1 );

    ft::map<int, std::string>::iterator ft_it = ft_range.begin ( );
    std::map<int, std::string>::iterator std_it = std_range.begin ( );

    ++ft_it;
    ++std_it;
    if ( ft_it->first != std_it->first || ft_it->second != std_it->second || ( --ft_range.end ( ) )->first != ( --std_range.end ( ) )->first ) {
        std::cout << "ERROR: map iterator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK iterator" << std::endl;
    }

    ft::map<int, std::string>::iterator ft_mutable_iterator = ft_range.begin ( );
    ft::map<int, std::string>::const_iterator ft_readonly_iterator = ft_mutable_iterator;

    if ( !( ft_mutable_iterator == ft_readonly_iterator ) || !( ft_readonly_iterator == ft_mutable_iterator ) ) {
        std::cout << "ERROR: map mixed iterator comparisons do not work" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK mixed iterator comparisons" << std::endl;
    }

    ft::map<int, std::string>::reverse_iterator ft_rit = ft_range.rbegin ( );
    std::map<int, std::string>::reverse_iterator std_rit = std_range.rbegin ( );

    if ( ft_rit->first != std_rit->first || ft_rit->second != std_rit->second ) {
        std::cout << "ERROR: map reverse iterator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK reverse iterator" << std::endl;
    }

    if ( ft_range.size ( ) != std_range.size ( ) || ft_range.empty ( ) != std_range.empty ( ) || ( ft_range.max_size ( ) > 0 ) != ( std_range.max_size ( ) > 0 ) ) {
        std::cout << "ERROR: map size values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK size max_size empty" << std::endl;
    }

    ft::map<int, std::string> ft_access;
    std::map<int, std::string> std_access;

    ft_access[4] = "four";
    ft_access[1] = "one";
    ft_access[4] = "FOUR";
    std_access[4] = "four";
    std_access[1] = "one";
    std_access[4] = "FOUR";
    check_map_values ( ft_access, std_access, "operator[]" );
    std::cout << "OK operator[]" << std::endl;

    ft::map<int, std::string> ft_insert_single;
    std::map<int, std::string> std_insert_single;
    ft::pair<ft::map<int, std::string>::iterator, bool> ft_insert_result;
    std::pair<std::map<int, std::string>::iterator, bool> std_insert_result;

    ft_insert_result = ft_insert_single.insert ( ft::make_pair ( 5, std::string ( "five" ) ) );
    std_insert_result = std_insert_single.insert ( std::make_pair ( 5, std::string ( "five" ) ) );
    if ( ft_insert_result.second != std_insert_result.second || ft_insert_result.first->first != std_insert_result.first->first ) {
        std::cout << "ERROR: map insert single result does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert single" << std::endl;
    }

    ft_insert_result = ft_insert_single.insert ( ft::make_pair ( 5, std::string ( "new" ) ) );
    std_insert_result = std_insert_single.insert ( std::make_pair ( 5, std::string ( "new" ) ) );
    if ( ft_insert_result.second != std_insert_result.second || ft_insert_single[5] != std_insert_single[5] ) {
        std::cout << "ERROR: map insert duplicate result does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert duplicate" << std::endl;
    }

    ft::map<int, std::string>::iterator ft_hint_result;
    std::map<int, std::string>::iterator std_hint_result;

    ft_hint_result = ft_insert_single.insert ( ft_insert_single.begin ( ), ft::make_pair ( 1, std::string ( "one" ) ) );
    std_hint_result = std_insert_single.insert ( std_insert_single.begin ( ), std::make_pair ( 1, std::string ( "one" ) ) );
    if ( ft_hint_result->first != std_hint_result->first || ft_insert_single.size ( ) != std_insert_single.size ( ) ) {
        std::cout << "ERROR: map insert hint values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert hint" << std::endl;
    }

    ft::map<int, std::string> ft_insert_range;
    std::map<int, std::string> std_insert_range;

    ft_insert_range.insert ( ft_values, ft_values + 5 );
    std_insert_range.insert ( std_values, std_values + 5 );
    check_map_values ( ft_insert_range, std_insert_range, "insert range" );
    std::cout << "OK insert range" << std::endl;

    ft::map<int, std::string> ft_erase_iterator ( ft_values, ft_values + 5 );
    std::map<int, std::string> std_erase_iterator ( std_values, std_values + 5 );

    ft_erase_iterator.erase ( ft_erase_iterator.find ( 4 ) );
    std_erase_iterator.erase ( std_erase_iterator.find ( 4 ) );
    check_map_values ( ft_erase_iterator, std_erase_iterator, "erase iterator" );
    std::cout << "OK erase iterator" << std::endl;

    ft::map<int, std::string> ft_erase_key ( ft_values, ft_values + 5 );
    std::map<int, std::string> std_erase_key ( std_values, std_values + 5 );

    if ( ft_erase_key.erase ( 9 ) != std_erase_key.erase ( 9 ) || ft_erase_key.erase ( 99 ) != std_erase_key.erase ( 99 ) ) {
        std::cout << "ERROR: map erase key result does not match" << std::endl;
        std::exit ( 1 );
    }
    check_map_values ( ft_erase_key, std_erase_key, "erase key" );
    std::cout << "OK erase key" << std::endl;

    ft::map<int, std::string> ft_erase_range ( ft_values, ft_values + 5 );
    std::map<int, std::string> std_erase_range ( std_values, std_values + 5 );

    ft_erase_range.erase ( ft_erase_range.begin ( ), ft_erase_range.find ( 7 ) );
    std_erase_range.erase ( std_erase_range.begin ( ), std_erase_range.find ( 7 ) );
    check_map_values ( ft_erase_range, std_erase_range, "erase range" );
    std::cout << "OK erase range" << std::endl;

    ft::map<int, std::string> ft_swap_a;
    ft::map<int, std::string> ft_swap_b;
    std::map<int, std::string> std_swap_a;
    std::map<int, std::string> std_swap_b;

    ft_swap_a[1] = "one";
    ft_swap_b[8] = "eight";
    ft_swap_b[9] = "nine";
    std_swap_a[1] = "one";
    std_swap_b[8] = "eight";
    std_swap_b[9] = "nine";
    ft_swap_a.swap ( ft_swap_b );
    std_swap_a.swap ( std_swap_b );
    check_map_values ( ft_swap_a, std_swap_a, "swap a" );
    check_map_values ( ft_swap_b, std_swap_b, "swap b" );
    std::cout << "OK swap" << std::endl;

    ft::map<int, std::string> ft_clear ( ft_values, ft_values + 5 );
    std::map<int, std::string> std_clear ( std_values, std_values + 5 );

    ft_clear.clear ( );
    std_clear.clear ( );
    check_map_values ( ft_clear, std_clear, "clear" );
    std::cout << "OK clear" << std::endl;

    ft::map<int, std::string>::key_compare ft_key_comp = ft_range.key_comp ( );
    std::map<int, std::string>::key_compare std_key_comp = std_range.key_comp ( );

    if ( ft_key_comp ( 1, 2 ) != std_key_comp ( 1, 2 ) || ft_key_comp ( 2, 1 ) != std_key_comp ( 2, 1 ) ) {
        std::cout << "ERROR: map key_comp values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK key_comp" << std::endl;
    }

    if ( ft_range.value_comp ( )( *ft_range.begin ( ), *( --ft_range.end ( ) ) ) != std_range.value_comp ( )( *std_range.begin ( ), *( --std_range.end ( ) ) ) ) {
        std::cout << "ERROR: map value_comp values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK value_comp" << std::endl;
    }

    if ( ( ft_range.find ( 7 )->second != std_range.find ( 7 )->second ) || ft_range.count ( 7 ) != std_range.count ( 7 ) || ft_range.count ( 99 ) != std_range.count ( 99 ) ) {
        std::cout << "ERROR: map find count values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK find count" << std::endl;
    }

    if ( ft_range.lower_bound ( 3 )->first != std_range.lower_bound ( 3 )->first || ft_range.upper_bound ( 4 )->first != std_range.upper_bound ( 4 )->first ) {
        std::cout << "ERROR: map bound values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK lower_bound upper_bound" << std::endl;
    }

    ft::pair<ft::map<int, std::string>::iterator, ft::map<int, std::string>::iterator> ft_equal_range;
    std::pair<std::map<int, std::string>::iterator, std::map<int, std::string>::iterator> std_equal_range;

    ft_equal_range = ft_range.equal_range ( 4 );
    std_equal_range = std_range.equal_range ( 4 );
    if ( ft_equal_range.first->first != std_equal_range.first->first || ft_equal_range.second->first != std_equal_range.second->first ) {
        std::cout << "ERROR: map equal_range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK equal_range" << std::endl;
    }

    ft::map<int, std::string> ft_rel_a;
    ft::map<int, std::string> ft_rel_b;
    std::map<int, std::string> std_rel_a;
    std::map<int, std::string> std_rel_b;

    ft_rel_a[1] = "one";
    ft_rel_b[2] = "two";
    std_rel_a[1] = "one";
    std_rel_b[2] = "two";
    if ( ( ft_rel_a == ft_rel_b ) != ( std_rel_a == std_rel_b ) || ( ft_rel_a != ft_rel_b ) != ( std_rel_a != std_rel_b ) || ( ft_rel_a < ft_rel_b ) != ( std_rel_a < std_rel_b ) || ( ft_rel_a <= ft_rel_b ) != ( std_rel_a <= std_rel_b ) || ( ft_rel_a > ft_rel_b ) != ( std_rel_a > std_rel_b ) || ( ft_rel_a >= ft_rel_b ) != ( std_rel_a >= std_rel_b ) ) {
        std::cout << "ERROR: map relational operator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK relational operators" << std::endl;
    }

    ft::map<int, std::string> ft_rb;
    std::map<int, std::string> std_rb;

    i = 0;
    while ( i < 2000 ) {
        ft_rb[i] = "x";
        std_rb[i] = "x";
        ++i;
    }
    i = 0;
    while ( i < 2000 ) {
        ft_rb.erase ( i );
        std_rb.erase ( i );
        ++i;
    }
    check_map_values ( ft_rb, std_rb, "red black ordered insert erase" );
    std::cout << "OK red black ordered insert erase" << std::endl;
}
