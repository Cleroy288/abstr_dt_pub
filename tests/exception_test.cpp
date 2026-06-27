#include "exception_test.hpp"

#include "../include/deque.hpp"
#include "../include/exception.hpp"
#include "../include/vector.hpp"
#include <cstdlib>
#include <iostream>
#include <string>

void test_exception ( ) {

    ft::exception ft_base;
    ft::exception ft_base_copy ( ft_base );
    ft::exception ft_base_assign;

    ft_base_assign = ft_base_copy;
    if ( std::string ( ft_base.what ( ) ) != "ft::exception" || std::string ( ft_base_assign.what ( ) ) != "ft::exception" ) {
        std::cout << "ERROR: exception base values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK base exception" << std::endl;
    }

    ft::length_error ft_length ( "length message" );

    if ( std::string ( ft_length.what ( ) ) != "length message" ) {
        std::cout << "ERROR: length_error message does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK length_error" << std::endl;
    }

    ft::out_of_range ft_range ( "range message" );

    if ( std::string ( ft_range.what ( ) ) != "range message" ) {
        std::cout << "ERROR: out_of_range message does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK out_of_range" << std::endl;
    }

    bool caught_length = false;
    bool caught_range = false;

    try {
        throw ft::length_error ( "length" );
    }
    catch ( ft::exception& e ) {
        caught_length = ( std::string ( e.what ( ) ) == "length" );
    }
    try {
        throw ft::out_of_range ( "range" );
    }
    catch ( ft::exception& e ) {
        caught_range = ( std::string ( e.what ( ) ) == "range" );
    }
    if ( caught_length != true || caught_range != true ) {
        std::cout << "ERROR: exception polymorphic catch values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK polymorphic catch" << std::endl;
    }

    ft::vector<int> ft_vector ( 1, 42 );
    bool caught_vector = false;

    try {
        ft_vector.at ( 2 );
    }
    catch ( ft::out_of_range& ) {
        caught_vector = true;
    }
    if ( caught_vector != true ) {
        std::cout << "ERROR: vector at exception value does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK vector at exception" << std::endl;
    }

    ft::deque<int> ft_deque ( 1, 42 );
    bool caught_deque = false;

    try {
        ft_deque.at ( 2 );
    }
    catch ( ft::out_of_range& ) {
        caught_deque = true;
    }
    if ( caught_deque != true ) {
        std::cout << "ERROR: deque at exception value does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK deque at exception" << std::endl;
    }
}
