#include "../include/stack.hpp"
#include <ctime>
#include <iostream>
#include <stack>

int main ( ) {
    const int count = 200000;
    std::clock_t start;
    std::clock_t std_time;
    std::clock_t ft_time;
    int failed;
    int i;
    volatile int sum;

    failed = 0;

    {
        std::stack<int> std_stack;
        ft::stack<int> ft_stack;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_stack.push ( i );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_stack.push ( i );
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
        std::stack<int> std_stack;
        ft::stack<int> ft_stack;

        i = 0;
        while ( i < count ) {
            std_stack.push ( i );
            ft_stack.push ( i );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        while ( !std_stack.empty ( ) ) {
            sum += std_stack.top ( );
            std_stack.pop ( );
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        while ( !ft_stack.empty ( ) ) {
            sum += ft_stack.top ( );
            ft_stack.pop ( );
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
