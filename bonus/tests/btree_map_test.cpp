#include "btree_map_test.hpp"
#include "../include/btree_map.hpp"
#include <cstdlib>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>

static void fail ( const std::string& message ) {
    std::cout << "ERROR: " << message << std::endl;
    std::exit ( 1 );
}

template <typename FtMap, typename StdMap>
static void compare_ordered_map ( const FtMap& ft_map, const StdMap& std_map, const std::string& message ) {
    typename FtMap::const_iterator ft_it;
    typename StdMap::const_iterator std_it;

    if ( ft_map.size ( ) != std_map.size ( ) )
        fail ( message + " size differs" );
    ft_it = ft_map.begin ( );
    std_it = std_map.begin ( );
    while ( ft_it != ft_map.end ( ) && std_it != std_map.end ( ) ) {
        if ( ft_it->first != std_it->first || ft_it->second != std_it->second )
            fail ( message + " value differs" );
        ++ft_it;
        ++std_it;
    }
    if ( ft_it != ft_map.end ( ) || std_it != std_map.end ( ) )
        fail ( message + " iterator length differs" );
}

void test_btree_map ( ) {

    {
        ft::btree_map<int, std::string>::key_type ft_key;
        ft::btree_map<int, std::string>::mapped_type ft_mapped;
        ft::btree_map<int, std::string>::value_type ft_value ( 1, "one" );
        std::map<int, std::string>::key_type std_key;
        std::map<int, std::string>::mapped_type std_mapped;
        std::map<int, std::string>::value_type std_value ( 1, "one" );

        ft_key = 1;
        ft_mapped = "one";
        std_key = 1;
        std_mapped = "one";
        if ( ft_key != std_key || ft_mapped != std_mapped )
            fail ( "typedef values do not match" );
        if ( ft_value.first != std_value.first || ft_value.second != std_value.second )
            fail ( "typedef value_type does not match" );
        std::cout << "OK typedef compare std::map" << std::endl;
    }

    {
        ft::btree_map<int, std::string> ft_map;
        std::map<int, std::string> std_map;

        ft_map.insert ( ft::make_pair ( 5, std::string ( "five" ) ) );
        ft_map.insert ( ft::make_pair ( 1, std::string ( "one" ) ) );
        ft_map.insert ( ft::make_pair ( 3, std::string ( "three" ) ) );
        ft_map.insert ( ft::make_pair ( 2, std::string ( "two" ) ) );
        ft_map.insert ( ft::make_pair ( 4, std::string ( "four" ) ) );
        std_map.insert ( std::make_pair ( 5, std::string ( "five" ) ) );
        std_map.insert ( std::make_pair ( 1, std::string ( "one" ) ) );
        std_map.insert ( std::make_pair ( 3, std::string ( "three" ) ) );
        std_map.insert ( std::make_pair ( 2, std::string ( "two" ) ) );
        std_map.insert ( std::make_pair ( 4, std::string ( "four" ) ) );
        compare_ordered_map ( ft_map, std_map, "insert order" );
        std::cout << "OK insert order compare std::map" << std::endl;
    }

    {
        ft::btree_map<int, int> ft_map;
        std::map<int, int> std_map;
        int i;

        i = 0;
        while ( i < 100 ) {
            ft_map.insert ( ft::make_pair ( i, i * 10 ) );
            std_map.insert ( std::make_pair ( i, i * 10 ) );
            ++i;
        }
        i = 0;
        while ( i < 100 ) {
            if ( ( ft_map.find ( i ) == ft_map.end ( ) ) != ( std_map.find ( i ) == std_map.end ( ) ) )
                fail ( "find presence differs" );
            if ( ft_map.find ( i )->second != std_map.find ( i )->second )
                fail ( "find value differs" );
            ++i;
        }
        compare_ordered_map ( ft_map, std_map, "split find" );
        std::cout << "OK split find compare std::map" << std::endl;
    }

    {
        ft::btree_map<int, std::string> ft_map;
        std::map<int, std::string> std_map;
        ft::pair<ft::btree_map<int, std::string>::iterator, bool> ft_result;
        std::pair<std::map<int, std::string>::iterator, bool> std_result;
        bool ft_throw;
        bool std_throw;

        ft_map[7] = "seven";
        std_map[7] = "seven";
        ft_result = ft_map.insert ( ft::make_pair ( 7, std::string ( "other" ) ) );
        std_result = std_map.insert ( std::make_pair ( 7, std::string ( "other" ) ) );
        if ( ft_result.second != std_result.second || ft_map.at ( 7 ) != std_map.at ( 7 ) )
            fail ( "duplicate or operator[] differs" );
        ft_throw = false;
        std_throw = false;
        try {
            ft_map.at ( 8 );
        }
        catch ( const ft::out_of_range& error ) {
            ( void ) error;
            ft_throw = true;
        }
        try {
            std_map.at ( 8 );
        }
        catch ( const std::out_of_range& error ) {
            ( void ) error;
            std_throw = true;
        }
        if ( ft_throw != std_throw )
            fail ( "at exception differs" );
        compare_ordered_map ( ft_map, std_map, "duplicate operator[] at" );
        std::cout << "OK duplicate operator[] at compare std::map" << std::endl;
    }

    {
        ft::btree_map<int, int> ft_map;
        std::map<int, int> std_map;

        ft_map.insert ( ft::make_pair ( 10, 1 ) );
        ft_map.insert ( ft::make_pair ( 20, 2 ) );
        ft_map.insert ( ft::make_pair ( 30, 3 ) );
        std_map.insert ( std::make_pair ( 10, 1 ) );
        std_map.insert ( std::make_pair ( 20, 2 ) );
        std_map.insert ( std::make_pair ( 30, 3 ) );
        if ( ft_map.lower_bound ( 15 )->first != std_map.lower_bound ( 15 )->first )
            fail ( "lower_bound differs" );
        if ( ft_map.upper_bound ( 20 )->first != std_map.upper_bound ( 20 )->first )
            fail ( "upper_bound differs" );
        if ( ft_map.equal_range ( 20 ).first->first != std_map.equal_range ( 20 ).first->first )
            fail ( "equal_range differs" );
        std::cout << "OK bounds compare std::map" << std::endl;
    }

    {
        ft::btree_map<int, int> ft_map;
        std::map<int, int> std_map;
        ft::btree_map<int, int>::reverse_iterator ft_it;
        std::map<int, int>::reverse_iterator std_it;

        ft_map.insert ( ft::make_pair ( 1, 10 ) );
        ft_map.insert ( ft::make_pair ( 2, 20 ) );
        ft_map.insert ( ft::make_pair ( 3, 30 ) );
        std_map.insert ( std::make_pair ( 1, 10 ) );
        std_map.insert ( std::make_pair ( 2, 20 ) );
        std_map.insert ( std::make_pair ( 3, 30 ) );
        ft_it = ft_map.rbegin ( );
        std_it = std_map.rbegin ( );
        if ( ft_it->first != std_it->first || ft_it->second != std_it->second )
            fail ( "reverse iterator differs" );
        ++ft_it;
        ++std_it;
        if ( ft_it->first != std_it->first || ft_it->second != std_it->second )
            fail ( "reverse iterator increment differs" );
        std::cout << "OK reverse iterator compare std::map" << std::endl;
    }

    {
        ft::btree_map<int, int> ft_first;
        ft::btree_map<int, int> ft_second;
        ft::btree_map<int, int> ft_copy;
        std::map<int, int> std_first;
        std::map<int, int> std_second;
        std::map<int, int> std_copy;

        ft_first.insert ( ft::make_pair ( 1, 10 ) );
        ft_first.insert ( ft::make_pair ( 2, 20 ) );
        ft_first.insert ( ft::make_pair ( 3, 30 ) );
        std_first.insert ( std::make_pair ( 1, 10 ) );
        std_first.insert ( std::make_pair ( 2, 20 ) );
        std_first.insert ( std::make_pair ( 3, 30 ) );
        if ( ft_first.erase ( 2 ) != std_first.erase ( 2 ) )
            fail ( "erase count differs" );
        compare_ordered_map ( ft_first, std_first, "erase" );
        ft_copy = ft_first;
        std_copy = std_first;
        compare_ordered_map ( ft_copy, std_copy, "copy" );
        ft_second.insert ( ft::make_pair ( 9, 90 ) );
        std_second.insert ( std::make_pair ( 9, 90 ) );
        ft_first.swap ( ft_second );
        std_first.swap ( std_second );
        compare_ordered_map ( ft_first, std_first, "swap first" );
        compare_ordered_map ( ft_second, std_second, "swap second" );
        std::cout << "OK erase copy swap compare std::map" << std::endl;
    }

    std::cout << "OK btree_map tests success" << std::endl;
}
