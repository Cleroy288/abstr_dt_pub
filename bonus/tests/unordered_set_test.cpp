#include "unordered_set_test.hpp"
#include "../include/unordered_set.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_set>

static void fail ( const std::string& message ) {
    std::cout << "ERROR: " << message << std::endl;
    std::exit ( 1 );
}

template <typename FtSet, typename StdSet>
static void compare_unordered_set ( const FtSet& ft_set, const StdSet& std_set, const std::string& message ) {
    typename StdSet::const_iterator std_it;

    if ( ft_set.size ( ) != std_set.size ( ) )
        fail ( message + " size differs" );
    std_it = std_set.begin ( );
    while ( std_it != std_set.end ( ) ) {
        if ( ft_set.count ( *std_it ) != std_set.count ( *std_it ) )
            fail ( message + " count differs" );
        ++std_it;
    }
}

void test_unordered_set ( ) {

    {
        ft::unordered_set<int>::key_type ft_key;
        ft::unordered_set<int>::value_type ft_value;
        std::unordered_set<int>::key_type std_key;
        std::unordered_set<int>::value_type std_value;

        ft_key = 1;
        ft_value = 1;
        std_key = 1;
        std_value = 1;
        if ( ft_key != std_key || ft_value != std_value )
            fail ( "typedef values do not match" );
        std::cout << "OK typedef compare std" << std::endl;
    }

    {
        ft::unordered_set<int> ft_set;
        std::unordered_set<int> std_set;
        ft::pair<ft::unordered_set<int>::iterator, bool> ft_result;
        std::pair<std::unordered_set<int>::iterator, bool> std_result;

        ft_result = ft_set.insert ( 1 );
        std_result = std_set.insert ( 1 );
        if ( ft_result.second != std_result.second || *ft_result.first != *std_result.first )
            fail ( "insert differs" );
        compare_unordered_set ( ft_set, std_set, "insert find" );
        if ( ( ft_set.find ( 2 ) == ft_set.end ( ) ) != ( std_set.find ( 2 ) == std_set.end ( ) ) )
            fail ( "find absent differs" );
        std::cout << "OK insert find compare std" << std::endl;
    }

    {
        ft::unordered_set<int> ft_set;
        std::unordered_set<int> std_set;
        ft::pair<ft::unordered_set<int>::iterator, bool> ft_result;
        std::pair<std::unordered_set<int>::iterator, bool> std_result;

        ft_set.insert ( 1 );
        std_set.insert ( 1 );
        ft_result = ft_set.insert ( 1 );
        std_result = std_set.insert ( 1 );
        if ( ft_result.second != std_result.second )
            fail ( "duplicate bool differs" );
        compare_unordered_set ( ft_set, std_set, "duplicate" );
        std::cout << "OK duplicate compare std" << std::endl;
    }

    {
        ft::unordered_set<int> ft_set;
        std::unordered_set<int> std_set;

        ft_set.insert ( 1 );
        ft_set.insert ( 2 );
        ft_set.insert ( 3 );
        std_set.insert ( 1 );
        std_set.insert ( 2 );
        std_set.insert ( 3 );
        if ( ft_set.erase ( 2 ) != std_set.erase ( 2 ) )
            fail ( "erase key count differs" );
        ft_set.erase ( ft_set.find ( 1 ) );
        std_set.erase ( std_set.find ( 1 ) );
        compare_unordered_set ( ft_set, std_set, "erase iterator" );
        ft_set.erase ( ft_set.begin ( ), ft_set.end ( ) );
        std_set.erase ( std_set.begin ( ), std_set.end ( ) );
        compare_unordered_set ( ft_set, std_set, "erase range" );
        std::cout << "OK erase compare std" << std::endl;
    }

    {
        ft::unordered_set<int> ft_set;
        std::unordered_set<int> std_set;
        ft::pair<ft::unordered_set<int>::iterator, ft::unordered_set<int>::iterator> ft_range;
        std::pair<std::unordered_set<int>::iterator, std::unordered_set<int>::iterator> std_range;

        ft_set.insert ( 1 );
        ft_set.insert ( 2 );
        ft_set.insert ( 3 );
        std_set.insert ( 1 );
        std_set.insert ( 2 );
        std_set.insert ( 3 );
        ft_range = ft_set.equal_range ( 2 );
        std_range = std_set.equal_range ( 2 );
        if ( ( ft_range.first == ft_set.end ( ) ) != ( std_range.first == std_set.end ( ) ) )
            fail ( "equal_range presence differs" );
        if ( ft_range.first != ft_set.end ( ) && *ft_range.first != *std_range.first )
            fail ( "equal_range value differs" );
        compare_unordered_set ( ft_set, std_set, "iteration equal_range" );
        std::cout << "OK iteration equal_range compare std" << std::endl;
    }

    {
        ft::unordered_set<int> ft_set;
        std::unordered_set<int> std_set;

        ft_set.reserve ( 200 );
        std_set.reserve ( 200 );
        ft_set.insert ( 42 );
        std_set.insert ( 42 );
        if ( ft_set.bucket_size ( ft_set.bucket ( 42 ) ) == 0 )
            fail ( "ft bucket_size failed" );
        if ( std_set.bucket_size ( std_set.bucket ( 42 ) ) == 0 )
            fail ( "std bucket_size failed" );
        compare_unordered_set ( ft_set, std_set, "bucket rehash" );
        std::cout << "OK bucket rehash compare std" << std::endl;
    }

    {
        ft::unordered_set<std::string> ft_first;
        ft::unordered_set<std::string> ft_second;
        std::unordered_set<std::string> std_first;
        std::unordered_set<std::string> std_second;

        ft_first.insert ( "one" );
        ft_second.insert ( "two" );
        std_first.insert ( "one" );
        std_second.insert ( "two" );
        ft_first.swap ( ft_second );
        std_first.swap ( std_second );
        compare_unordered_set ( ft_first, std_first, "swap first" );
        compare_unordered_set ( ft_second, std_second, "swap second" );
        std::cout << "OK swap string compare std" << std::endl;
    }

    std::cout << "OK unordered_set tests success" << std::endl;
}
