#include "../include/priority_queue.hpp"
#include <ctime>
#include <iostream>
#include <queue>

int main ( ) {
    const int count = 200000;
    std::clock_t start;
    std::clock_t std_time;
    std::clock_t ft_time;
    int failed;
    int i;
    int value;
    volatile int sum;

    failed = 0;

    {
        std::priority_queue<int> std_queue;
        ft::priority_queue<int> ft_queue;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            value = ( i * 37 ) % count;
            std_queue.push ( value );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            value = ( i * 37 ) % count;
            ft_queue.push ( value );
            ++i;
        }
        ft_time = std::clock ( ) - start;

        std::cout << "push std: " << std_time << std::endl;
        std::cout << "push ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR push" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS push" << std::endl;
        }
    }

    {
        std::priority_queue<int> std_queue;
        ft::priority_queue<int> ft_queue;

        i = 0;
        while ( i < count ) {
            value = ( i * 37 ) % count;
            std_queue.push ( value );
            ft_queue.push ( value );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        while ( !std_queue.empty ( ) ) {
            sum += std_queue.top ( );
            std_queue.pop ( );
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        while ( !ft_queue.empty ( ) ) {
            sum += ft_queue.top ( );
            ft_queue.pop ( );
        }
        ft_time = std::clock ( ) - start;

        std::cout << "top pop std: " << std_time << std::endl;
        std::cout << "top pop ft : " << ft_time << std::endl;
        if ( std_time != 0 && ft_time > std_time * 20 ) {
            std::cout << "ERROR top pop" << std::endl;
            failed = 1;
        } else {
            std::cout << "SUCCESS top pop" << std::endl;
        }
    }

    if ( failed != 0 )
        return ( 1 );
    return ( 0 );
}
