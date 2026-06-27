#include "vector_test.hpp"

#include "../include/reverse_iterator.hpp"
#include "../include/vector.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

void test_vector ( ) {
    int values[5] = {4, 8, 15, 16, 23};
    int range_values[4] = {1, 2, 3, 4};
    int insert_values[3] = {70, 71, 72};

    {
        int pointer_values[4] = {10, 20, 30, 40};
        ft::reverse_iterator<int*> ft_pointer_iterator ( pointer_values + 4 );
        std::reverse_iterator<int*> std_pointer_iterator ( pointer_values + 4 );
        ft::reverse_iterator<const int*> ft_const_pointer_iterator ( ft_pointer_iterator );

        if ( *ft_pointer_iterator != *std_pointer_iterator || ft_pointer_iterator[2] != std_pointer_iterator[2] || ft_pointer_iterator.base ( ) != std_pointer_iterator.base ( ) || ft_const_pointer_iterator != ft_pointer_iterator ) {
            std::cout << "ERROR: reverse_iterator raw pointer values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK reverse_iterator raw pointer" << std::endl;
        }
    }

    ft::vector<int> ft_default;
    std::vector<int> std_default;

    if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
        std::cout << "ERROR: vector default constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK default constructor" << std::endl;
    }

    ft::vector<int> ft_fill ( 3, 42 );
    std::vector<int> std_fill ( 3, 42 );

    if ( ft_fill.size ( ) != std_fill.size ( ) || ft_fill[0] != std_fill[0] || ft_fill[2] != std_fill[2] ) {
        std::cout << "ERROR: vector fill constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK fill constructor" << std::endl;
    }

    ft::vector<int> ft_range ( values, values + 5 );
    std::vector<int> std_range ( values, values + 5 );

    if ( ft_range.size ( ) != std_range.size ( ) || ft_range.front ( ) != std_range.front ( ) || ft_range.back ( ) != std_range.back ( ) || ft_range[2] != std_range[2] ) {
        std::cout << "ERROR: vector range constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK range constructor" << std::endl;
    }

    ft::vector<int> ft_copy ( ft_range );
    std::vector<int> std_copy ( std_range );

    if ( ft_copy.size ( ) != std_copy.size ( ) || ft_copy[1] != std_copy[1] || ft_copy[4] != std_copy[4] ) {
        std::cout << "ERROR: vector copy constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK copy constructor" << std::endl;
    }

    ft::vector<int> ft_operator;
    std::vector<int> std_operator;

    ft_operator = ft_copy;
    std_operator = std_copy;
    if ( ft_operator.size ( ) != std_operator.size ( ) || ft_operator[0] != std_operator[0] || ft_operator[4] != std_operator[4] ) {
        std::cout << "ERROR: vector operator= values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator=" << std::endl;
    }

    ft::vector<int> ft_assign_count;
    std::vector<int> std_assign_count;

    ft_assign_count.assign ( 4, 9 );
    std_assign_count.assign ( 4, 9 );
    if ( ft_assign_count.size ( ) != std_assign_count.size ( ) || ft_assign_count[0] != std_assign_count[0] || ft_assign_count[3] != std_assign_count[3] ) {
        std::cout << "ERROR: vector assign count values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK assign count" << std::endl;
    }

    ft::vector<int> ft_assign_range;
    std::vector<int> std_assign_range;

    ft_assign_range.assign ( range_values, range_values + 4 );
    std_assign_range.assign ( range_values, range_values + 4 );
    if ( ft_assign_range.size ( ) != std_assign_range.size ( ) || ft_assign_range[0] != std_assign_range[0] || ft_assign_range[3] != std_assign_range[3] ) {
        std::cout << "ERROR: vector assign range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK assign range" << std::endl;
    }

    ft::vector<int>::allocator_type ft_alloc = ft_assign_range.get_allocator ( );
    std::vector<int>::allocator_type std_alloc = std_assign_range.get_allocator ( );
    int* ft_alloc_ptr = ft_alloc.allocate ( 1 );
    int* std_alloc_ptr = std_alloc.allocate ( 1 );

    ft_alloc.construct ( ft_alloc_ptr, 42 );
    std_alloc.construct ( std_alloc_ptr, 42 );
    if ( *ft_alloc_ptr != *std_alloc_ptr ) {
        std::cout << "ERROR: vector get_allocator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK get_allocator" << std::endl;
    }
    ft_alloc.destroy ( ft_alloc_ptr );
    std_alloc.destroy ( std_alloc_ptr );
    ft_alloc.deallocate ( ft_alloc_ptr, 1 );
    std_alloc.deallocate ( std_alloc_ptr, 1 );

    ft::vector<int>::iterator ft_it = ft_range.begin ( );
    std::vector<int>::iterator std_it = std_range.begin ( );

    ft_it += 2;
    std_it += 2;
    if ( *ft_it != *std_it || *( ft_range.end ( ) - 1 ) != *( std_range.end ( ) - 1 ) ) {
        std::cout << "ERROR: vector iterator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK iterator" << std::endl;
    }

    ft::vector<int>::reverse_iterator ft_rit = ft_range.rbegin ( );
    std::vector<int>::reverse_iterator std_rit = std_range.rbegin ( );

    if ( *ft_rit != *std_rit || *( ft_range.rend ( ) - 1 ) != *( std_range.rend ( ) - 1 ) ) {
        std::cout << "ERROR: vector reverse iterator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK reverse iterator" << std::endl;
    }

    ft::vector<int> ft_capacity;
    std::vector<int> std_capacity;

    ft_capacity.reserve ( 20 );
    std_capacity.reserve ( 20 );
    if ( ft_capacity.size ( ) != std_capacity.size ( ) || ft_capacity.empty ( ) != std_capacity.empty ( ) || ( ft_capacity.max_size ( ) > 0 ) != ( std_capacity.max_size ( ) > 0 ) || ft_capacity.capacity ( ) < 20 || std_capacity.capacity ( ) < 20 ) {
        std::cout << "ERROR: vector capacity values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK size max_size capacity empty reserve" << std::endl;
    }

    ft::vector<int> ft_resize ( values, values + 5 );
    std::vector<int> std_resize ( values, values + 5 );

    ft_resize.resize ( 7, 99 );
    std_resize.resize ( 7, 99 );
    ft_resize.resize ( 4 );
    std_resize.resize ( 4 );
    if ( ft_resize.size ( ) != std_resize.size ( ) || ft_resize[0] != std_resize[0] || ft_resize[3] != std_resize[3] ) {
        std::cout << "ERROR: vector resize values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK resize" << std::endl;
    }

    ft::vector<int> ft_access ( values, values + 5 );
    std::vector<int> std_access ( values, values + 5 );

    if ( ft_access[1] != std_access[1] || ft_access.at ( 2 ) != std_access.at ( 2 ) || ft_access.front ( ) != std_access.front ( ) || ft_access.back ( ) != std_access.back ( ) ) {
        std::cout << "ERROR: vector access values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator[] at front back" << std::endl;
    }

    bool ft_caught = false;
    bool std_caught = false;

    try {
        ft_access.at ( 99 );
    }
    catch ( ft::out_of_range& ) {
        ft_caught = true;
    }
    try {
        std_access.at ( 99 );
    }
    catch ( std::out_of_range& ) {
        std_caught = true;
    }
    if ( ft_caught != std_caught ) {
        std::cout << "ERROR: vector at exception values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK at exception" << std::endl;
    }

    ft::vector<int> ft_push;
    std::vector<int> std_push;

    ft_push.push_back ( 1 );
    ft_push.push_back ( 2 );
    ft_push.push_back ( 3 );
    ft_push.pop_back ( );
    std_push.push_back ( 1 );
    std_push.push_back ( 2 );
    std_push.push_back ( 3 );
    std_push.pop_back ( );
    if ( ft_push.size ( ) != std_push.size ( ) || ft_push.back ( ) != std_push.back ( ) ) {
        std::cout << "ERROR: vector push_back pop_back values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK push_back pop_back" << std::endl;
    }

    ft::vector<int> ft_insert_single ( values, values + 5 );
    std::vector<int> std_insert_single ( values, values + 5 );

    ft_insert_single.insert ( ft_insert_single.begin ( ) + 2, 42 );
    std_insert_single.insert ( std_insert_single.begin ( ) + 2, 42 );
    if ( ft_insert_single.size ( ) != std_insert_single.size ( ) || ft_insert_single[2] != std_insert_single[2] || ft_insert_single[3] != std_insert_single[3] ) {
        std::cout << "ERROR: vector insert single values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert single" << std::endl;
    }

    ft::vector<int> ft_insert_count ( values, values + 5 );
    std::vector<int> std_insert_count ( values, values + 5 );

    ft_insert_count.insert ( ft_insert_count.begin ( ) + 1, 3, 77 );
    std_insert_count.insert ( std_insert_count.begin ( ) + 1, 3, 77 );
    if ( ft_insert_count.size ( ) != std_insert_count.size ( ) || ft_insert_count[1] != std_insert_count[1] || ft_insert_count[3] != std_insert_count[3] ) {
        std::cout << "ERROR: vector insert count values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert count" << std::endl;
    }

    ft::vector<int> ft_insert_range ( values, values + 5 );
    std::vector<int> std_insert_range ( values, values + 5 );

    ft_insert_range.insert ( ft_insert_range.end ( ), insert_values, insert_values + 3 );
    std_insert_range.insert ( std_insert_range.end ( ), insert_values, insert_values + 3 );
    if ( ft_insert_range.size ( ) != std_insert_range.size ( ) || ft_insert_range[5] != std_insert_range[5] || ft_insert_range[7] != std_insert_range[7] ) {
        std::cout << "ERROR: vector insert range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert range" << std::endl;
    }

    ft::vector<int> ft_erase_single ( values, values + 5 );
    std::vector<int> std_erase_single ( values, values + 5 );

    ft_erase_single.erase ( ft_erase_single.begin ( ) + 1 );
    std_erase_single.erase ( std_erase_single.begin ( ) + 1 );
    if ( ft_erase_single.size ( ) != std_erase_single.size ( ) || ft_erase_single[1] != std_erase_single[1] || ft_erase_single[3] != std_erase_single[3] ) {
        std::cout << "ERROR: vector erase single values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK erase single" << std::endl;
    }

    ft::vector<int> ft_erase_range ( values, values + 5 );
    std::vector<int> std_erase_range ( values, values + 5 );

    ft_erase_range.erase ( ft_erase_range.begin ( ) + 1, ft_erase_range.begin ( ) + 3 );
    std_erase_range.erase ( std_erase_range.begin ( ) + 1, std_erase_range.begin ( ) + 3 );
    if ( ft_erase_range.size ( ) != std_erase_range.size ( ) || ft_erase_range[1] != std_erase_range[1] || ft_erase_range[2] != std_erase_range[2] ) {
        std::cout << "ERROR: vector erase range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK erase range" << std::endl;
    }

    ft::vector<int> ft_swap_a ( 2, 1 );
    ft::vector<int> ft_swap_b ( 3, 9 );
    std::vector<int> std_swap_a ( 2, 1 );
    std::vector<int> std_swap_b ( 3, 9 );

    ft_swap_a.swap ( ft_swap_b );
    std_swap_a.swap ( std_swap_b );
    ft::swap ( ft_swap_a, ft_swap_b );
    std::swap ( std_swap_a, std_swap_b );
    if ( ft_swap_a.size ( ) != std_swap_a.size ( ) || ft_swap_a.back ( ) != std_swap_a.back ( ) || ft_swap_b.size ( ) != std_swap_b.size ( ) || ft_swap_b.back ( ) != std_swap_b.back ( ) ) {
        std::cout << "ERROR: vector swap values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK swap" << std::endl;
    }

    ft::vector<int> ft_clear ( values, values + 5 );
    std::vector<int> std_clear ( values, values + 5 );

    ft_clear.clear ( );
    std_clear.clear ( );
    if ( ft_clear.size ( ) != std_clear.size ( ) || ft_clear.empty ( ) != std_clear.empty ( ) ) {
        std::cout << "ERROR: vector clear values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK clear" << std::endl;
    }

    ft::vector<int> ft_cmp_a;
    ft::vector<int> ft_cmp_b;
    std::vector<int> std_cmp_a;
    std::vector<int> std_cmp_b;

    ft_cmp_a.push_back ( 1 );
    ft_cmp_a.push_back ( 2 );
    ft_cmp_b.push_back ( 1 );
    ft_cmp_b.push_back ( 3 );
    std_cmp_a.push_back ( 1 );
    std_cmp_a.push_back ( 2 );
    std_cmp_b.push_back ( 1 );
    std_cmp_b.push_back ( 3 );
    if ( ( ft_cmp_a == ft_cmp_b ) != ( std_cmp_a == std_cmp_b ) || ( ft_cmp_a != ft_cmp_b ) != ( std_cmp_a != std_cmp_b ) || ( ft_cmp_a < ft_cmp_b ) != ( std_cmp_a < std_cmp_b ) || ( ft_cmp_a <= ft_cmp_b ) != ( std_cmp_a <= std_cmp_b ) || ( ft_cmp_a > ft_cmp_b ) != ( std_cmp_a > std_cmp_b ) || ( ft_cmp_a >= ft_cmp_b ) != ( std_cmp_a >= std_cmp_b ) ) {
        std::cout << "ERROR: vector relational operator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK relational operators" << std::endl;
    }
}
