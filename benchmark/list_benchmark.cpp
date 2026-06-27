#include "../include/list.hpp"
#include <ctime>
#include <iostream>
#include <list>

int main ( ) {
    const int count = 100000;
    std::clock_t start;
    std::clock_t std_time;
    std::clock_t ft_time;
    int failed;
    int i;
    volatile int sum;

    failed = 0;

    {
        std::list<int> std_list;
        ft::list<int> ft_list;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_list.push_back ( i );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_list.push_back ( i );
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "push_back std: " << std_time << std::endl;
        std::cout << "push_back ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR push_back" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS push_back" << std::endl;
        }
    }

    {
        std::list<int> std_list;
        ft::list<int> ft_list;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_list.push_front ( i );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_list.push_front ( i );
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "push_front std: " << std_time << std::endl;
        std::cout << "push_front ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR push_front" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS push_front" << std::endl;
        }
    }

    {
        std::list<int> std_list;
        ft::list<int> ft_list;
        std::list<int>::iterator std_it;
        ft::list<int>::iterator ft_it;

        i = 0;
        while ( i < count ) {
            std_list.push_back ( i );
            ft_list.push_back ( i );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        std_it = std_list.begin ( );
        while ( std_it != std_list.end ( ) ) {
            sum += *std_it;
            ++std_it;
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        ft_it = ft_list.begin ( );
        while ( ft_it != ft_list.end ( ) ) {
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
        std::list<int> std_list;
        ft::list<int> ft_list;

        i = 0;
        while ( i < 30000 ) {
            std_list.push_back ( ( i * 37 ) % 30000 );
            ft_list.push_back ( ( i * 37 ) % 30000 );
            ++i;
        }

        start = std::clock ( );
        std_list.sort ( );
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        ft_list.sort ( );
        ft_time = std::clock ( ) - start;

        std::cout << "sort std: " << std_time << std::endl;
        std::cout << "sort ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR sort" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS sort" << std::endl;
        }
    }

    if ( failed != 0 )
        return ( 1 );
    return ( 0 );
}
