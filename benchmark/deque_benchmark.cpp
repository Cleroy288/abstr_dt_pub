#include "../include/deque.hpp"
#include <ctime>
#include <deque>
#include <iostream>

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
        std::deque<int> std_deque;
        ft::deque<int> ft_deque;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_deque.push_back ( i );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_deque.push_back ( i );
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
        std::deque<int> std_deque;
        ft::deque<int> ft_deque;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_deque.push_front ( i );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_deque.push_front ( i );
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
        std::deque<int> std_deque;
        ft::deque<int> ft_deque;

        i = 0;
        while ( i < count ) {
            std_deque.push_back ( i );
            ft_deque.push_back ( i );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            sum += std_deque[i];
            ++i;
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            sum += ft_deque[i];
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
        std::deque<int> std_deque;
        ft::deque<int> ft_deque;

        i = 0;
        while ( i < count ) {
            std_deque.push_back ( i );
            ft_deque.push_back ( i );
            ++i;
        }

        start = std::clock ( );
        while ( !std_deque.empty ( ) ) {
            if ( std_deque.size ( ) % 2 == 0 )
                std_deque.pop_back ( );
            else
                std_deque.pop_front ( );
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        while ( !ft_deque.empty ( ) ) {
            if ( ft_deque.size ( ) % 2 == 0 )
                ft_deque.pop_back ( );
            else
                ft_deque.pop_front ( );
        }
        ft_time = std::clock ( ) - start;

        std::cout << "pop std: " << std_time << std::endl;
        std::cout << "pop ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR pop" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS pop" << std::endl;
        }
    }

    if ( failed != 0 )
        return ( 1 );
    return ( 0 );
}
