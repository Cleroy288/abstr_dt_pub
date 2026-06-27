#include "unordered_multimap_test.hpp"
#include "../include/unordered_map.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>

static void fail ( const std::string& message ) {
    std::cout << "ERROR: " << message << std::endl;
    std::exit ( 1 );
}

template <typename Map, typename Key, typename Value>
static size_t count_mapped_value ( const Map& map, const Key& key, const Value& value ) {
    typename Map::const_iterator first;
    typename Map::const_iterator last;
    size_t count;

    first = map.equal_range ( key ).first;
    last = map.equal_range ( key ).second;
    count = 0;
    while ( first != last ) {
        if ( first->second == value )
            ++count;
        ++first;
    }
    return ( count );
}

template <typename FtMap, typename StdMap>
static void compare_unordered_multimap ( const FtMap& ft_map, const StdMap& std_map, const std::string& message ) {
    typename StdMap::const_iterator std_it;

    if ( ft_map.size ( ) != std_map.size ( ) )
        fail ( message + " size differs" );
    std_it = std_map.begin ( );
    while ( std_it != std_map.end ( ) ) {
        if ( ft_map.count ( std_it->first ) != std_map.count ( std_it->first ) )
            fail ( message + " key count differs" );
        if ( count_mapped_value ( ft_map, std_it->first, std_it->second )
            != count_mapped_value ( std_map, std_it->first, std_it->second ) )
            fail ( message + " mapped value count differs" );
        ++std_it;
    }
}

void test_unordered_multimap ( ) {

    {
        ft::unordered_multimap<int, std::string>::key_type ft_key;
        ft::unordered_multimap<int, std::string>::mapped_type ft_mapped;
        ft::unordered_multimap<int, std::string>::value_type ft_value ( 1, "one" );
        std::unordered_multimap<int, std::string>::key_type std_key;
        std::unordered_multimap<int, std::string>::mapped_type std_mapped;
        std::unordered_multimap<int, std::string>::value_type std_value ( 1, "one" );

        ft_key = 1;
        ft_mapped = "one";
        std_key = 1;
        std_mapped = "one";
        if ( ft_key != std_key || ft_mapped != std_mapped )
            fail ( "typedef values do not match" );
        if ( ft_value.first != std_value.first || ft_value.second != std_value.second )
            fail ( "typedef value_type does not match" );
        std::cout << "OK typedef compare std" << std::endl;
    }

    {
        ft::unordered_multimap<int, std::string> ft_map;
        std::unordered_multimap<int, std::string> std_map;

        ft_map.insert ( ft::make_pair ( 1, std::string ( "one" ) ) );
        ft_map.insert ( ft::make_pair ( 1, std::string ( "uno" ) ) );
        ft_map.insert ( ft::make_pair ( 1, std::string ( "ein" ) ) );
        std_map.insert ( std::make_pair ( 1, std::string ( "one" ) ) );
        std_map.insert ( std::make_pair ( 1, std::string ( "uno" ) ) );
        std_map.insert ( std::make_pair ( 1, std::string ( "ein" ) ) );
        compare_unordered_multimap ( ft_map, std_map, "duplicates" );
        std::cout << "OK duplicates compare std" << std::endl;
    }

    {
        ft::unordered_multimap<int, int> ft_map;
        std::unordered_multimap<int, int> std_map;

        ft_map.insert ( ft::make_pair ( 1, 10 ) );
        ft_map.insert ( ft::make_pair ( 1, 11 ) );
        ft_map.insert ( ft::make_pair ( 2, 20 ) );
        std_map.insert ( std::make_pair ( 1, 10 ) );
        std_map.insert ( std::make_pair ( 1, 11 ) );
        std_map.insert ( std::make_pair ( 2, 20 ) );
        if ( count_mapped_value ( ft_map, 1, 10 ) != count_mapped_value ( std_map, 1, 10 ) )
            fail ( "equal_range value 10 differs" );
        if ( count_mapped_value ( ft_map, 1, 11 ) != count_mapped_value ( std_map, 1, 11 ) )
            fail ( "equal_range value 11 differs" );
        compare_unordered_multimap ( ft_map, std_map, "equal_range" );
        std::cout << "OK equal_range compare std" << std::endl;
    }

    {
        ft::unordered_multimap<int, int> ft_map;
        std::unordered_multimap<int, int> std_map;

        ft_map.insert ( ft::make_pair ( 1, 10 ) );
        ft_map.insert ( ft::make_pair ( 1, 11 ) );
        ft_map.insert ( ft::make_pair ( 2, 20 ) );
        std_map.insert ( std::make_pair ( 1, 10 ) );
        std_map.insert ( std::make_pair ( 1, 11 ) );
        std_map.insert ( std::make_pair ( 2, 20 ) );
        if ( ft_map.erase ( 1 ) != std_map.erase ( 1 ) )
            fail ( "erase key count differs" );
        ft_map.erase ( ft_map.begin ( ) );
        std_map.erase ( std_map.begin ( ) );
        compare_unordered_multimap ( ft_map, std_map, "erase iterator" );
        std::cout << "OK erase compare std" << std::endl;
    }

    {
        ft::unordered_multimap<int, int> ft_map;
        std::unordered_multimap<int, int> std_map;

        ft_map.insert ( ft::make_pair ( 1, 10 ) );
        std_map.insert ( std::make_pair ( 1, 10 ) );
        ft_map.begin ( )->second = 99;
        std_map.begin ( )->second = 99;
        compare_unordered_multimap ( ft_map, std_map, "mutation" );
        std::cout << "OK mutation compare std" << std::endl;
    }

    {
        ft::unordered_multimap<int, int> ft_first;
        ft::unordered_multimap<int, int> ft_second;
        std::unordered_multimap<int, int> std_first;
        std::unordered_multimap<int, int> std_second;

        ft_first.insert ( ft::make_pair ( 1, 10 ) );
        ft_first.insert ( ft::make_pair ( 1, 11 ) );
        ft_second.insert ( ft::make_pair ( 1, 11 ) );
        ft_second.insert ( ft::make_pair ( 1, 10 ) );
        std_first.insert ( std::make_pair ( 1, 10 ) );
        std_first.insert ( std::make_pair ( 1, 11 ) );
        std_second.insert ( std::make_pair ( 1, 11 ) );
        std_second.insert ( std::make_pair ( 1, 10 ) );
        if ( ( ft_first == ft_second ) != ( std_first == std_second ) )
            fail ( "equality differs" );
        compare_unordered_multimap ( ft_first, std_first, "equality first" );
        compare_unordered_multimap ( ft_second, std_second, "equality second" );
        std::cout << "OK equality compare std" << std::endl;
    }

    {
        ft::unordered_multimap<std::string, int> ft_first;
        ft::unordered_multimap<std::string, int> ft_second;
        std::unordered_multimap<std::string, int> std_first;
        std::unordered_multimap<std::string, int> std_second;

        ft_first.insert ( ft::make_pair ( std::string ( "one" ), 1 ) );
        ft_first.insert ( ft::make_pair ( std::string ( "one" ), 100 ) );
        ft_second.insert ( ft::make_pair ( std::string ( "two" ), 2 ) );
        std_first.insert ( std::make_pair ( std::string ( "one" ), 1 ) );
        std_first.insert ( std::make_pair ( std::string ( "one" ), 100 ) );
        std_second.insert ( std::make_pair ( std::string ( "two" ), 2 ) );
        ft_first.swap ( ft_second );
        std_first.swap ( std_second );
        compare_unordered_multimap ( ft_first, std_first, "swap first" );
        compare_unordered_multimap ( ft_second, std_second, "swap second" );
        std::cout << "OK swap copy compare std" << std::endl;
    }

    std::cout << "OK unordered_multimap tests success" << std::endl;
}
