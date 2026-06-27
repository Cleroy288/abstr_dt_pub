#include "pair_test.hpp"

#include "../include/pair.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>

void test_pair ( ) {

    ft::pair<int, std::string>::first_type ft_first_type = 42;
    ft::pair<int, std::string>::second_type ft_second_type = "value";
    std::pair<int, std::string>::first_type std_first_type = 42;
    std::pair<int, std::string>::second_type std_second_type = "value";

    if ( ft_first_type != std_first_type || ft_second_type != std_second_type ) {
        std::cout << "ERROR: pair typedef values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK typedef" << std::endl;
    }

    ft::pair<int, int> ft_default;
    std::pair<int, int> std_default;

    if ( ft_default.first != std_default.first || ft_default.second != std_default.second ) {
        std::cout << "ERROR: pair default constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK default constructor" << std::endl;
    }

    std::string val1 = "val1";
    std::string val2 = "val2";

    ft::pair<std::string, std::string> ft_value ( val1, val2 );
    std::pair<std::string, std::string> std_value ( val1, val2 );

    if ( ft_value.first != std_value.first || ft_value.second != std_value.second ) {
        std::cout << "ERROR: pair value constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK value constructor" << std::endl;
    }

    ft::pair<int*, int*> ft_null ( NULL, NULL );
    std::pair<int*, int*> std_null ( NULL, NULL );

    if ( ft_null.first != std_null.first || ft_null.second != std_null.second ) {
        std::cout << "ERROR: pair NULL values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK NULL values" << std::endl;
    }

    ft::pair<int, std::string> ft_copy_src ( 7, "copy" );
    std::pair<int, std::string> std_copy_src ( 7, "copy" );
    ft::pair<int, std::string> ft_copy ( ft_copy_src );
    std::pair<int, std::string> std_copy ( std_copy_src );

    if ( ft_copy.first != std_copy.first || ft_copy.second != std_copy.second ) {
        std::cout << "ERROR: pair copy constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK copy constructor" << std::endl;
    }

    ft::pair<int, int> ft_convert_src ( 10, 20 );
    std::pair<int, int> std_convert_src ( 10, 20 );
    ft::pair<long, long> ft_convert ( ft_convert_src );
    std::pair<long, long> std_convert ( std_convert_src );

    if ( ft_convert.first != std_convert.first || ft_convert.second != std_convert.second ) {
        std::cout << "ERROR: pair conversion constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK conversion constructor" << std::endl;
    }

    ft::pair<const int, std::string> ft_const_key ( ft_copy_src );
    std::pair<const int, std::string> std_const_key ( std_copy_src );

    if ( ft_const_key.first != std_const_key.first || ft_const_key.second != std_const_key.second ) {
        std::cout << "ERROR: pair const key values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK const key conversion" << std::endl;
    }

    ft::pair<int, std::string> ft_assign;
    std::pair<int, std::string> std_assign;

    ft_assign = ft_copy_src;
    std_assign = std_copy_src;
    if ( ft_assign.first != std_assign.first || ft_assign.second != std_assign.second ) {
        std::cout << "ERROR: pair assignment values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK assignment" << std::endl;
    }

    ft::pair<int, std::string> ft_made = ft::make_pair ( 99, std::string ( "made" ) );
    std::pair<int, std::string> std_made = std::make_pair ( 99, std::string ( "made" ) );

    if ( ft_made.first != std_made.first || ft_made.second != std_made.second ) {
        std::cout << "ERROR: make_pair values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK make_pair" << std::endl;
    }

    ft::pair<int, int> ft_equal_one ( 1, 2 );
    ft::pair<int, int> ft_equal_two ( 1, 2 );
    std::pair<int, int> std_equal_one ( 1, 2 );
    std::pair<int, int> std_equal_two ( 1, 2 );

    if ( ( ft_equal_one == ft_equal_two ) != ( std_equal_one == std_equal_two ) ) {
        std::cout << "ERROR: operator == result does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator ==" << std::endl;
    }

    ft::pair<int, int> ft_not_equal_one ( 1, 2 );
    ft::pair<int, int> ft_not_equal_two ( 1, 3 );
    std::pair<int, int> std_not_equal_one ( 1, 2 );
    std::pair<int, int> std_not_equal_two ( 1, 3 );

    if ( ( ft_not_equal_one != ft_not_equal_two ) != ( std_not_equal_one != std_not_equal_two ) ) {
        std::cout << "ERROR: operator != result does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator !=" << std::endl;
    }

    ft::pair<int, int> ft_less_one ( 1, 99 );
    ft::pair<int, int> ft_less_two ( 2, 0 );
    std::pair<int, int> std_less_one ( 1, 99 );
    std::pair<int, int> std_less_two ( 2, 0 );

    if ( ( ft_less_one < ft_less_two ) != ( std_less_one < std_less_two ) ) {
        std::cout << "ERROR: operator < result does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator <" << std::endl;
    }

    ft::pair<int, int> ft_less_equal_one ( 1, 2 );
    ft::pair<int, int> ft_less_equal_two ( 1, 2 );
    std::pair<int, int> std_less_equal_one ( 1, 2 );
    std::pair<int, int> std_less_equal_two ( 1, 2 );

    if ( ( ft_less_equal_one <= ft_less_equal_two ) != ( std_less_equal_one <= std_less_equal_two ) ) {
        std::cout << "ERROR: operator <= result does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator <=" << std::endl;
    }

    ft::pair<int, int> ft_greater_one ( 2, 0 );
    ft::pair<int, int> ft_greater_two ( 1, 99 );
    std::pair<int, int> std_greater_one ( 2, 0 );
    std::pair<int, int> std_greater_two ( 1, 99 );

    if ( ( ft_greater_one > ft_greater_two ) != ( std_greater_one > std_greater_two ) ) {
        std::cout << "ERROR: operator > result does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator >" << std::endl;
    }

    ft::pair<int, int> ft_greater_equal_one ( 2, 0 );
    ft::pair<int, int> ft_greater_equal_two ( 1, 99 );
    std::pair<int, int> std_greater_equal_one ( 2, 0 );
    std::pair<int, int> std_greater_equal_two ( 1, 99 );

    if ( ( ft_greater_equal_one >= ft_greater_equal_two ) != ( std_greater_equal_one >= std_greater_equal_two ) ) {
        std::cout << "ERROR: operator >= result does not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator >=" << std::endl;
    }

    std::cout << "OK pair tests success" << std::endl;
}
