#include "unordered_multiset_test.hpp"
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
static void compare_unordered_multiset ( const FtSet& ft_set, const StdSet& std_set, const std::string& message ) {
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

void test_unordered_multiset ( ) {

    {
        ft::unordered_multiset<int>::key_type ft_key;
        ft::unordered_multiset<int>::value_type ft_value;
        std::unordered_multiset<int>::key_type std_key;
        std::unordered_multiset<int>::value_type std_value;

        ft_key = 1;
        ft_value = 1;
        std_key = 1;
        std_value = 1;
        if ( ft_key != std_key || ft_value != std_value )
            fail ( "typedef values do not match" );
        std::cout << "OK typedef compare std" << std::endl;
    }

    {
        ft::unordered_multiset<int> ft_set;
        std::unordered_multiset<int> std_set;

        ft_set.insert ( 1 );
        ft_set.insert ( 1 );
        ft_set.insert ( 1 );
        ft_set.insert ( 2 );
        std_set.insert ( 1 );
        std_set.insert ( 1 );
        std_set.insert ( 1 );
        std_set.insert ( 2 );
        compare_unordered_multiset ( ft_set, std_set, "duplicates" );
        std::cout << "OK duplicates compare std" << std::endl;
    }

    {
        ft::unordered_multiset<int> ft_set;
        std::unordered_multiset<int> std_set;

        ft_set.insert ( 1 );
        ft_set.insert ( 1 );
        ft_set.insert ( 2 );
        std_set.insert ( 1 );
        std_set.insert ( 1 );
        std_set.insert ( 2 );
        if ( ft_set.count ( 1 ) != std_set.count ( 1 ) )
            fail ( "equal_range width differs" );
        compare_unordered_multiset ( ft_set, std_set, "equal_range" );
        std::cout << "OK equal_range compare std" << std::endl;
    }

    {
        ft::unordered_multiset<int> ft_set;
        std::unordered_multiset<int> std_set;

        ft_set.insert ( 1 );
        ft_set.insert ( 1 );
        ft_set.insert ( 2 );
        std_set.insert ( 1 );
        std_set.insert ( 1 );
        std_set.insert ( 2 );
        if ( ft_set.erase ( 1 ) != std_set.erase ( 1 ) )
            fail ( "erase key count differs" );
        ft_set.erase ( ft_set.begin ( ) );
        std_set.erase ( std_set.begin ( ) );
        compare_unordered_multiset ( ft_set, std_set, "erase iterator" );
        std::cout << "OK erase compare std" << std::endl;
    }

    {
        ft::unordered_multiset<int> ft_first;
        ft::unordered_multiset<int> ft_second;
        std::unordered_multiset<int> std_first;
        std::unordered_multiset<int> std_second;

        ft_first.insert ( 1 );
        ft_first.insert ( 1 );
        ft_second.insert ( 1 );
        ft_second.insert ( 1 );
        std_first.insert ( 1 );
        std_first.insert ( 1 );
        std_second.insert ( 1 );
        std_second.insert ( 1 );
        if ( ( ft_first == ft_second ) != ( std_first == std_second ) )
            fail ( "equality differs" );
        std_second.insert ( 1 );
        ft_second.insert ( 1 );
        if ( ( ft_first != ft_second ) != ( std_first != std_second ) )
            fail ( "inequality differs" );
        std::cout << "OK equality compare std" << std::endl;
    }

    {
        ft::unordered_multiset<std::string> ft_first;
        ft::unordered_multiset<std::string> ft_second;
        std::unordered_multiset<std::string> std_first;
        std::unordered_multiset<std::string> std_second;

        ft_first.insert ( "one" );
        ft_first.insert ( "one" );
        ft_second.insert ( "two" );
        std_first.insert ( "one" );
        std_first.insert ( "one" );
        std_second.insert ( "two" );
        ft_first.swap ( ft_second );
        std_first.swap ( std_second );
        compare_unordered_multiset ( ft_first, std_first, "swap first" );
        compare_unordered_multiset ( ft_second, std_second, "swap second" );
        std::cout << "OK swap copy compare std" << std::endl;
    }

    std::cout << "OK unordered_multiset tests success" << std::endl;
}
