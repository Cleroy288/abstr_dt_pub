#include "unordered_map_test.hpp"
#include "../include/unordered_map.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

static void fail ( const std::string& message ) {
    std::cout << "ERROR: " << message << std::endl;
    std::exit ( 1 );
}

template <typename FtMap, typename StdMap>
static void compare_unordered_map ( const FtMap& ft_map, const StdMap& std_map, const std::string& message ) {
    typename StdMap::const_iterator std_it;
    typename FtMap::const_iterator ft_it;

    if ( ft_map.size ( ) != std_map.size ( ) )
        fail ( message + " size differs" );
    std_it = std_map.begin ( );
    while ( std_it != std_map.end ( ) ) {
        if ( ft_map.count ( std_it->first ) != std_map.count ( std_it->first ) )
            fail ( message + " count differs" );
        ft_it = ft_map.find ( std_it->first );
        if ( ft_it == ft_map.end ( ) || ft_it->second != std_it->second )
            fail ( message + " value differs" );
        ++std_it;
    }
}

void test_unordered_map ( ) {

    {
        ft::unordered_map<int, std::string>::key_type ft_key;
        ft::unordered_map<int, std::string>::mapped_type ft_mapped;
        ft::unordered_map<int, std::string>::value_type ft_value ( 1, "one" );
        std::unordered_map<int, std::string>::key_type std_key;
        std::unordered_map<int, std::string>::mapped_type std_mapped;
        std::unordered_map<int, std::string>::value_type std_value ( 1, "one" );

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
        ft::unordered_map<int, std::string> ft_map;
        std::unordered_map<int, std::string> std_map;
        ft::pair<ft::unordered_map<int, std::string>::iterator, bool> ft_result;
        std::pair<std::unordered_map<int, std::string>::iterator, bool> std_result;

        ft_result = ft_map.insert ( ft::make_pair ( 1, std::string ( "one" ) ) );
        std_result = std_map.insert ( std::make_pair ( 1, std::string ( "one" ) ) );
        if ( ft_result.second != std_result.second )
            fail ( "insert bool differs" );
        compare_unordered_map ( ft_map, std_map, "insert find" );
        std::cout << "OK insert find compare std" << std::endl;
    }

    {
        ft::unordered_map<int, std::string> ft_map;
        std::unordered_map<int, std::string> std_map;
        ft::pair<ft::unordered_map<int, std::string>::iterator, bool> ft_result;
        std::pair<std::unordered_map<int, std::string>::iterator, bool> std_result;

        ft_map.insert ( ft::make_pair ( 1, std::string ( "one" ) ) );
        std_map.insert ( std::make_pair ( 1, std::string ( "one" ) ) );
        ft_result = ft_map.insert ( ft::make_pair ( 1, std::string ( "two" ) ) );
        std_result = std_map.insert ( std::make_pair ( 1, std::string ( "two" ) ) );
        if ( ft_result.second != std_result.second )
            fail ( "duplicate bool differs" );
        compare_unordered_map ( ft_map, std_map, "duplicate" );
        std::cout << "OK duplicate compare std" << std::endl;
    }

    {
        ft::unordered_map<int, std::string> ft_map;
        std::unordered_map<int, std::string> std_map;
        bool ft_throw;
        bool std_throw;

        ft_map[7] = "seven";
        std_map[7] = "seven";
        if ( ft_map.at ( 7 ) != std_map.at ( 7 ) )
            fail ( "operator[] or at differs" );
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
        compare_unordered_map ( ft_map, std_map, "operator[] at" );
        std::cout << "OK operator[] at compare std" << std::endl;
    }

    {
        ft::unordered_map<int, int> ft_map;
        std::unordered_map<int, int> std_map;

        ft_map[1] = 10;
        ft_map[2] = 20;
        ft_map[3] = 30;
        std_map[1] = 10;
        std_map[2] = 20;
        std_map[3] = 30;
        if ( ft_map.erase ( 2 ) != std_map.erase ( 2 ) )
            fail ( "erase key count differs" );
        ft_map.erase ( ft_map.find ( 1 ) );
        std_map.erase ( std_map.find ( 1 ) );
        compare_unordered_map ( ft_map, std_map, "erase iterator" );
        ft_map.erase ( ft_map.begin ( ), ft_map.end ( ) );
        std_map.erase ( std_map.begin ( ), std_map.end ( ) );
        compare_unordered_map ( ft_map, std_map, "erase range" );
        std::cout << "OK erase compare std" << std::endl;
    }

    {
        ft::unordered_map<int, int> ft_map;
        std::unordered_map<int, int> std_map;

        ft_map.reserve ( 200 );
        std_map.reserve ( 200 );
        ft_map[42] = 420;
        std_map[42] = 420;
        if ( ft_map.bucket_size ( ft_map.bucket ( 42 ) ) == 0 )
            fail ( "ft bucket_size failed" );
        if ( std_map.bucket_size ( std_map.bucket ( 42 ) ) == 0 )
            fail ( "std bucket_size failed" );
        compare_unordered_map ( ft_map, std_map, "bucket rehash" );
        std::cout << "OK bucket rehash compare std" << std::endl;
    }

    {
        ft::unordered_map<std::string, int> ft_first;
        ft::unordered_map<std::string, int> ft_second;
        std::unordered_map<std::string, int> std_first;
        std::unordered_map<std::string, int> std_second;

        ft_first["one"] = 1;
        ft_second["two"] = 2;
        std_first["one"] = 1;
        std_second["two"] = 2;
        ft_first.swap ( ft_second );
        std_first.swap ( std_second );
        compare_unordered_map ( ft_first, std_first, "swap first" );
        compare_unordered_map ( ft_second, std_second, "swap second" );
        std::cout << "OK swap string compare std" << std::endl;
    }

    std::cout << "OK unordered_map tests success" << std::endl;
}
