#include "../include/vector.hpp"
#include <ctime>
#include <iostream>
#include <vector>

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
        std::vector<int> std_vector;
        ft::vector<int> ft_vector;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            std_vector.push_back ( i );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            ft_vector.push_back ( i );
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
        std::vector<int> std_vector;
        ft::vector<int> ft_vector;

        i = 0;
        while ( i < count ) {
            std_vector.push_back ( i );
            ft_vector.push_back ( i );
            ++i;
        }

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            sum += std_vector[i];
            ++i;
        }
        std_time = std::clock ( ) - start;

        sum = 0;
        start = std::clock ( );
        i = 0;
        while ( i < count ) {
            sum += ft_vector[i];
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
        std::vector<int> std_vector;
        ft::vector<int> ft_vector;

        i = 0;
        while ( i < 10000 ) {
            std_vector.push_back ( i );
            ft_vector.push_back ( i );
            ++i;
        }

        start = std::clock ( );
        i = 0;
        while ( i < 10000 ) {
            std_vector.insert ( std_vector.begin ( ) + 1, i );
            ++i;
        }
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        i = 0;
        while ( i < 10000 ) {
            ft_vector.insert ( ft_vector.begin ( ) + 1, i );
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
        std::vector<int> std_vector;
        ft::vector<int> ft_vector;

        i = 0;
        while ( i < count ) {
            std_vector.push_back ( i );
            ft_vector.push_back ( i );
            ++i;
        }

        start = std::clock ( );
        while ( !std_vector.empty ( ) )
            std_vector.erase ( std_vector.end ( ) - 1 );
        std_time = std::clock ( ) - start;

        start = std::clock ( );
        while ( !ft_vector.empty ( ) )
            ft_vector.erase ( ft_vector.end ( ) - 1 );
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

    if ( failed != 0 )
        return ( 1 );
    return ( 0 );
}
