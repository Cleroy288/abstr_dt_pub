#include "queue_test.hpp"

#include "../include/queue.hpp"
#include <cstdlib>
#include <deque>
#include <iostream>
#include <queue>

void test_queue ( ) {
    int values[7] = {4, 9, 1, 7, 3, 12, 0};
    int i;

    ft::queue<int> ft_default;
    std::queue<int> std_default;

    if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
        std::cout << "ERROR: queue default constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK default constructor" << std::endl;
    }

    ft::deque<int> ft_deque ( values, values + 7 );
    std::deque<int> std_deque ( values, values + 7 );
    ft::queue<int> ft_from_deque ( ft_deque );
    std::queue<int> std_from_deque ( std_deque );

    if ( ft_from_deque.size ( ) != std_from_deque.size ( ) || ft_from_deque.front ( ) != std_from_deque.front ( ) || ft_from_deque.back ( ) != std_from_deque.back ( ) ) {
        std::cout << "ERROR: queue container constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK container constructor" << std::endl;
    }

    ft::queue<int> ft_push;
    std::queue<int> std_push;

    i = 0;
    while ( i < 7 ) {
        ft_push.push ( values[i] );
        std_push.push ( values[i] );
        ++i;
    }
    if ( ft_push.size ( ) != std_push.size ( ) || ft_push.front ( ) != std_push.front ( ) || ft_push.back ( ) != std_push.back ( ) ) {
        std::cout << "ERROR: queue push front back size values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK push front back size" << std::endl;
    }

    ft::queue<int> ft_pop;
    std::queue<int> std_pop;

    i = 0;
    while ( i < 7 ) {
        ft_pop.push ( values[i] );
        std_pop.push ( values[i] );
        ++i;
    }
    while ( !ft_pop.empty ( ) && !std_pop.empty ( ) ) {
        if ( ft_pop.front ( ) != std_pop.front ( ) ) {
            std::cout << "ERROR: queue pop order values do not match" << std::endl;
            std::exit ( 1 );
        }
        ft_pop.pop ( );
        std_pop.pop ( );
    }
    if ( ft_pop.empty ( ) != std_pop.empty ( ) ) {
        std::cout << "ERROR: queue pop empty values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK pop fifo" << std::endl;
    }

    ft::queue<int> ft_cmp_a;
    ft::queue<int> ft_cmp_b;
    std::queue<int> std_cmp_a;
    std::queue<int> std_cmp_b;

    ft_cmp_a.push ( 1 );
    ft_cmp_a.push ( 2 );
    ft_cmp_b.push ( 1 );
    ft_cmp_b.push ( 3 );
    std_cmp_a.push ( 1 );
    std_cmp_a.push ( 2 );
    std_cmp_b.push ( 1 );
    std_cmp_b.push ( 3 );
    if ( ( ft_cmp_a == ft_cmp_b ) != ( std_cmp_a == std_cmp_b ) || ( ft_cmp_a != ft_cmp_b ) != ( std_cmp_a != std_cmp_b ) || ( ft_cmp_a < ft_cmp_b ) != ( std_cmp_a < std_cmp_b ) || ( ft_cmp_a <= ft_cmp_b ) != ( std_cmp_a <= std_cmp_b ) || ( ft_cmp_a > ft_cmp_b ) != ( std_cmp_a > std_cmp_b ) || ( ft_cmp_a >= ft_cmp_b ) != ( std_cmp_a >= std_cmp_b ) ) {
        std::cout << "ERROR: queue relational operator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK relational operators" << std::endl;
    }
}
