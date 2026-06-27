#include "priority_queue_test.hpp"

#include "../include/priority_queue.hpp"
#include <cstdlib>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

struct greater_compare {
    bool operator() ( int lhs, int rhs ) const {
        return ( lhs > rhs );
    }
};

void test_priority_queue ( ) {
    int values[8] = {4, 9, 1, 7, 7, 3, 12, 0};
    int i;

    ft::priority_queue<int> ft_default;
    std::priority_queue<int> std_default;

    if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
        std::cout << "ERROR: priority_queue default constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK default constructor" << std::endl;
    }

    ft::priority_queue<int> ft_push;
    std::priority_queue<int> std_push;

    i = 0;
    while ( i < 8 ) {
        ft_push.push ( values[i] );
        std_push.push ( values[i] );
        ++i;
    }
    if ( ft_push.size ( ) != std_push.size ( ) || ft_push.top ( ) != std_push.top ( ) ) {
        std::cout << "ERROR: priority_queue push top size values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK push top size" << std::endl;
    }

    ft::priority_queue<int> ft_pop;
    std::priority_queue<int> std_pop;

    i = 0;
    while ( i < 8 ) {
        ft_pop.push ( values[i] );
        std_pop.push ( values[i] );
        ++i;
    }
    while ( !ft_pop.empty ( ) && !std_pop.empty ( ) ) {
        if ( ft_pop.top ( ) != std_pop.top ( ) ) {
            std::cout << "ERROR: priority_queue pop order values do not match" << std::endl;
            std::exit ( 1 );
        }
        ft_pop.pop ( );
        std_pop.pop ( );
    }
    if ( ft_pop.empty ( ) != std_pop.empty ( ) ) {
        std::cout << "ERROR: priority_queue pop empty values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK pop priority order" << std::endl;
    }

    ft::priority_queue<int> ft_range ( values, values + 8 );
    std::priority_queue<int> std_range ( values, values + 8 );

    if ( ft_range.size ( ) != std_range.size ( ) || ft_range.top ( ) != std_range.top ( ) ) {
        std::cout << "ERROR: priority_queue range constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK range constructor" << std::endl;
    }

    ft::vector<int> ft_container ( values, values + 8 );
    std::vector<int> std_container ( values, values + 8 );
    ft::priority_queue<int> ft_underlying ( ft::less<int> ( ), ft_container );
    std::priority_queue<int> std_underlying ( std::less<int> ( ), std_container );

    if ( ft_underlying.size ( ) != std_underlying.size ( ) || ft_underlying.top ( ) != std_underlying.top ( ) ) {
        std::cout << "ERROR: priority_queue container constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK container constructor" << std::endl;
    }

    ft::priority_queue<int, ft::vector<int>, greater_compare> ft_min ( values, values + 8, greater_compare ( ) );
    std::priority_queue<int, std::vector<int>, greater_compare> std_min ( values, values + 8, greater_compare ( ) );

    if ( ft_min.size ( ) != std_min.size ( ) || ft_min.top ( ) != std_min.top ( ) ) {
        std::cout << "ERROR: priority_queue custom compare values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK custom compare" << std::endl;
    }
}
