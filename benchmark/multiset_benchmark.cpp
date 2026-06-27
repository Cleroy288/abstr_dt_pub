#include "../include/set.hpp"
#include <ctime>
#include <iostream>
#include <set>

int main ( ) {
    const int count = 80000;
    std::clock_t start;
    std::clock_t std_time;
    std::clock_t ft_time;
    int failed;
    int i;
    int key;
    volatile int sum;

    failed = 0;

    {
        std::multiset<int> std_set;
        ft::multiset<int> ft_set;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_set.insert ( i % 20000 );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_set.insert ( i % 20000 );
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "insert std: " << std_time << std::endl;
        std::cout << "insert ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR insert" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS insert" << std::endl;
        }
    }

    {
        std::multiset<int> std_set;
        ft::multiset<int> ft_set;
        std::multiset<int>::iterator std_it;
        ft::multiset<int>::iterator ft_it;

        i = 0;
        while ( i < count ) {
            key = i % 20000;
            std_set.insert ( key );
            ft_set.insert ( key );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % 20000;
            std_it = std_set.find ( key );
            if ( std_it != std_set.end ( ) )
                sum += *std_it;
            sum += static_cast<int>( std_set.count ( key ) );
            ++i;
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % 20000;
            ft_it = ft_set.find ( key );
            if ( ft_it != ft_set.end ( ) )
                sum += *ft_it;
            sum += static_cast<int>( ft_set.count ( key ) );
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "find count std: " << std_time << std::endl;
        std::cout << "find count ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR find count" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS find count" << std::endl;
        }
    }

    {
        std::multiset<int> std_set;
        ft::multiset<int> ft_set;
        std::multiset<int>::iterator std_it;
        ft::multiset<int>::iterator ft_it;

        i = 0;
        while ( i < count ) {
            key = ( i % 20000 ) * 2;
            std_set.insert ( key );
            ft_set.insert ( key );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % 40000;
            std_it = std_set.lower_bound ( key );
            if ( std_it != std_set.end ( ) )
                sum += *std_it;
            std_it = std_set.upper_bound ( key );
            if ( std_it != std_set.end ( ) )
                sum += *std_it;
            ++i;
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % 40000;
            ft_it = ft_set.lower_bound ( key );
            if ( ft_it != ft_set.end ( ) )
                sum += *ft_it;
            ft_it = ft_set.upper_bound ( key );
            if ( ft_it != ft_set.end ( ) )
                sum += *ft_it;
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "bounds std: " << std_time << std::endl;
        std::cout << "bounds ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR bounds" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS bounds" << std::endl;
        }
    }

    {
        std::multiset<int> std_set;
        ft::multiset<int> ft_set;

        i = 0;
        while ( i < count ) {
            key = i % 20000;
            std_set.insert ( key );
            ft_set.insert ( key );
            ++i;
        }

        start = std::clock ( );
        i = 0;
        while ( i < 20000 ) {
            key = ( i * 37 ) % 20000;
            std_set.erase ( key );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < 20000 ) {
            key = ( i * 37 ) % 20000;
            ft_set.erase ( key );
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "erase std: " << std_time << std::endl;
        std::cout << "erase ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR erase" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS erase" << std::endl;
        }
    }

    {
        std::multiset<int> std_set;
        ft::multiset<int> ft_set;
        std::multiset<int>::iterator std_it;
        ft::multiset<int>::iterator ft_it;

        i = 0;
        while ( i < count ) {
            key = i % 20000;
            std_set.insert ( key );
            ft_set.insert ( key );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        std_it = std_set.begin ( );
        while ( std_it != std_set.end ( ) ) {
            sum += *std_it;
            ++std_it;
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        ft_it = ft_set.begin ( );
        while ( ft_it != ft_set.end ( ) ) {
            sum += *ft_it;
            ++ft_it;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "iteration std: " << std_time << std::endl;
        std::cout << "iteration ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR iteration" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS iteration" << std::endl;
        }
    }

    {
        std::multiset<int> std_left;
        std::multiset<int> std_right;
        ft::multiset<int> ft_left;
        ft::multiset<int> ft_right;

        i = 0;
        while ( i < count ) {
            key = i % 20000;
            std_left.insert ( key );
            std_right.insert ( 20000 + key );
            ft_left.insert ( key );
            ft_right.insert ( 20000 + key );
            ++i;
        }

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_left.swap ( std_right );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_left.swap ( ft_right );
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "swap std: " << std_time << std::endl;
        std::cout << "swap ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR swap" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS swap" << std::endl;
        }
    }

    if ( failed != 0 )
        return ( 1 );
    return ( 0 );
}
