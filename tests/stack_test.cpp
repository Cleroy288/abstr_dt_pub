#include "stack_test.hpp"

#include "../include/stack.hpp"
#include <cstdlib>
#include <deque>
#include <iostream>
#include <stack>

void test_stack ( ) {
    int values[7] = {4, 9, 1, 7, 3, 12, 0};
    int i;

    ft::stack<int> ft_default;
    std::stack<int> std_default;

    if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
        std::cout << "ERROR: stack default constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK default constructor" << std::endl;
    }

    ft::deque<int> ft_deque ( values, values + 7 );
    std::deque<int> std_deque ( values, values + 7 );
    ft::stack<int> ft_from_deque ( ft_deque );
    std::stack<int> std_from_deque ( std_deque );

    if ( ft_from_deque.size ( ) != std_from_deque.size ( ) || ft_from_deque.top ( ) != std_from_deque.top ( ) ) {
        std::cout << "ERROR: stack container constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK container constructor" << std::endl;
    }

    ft::stack<int> ft_push;
    std::stack<int> std_push;

    i = 0;
    while ( i < 7 ) {
        ft_push.push ( values[i] );
        std_push.push ( values[i] );
        ++i;
    }
    if ( ft_push.size ( ) != std_push.size ( ) || ft_push.top ( ) != std_push.top ( ) ) {
        std::cout << "ERROR: stack push top size values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK push top size" << std::endl;
    }

    ft::stack<int> ft_pop;
    std::stack<int> std_pop;

    i = 0;
    while ( i < 7 ) {
        ft_pop.push ( values[i] );
        std_pop.push ( values[i] );
        ++i;
    }
    while ( !ft_pop.empty ( ) && !std_pop.empty ( ) ) {
        if ( ft_pop.top ( ) != std_pop.top ( ) ) {
            std::cout << "ERROR: stack pop order values do not match" << std::endl;
            std::exit ( 1 );
        }
        ft_pop.pop ( );
        std_pop.pop ( );
    }
    if ( ft_pop.empty ( ) != std_pop.empty ( ) ) {
        std::cout << "ERROR: stack pop empty values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK pop lifo" << std::endl;
    }

    ft::stack<int> ft_cmp_a;
    ft::stack<int> ft_cmp_b;
    std::stack<int> std_cmp_a;
    std::stack<int> std_cmp_b;

    ft_cmp_a.push ( 1 );
    ft_cmp_a.push ( 2 );
    ft_cmp_b.push ( 1 );
    ft_cmp_b.push ( 3 );
    std_cmp_a.push ( 1 );
    std_cmp_a.push ( 2 );
    std_cmp_b.push ( 1 );
    std_cmp_b.push ( 3 );
    if ( ( ft_cmp_a == ft_cmp_b ) != ( std_cmp_a == std_cmp_b ) || ( ft_cmp_a != ft_cmp_b ) != ( std_cmp_a != std_cmp_b ) || ( ft_cmp_a < ft_cmp_b ) != ( std_cmp_a < std_cmp_b ) || ( ft_cmp_a <= ft_cmp_b ) != ( std_cmp_a <= std_cmp_b ) || ( ft_cmp_a > ft_cmp_b ) != ( std_cmp_a > std_cmp_b ) || ( ft_cmp_a >= ft_cmp_b ) != ( std_cmp_a >= std_cmp_b ) ) {
        std::cout << "ERROR: stack relational operator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK relational operators" << std::endl;
    }
}
