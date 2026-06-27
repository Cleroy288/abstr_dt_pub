#include "../include/map.hpp"
#include <ctime>
#include <iostream>
#include <map>

int main ( ) {
    const int count = 100000;
    std::clock_t start;
    std::clock_t std_time;
    std::clock_t ft_time;
    int failed;
    int i;
    int key;
    volatile int sum;

    failed = 0;

    {
        std::map<int, int> std_map;
        ft::map<int, int> ft_map;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_map.insert ( std::make_pair ( i, i ) );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_map.insert ( ft::make_pair ( i, i ) );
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
        std::map<int, int> std_map;
        ft::map<int, int> ft_map;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_map[i] = i;
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_map[i] = i;
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "operator[] std: " << std_time << std::endl;
        std::cout << "operator[] ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR operator[]" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS operator[]" << std::endl;
        }
    }

    {
        std::map<int, int> std_map;
        ft::map<int, int> ft_map;
        std::map<int, int>::iterator std_it;
        ft::map<int, int>::iterator ft_it;

        i = 0;
        while ( i < count ) {
            std_map.insert ( std::make_pair ( i, i ) );
            ft_map.insert ( ft::make_pair ( i, i ) );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % count;
            std_it = std_map.find ( key );
            if ( std_it != std_map.end ( ) )
                sum += std_it->second;
            ++i;
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % count;
            ft_it = ft_map.find ( key );
            if ( ft_it != ft_map.end ( ) )
                sum += ft_it->second;
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "find std: " << std_time << std::endl;
        std::cout << "find ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR find" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS find" << std::endl;
        }
    }

    {
        std::map<int, int> std_map;
        ft::map<int, int> ft_map;
        std::map<int, int>::iterator std_it;
        ft::map<int, int>::iterator ft_it;

        i = 0;
        while ( i < count ) {
            std_map.insert ( std::make_pair ( i * 2, i ) );
            ft_map.insert ( ft::make_pair ( i * 2, i ) );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % ( count * 2 );
            std_it = std_map.lower_bound ( key );
            if ( std_it != std_map.end ( ) )
                sum += std_it->second;
            std_it = std_map.upper_bound ( key );
            if ( std_it != std_map.end ( ) )
                sum += std_it->second;
            ++i;
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % ( count * 2 );
            ft_it = ft_map.lower_bound ( key );
            if ( ft_it != ft_map.end ( ) )
                sum += ft_it->second;
            ft_it = ft_map.upper_bound ( key );
            if ( ft_it != ft_map.end ( ) )
                sum += ft_it->second;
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
        std::map<int, int> std_map;
        ft::map<int, int> ft_map;

        i = 0;
        while ( i < count ) {
            std_map.insert ( std::make_pair ( i, i ) );
            ft_map.insert ( ft::make_pair ( i, i ) );
            ++i;
        }

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % count;
            std_map.erase ( key );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            key = ( i * 37 ) % count;
            ft_map.erase ( key );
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
        std::map<int, int> std_map;
        ft::map<int, int> ft_map;
        std::map<int, int>::iterator std_it;
        ft::map<int, int>::iterator ft_it;

        i = 0;
        while ( i < count ) {
            std_map.insert ( std::make_pair ( i, i ) );
            ft_map.insert ( ft::make_pair ( i, i ) );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        std_it = std_map.begin ( );
        while ( std_it != std_map.end ( ) ) {
            sum += std_it->second;
            ++std_it;
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        ft_it = ft_map.begin ( );
        while ( ft_it != ft_map.end ( ) ) {
            sum += ft_it->second;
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
        std::map<int, int> std_left;
        std::map<int, int> std_right;
        ft::map<int, int> ft_left;
        ft::map<int, int> ft_right;

        i = 0;
        while ( i < count ) {
            std_left.insert ( std::make_pair ( i, i ) );
            std_right.insert ( std::make_pair ( count + i, i ) );
            ft_left.insert ( ft::make_pair ( i, i ) );
            ft_right.insert ( ft::make_pair ( count + i, i ) );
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
