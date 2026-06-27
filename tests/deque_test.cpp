#include "deque_test.hpp"

#include "../include/deque.hpp"
#include <cstdlib>
#include <deque>
#include <iostream>
#include <stdexcept>

struct deque_throwing_value {
    static int alive;
    static int copies_before_throw;

    deque_throwing_value ( ) {
        ++alive;
    }

    deque_throwing_value ( const deque_throwing_value& ) {
        if ( copies_before_throw == 0 )
            throw 1;
        --copies_before_throw;
        ++alive;
    }

    ~deque_throwing_value ( ) {
        --alive;
    }
};

int deque_throwing_value::alive = 0;
int deque_throwing_value::copies_before_throw = 0;

struct deque_allocator_state {
    int allocations;
    int deallocations;
};

template <typename T>
class deque_tracking_allocator {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef std::size_t size_type;
        typedef std::ptrdiff_t difference_type;

        template <typename U>
        struct rebind {
            typedef deque_tracking_allocator<U> other;
        };

        deque_allocator_state* state;

        explicit deque_tracking_allocator ( deque_allocator_state* allocator_state = NULL ) : state( allocator_state ) {
        }

        template <typename U>
        deque_tracking_allocator ( const deque_tracking_allocator<U>& other ) : state( other.state ) {
        }

        pointer address ( reference value ) const {
            return ( &value );
        }

        const_pointer address ( const_reference value ) const {
            return ( &value );
        }

        pointer allocate ( size_type n, const void* = NULL ) {
            if ( state != NULL )
                ++state->allocations;
            return ( std::allocator<T> ( ).allocate ( n ) );
        }

        void deallocate ( pointer memory, size_type n ) {
            if ( state != NULL )
                ++state->deallocations;
            std::allocator<T> ( ).deallocate ( memory, n );
        }

        void construct ( pointer memory, const_reference value ) {
            std::allocator<T> ( ).construct ( memory, value );
        }

        void destroy ( pointer memory ) {
            std::allocator<T> ( ).destroy ( memory );
        }

        size_type max_size ( ) const {
            return ( std::allocator<T> ( ).max_size ( ) );
        }

        template <typename U>
        bool operator== ( const deque_tracking_allocator<U>& other ) const {
            return ( state == other.state );
        }

        template <typename U>
        bool operator!= ( const deque_tracking_allocator<U>& other ) const {
            return ( state != other.state );
        }
};

void test_deque ( ) {
    int values[5] = {4, 8, 15, 16, 23};
    int range_values[4] = {1, 2, 3, 4};
    int insert_values[3] = {70, 71, 72};
    int i;

    ft::deque<int> ft_default;
    std::deque<int> std_default;

    if ( ft_default.size ( ) != std_default.size ( ) || ft_default.empty ( ) != std_default.empty ( ) ) {
        std::cout << "ERROR: deque default constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK default constructor" << std::endl;
    }

    ft::deque<int> ft_fill ( 3, 42 );
    std::deque<int> std_fill ( 3, 42 );

    if ( ft_fill.size ( ) != std_fill.size ( ) || ft_fill[0] != std_fill[0] || ft_fill[2] != std_fill[2] ) {
        std::cout << "ERROR: deque fill constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK fill constructor" << std::endl;
    }

    {
        deque_throwing_value value;
        bool exception_caught;

        exception_caught = false;
        deque_throwing_value::copies_before_throw = 3;
        try {
            ft::deque<deque_throwing_value> failed_deque ( 5, value );
        }
        catch (...) {
            exception_caught = true;
        }
        if ( exception_caught == false || deque_throwing_value::alive != 1 ) {
            std::cout << "ERROR: deque constructor leaked values after exception" << std::endl;
            std::exit ( 1 );
    } else {
        std::cout << "OK constructor exception cleanup" << std::endl;
    }
    }

    {
        deque_allocator_state allocator_state;

        allocator_state.allocations = 0;
        allocator_state.deallocations = 0;
        {
            deque_tracking_allocator<int> allocator ( &allocator_state );
            ft::deque<int, deque_tracking_allocator<int> > tracked_deque ( allocator );

            tracked_deque.push_back ( 42 );
            if ( allocator_state.allocations < 2 ) {
                std::cout << "ERROR: deque map does not use allocator rebind" << std::endl;
                std::exit ( 1 );
            }
        }
        if ( allocator_state.allocations != allocator_state.deallocations ) {
            std::cout << "ERROR: deque allocator allocation/deallocation mismatch" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK allocator rebind" << std::endl;
        }
    }

    ft::deque<int> ft_range ( values, values + 5 );
    std::deque<int> std_range ( values, values + 5 );

    if ( ft_range.size ( ) != std_range.size ( ) || ft_range.front ( ) != std_range.front ( ) || ft_range.back ( ) != std_range.back ( ) || ft_range[2] != std_range[2] ) {
        std::cout << "ERROR: deque range constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK range constructor" << std::endl;
    }

    ft::deque<int> ft_copy ( ft_range );
    std::deque<int> std_copy ( std_range );

    if ( ft_copy.size ( ) != std_copy.size ( ) || ft_copy[1] != std_copy[1] || ft_copy[4] != std_copy[4] ) {
        std::cout << "ERROR: deque copy constructor values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK copy constructor" << std::endl;
    }

    ft::deque<int> ft_operator;
    std::deque<int> std_operator;

    ft_operator = ft_copy;
    std_operator = std_copy;
    if ( ft_operator.size ( ) != std_operator.size ( ) || ft_operator[0] != std_operator[0] || ft_operator[4] != std_operator[4] ) {
        std::cout << "ERROR: deque operator= values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK operator=" << std::endl;
    }

    ft::deque<int> ft_assign_count;
    std::deque<int> std_assign_count;

    ft_assign_count.assign ( 4, 9 );
    std_assign_count.assign ( 4, 9 );
    if ( ft_assign_count.size ( ) != std_assign_count.size ( ) || ft_assign_count[0] != std_assign_count[0] || ft_assign_count[3] != std_assign_count[3] ) {
        std::cout << "ERROR: deque assign count values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK assign count" << std::endl;
    }

    ft::deque<int> ft_assign_range;
    std::deque<int> std_assign_range;

    ft_assign_range.assign ( range_values, range_values + 4 );
    std_assign_range.assign ( range_values, range_values + 4 );
    if ( ft_assign_range.size ( ) != std_assign_range.size ( ) || ft_assign_range[0] != std_assign_range[0] || ft_assign_range[3] != std_assign_range[3] ) {
        std::cout << "ERROR: deque assign range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK assign range" << std::endl;
    }

    ft::deque<int>::allocator_type ft_alloc = ft_assign_range.get_allocator ( );
    std::deque<int>::allocator_type std_alloc = std_assign_range.get_allocator ( );
    int* ft_alloc_ptr = ft_alloc.allocate ( 1 );
    int* std_alloc_ptr = std_alloc.allocate ( 1 );

    ft_alloc.construct ( ft_alloc_ptr, 42 );
    std_alloc.construct ( std_alloc_ptr, 42 );
    if ( *ft_alloc_ptr != *std_alloc_ptr ) {
        std::cout << "ERROR: deque get_allocator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK get_allocator" << std::endl;
    }
    ft_alloc.destroy ( ft_alloc_ptr );
    std_alloc.destroy ( std_alloc_ptr );
    ft_alloc.deallocate ( ft_alloc_ptr, 1 );
    std_alloc.deallocate ( std_alloc_ptr, 1 );

    ft::deque<int>::iterator ft_it = ft_range.begin ( );
    std::deque<int>::iterator std_it = std_range.begin ( );

    ft_it += 2;
    std_it += 2;
    if ( *ft_it != *std_it || *( ft_range.end ( ) - 1 ) != *( std_range.end ( ) - 1 ) ) {
        std::cout << "ERROR: deque iterator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK iterator" << std::endl;
    }

    ft::deque<int>::iterator ft_mutable_iterator = ft_range.begin ( );
    ft::deque<int>::const_iterator ft_readonly_iterator = ft_mutable_iterator;

    if ( !( ft_mutable_iterator == ft_readonly_iterator ) || !( ft_readonly_iterator == ft_mutable_iterator ) || ft_mutable_iterator - ft_readonly_iterator != 0 || ft_readonly_iterator - ft_mutable_iterator != 0 ) {
        std::cout << "ERROR: deque mixed iterator comparisons do not work" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK mixed iterator comparisons" << std::endl;
    }

    ft::deque<int>::reverse_iterator ft_rit = ft_range.rbegin ( );
    std::deque<int>::reverse_iterator std_rit = std_range.rbegin ( );

    if ( *ft_rit != *std_rit || *( ft_range.rend ( ) - 1 ) != *( std_range.rend ( ) - 1 ) ) {
        std::cout << "ERROR: deque reverse iterator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK reverse iterator" << std::endl;
    }

    ft::deque<int> ft_size;
    std::deque<int> std_size;

    if ( ft_size.size ( ) != std_size.size ( ) || ft_size.empty ( ) != std_size.empty ( ) || ( ft_size.max_size ( ) > 0 ) != ( std_size.max_size ( ) > 0 ) ) {
        std::cout << "ERROR: deque size values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK size max_size empty" << std::endl;
    }

    ft::deque<int> ft_resize ( values, values + 5 );
    std::deque<int> std_resize ( values, values + 5 );

    ft_resize.resize ( 7, 99 );
    std_resize.resize ( 7, 99 );
    ft_resize.resize ( 4 );
    std_resize.resize ( 4 );
    if ( ft_resize.size ( ) != std_resize.size ( ) || ft_resize[0] != std_resize[0] || ft_resize[3] != std_resize[3] ) {
        std::cout << "ERROR: deque resize values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK resize" << std::endl;
    }

    ft::deque<int> ft_access ( values, values + 5 );
    std::deque<int> std_access ( values, values + 5 );

    if ( ft_access[1] != std_access[1] || ft_access.at ( 2 ) != std_access.at ( 2 ) || ft_access.front ( ) != std_access.front ( ) || ft_access.back ( ) != std_access.back ( ) ) {
        std::cout << "ERROR: deque access values do not match" << std::endl;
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
        std::cout << "ERROR: deque at exception values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK at exception" << std::endl;
    }

    ft::deque<int> ft_push;
    std::deque<int> std_push;

    ft_push.push_back ( 1 );
    ft_push.push_back ( 2 );
    ft_push.push_front ( 9 );
    ft_push.pop_back ( );
    ft_push.pop_front ( );
    std_push.push_back ( 1 );
    std_push.push_back ( 2 );
    std_push.push_front ( 9 );
    std_push.pop_back ( );
    std_push.pop_front ( );
    if ( ft_push.size ( ) != std_push.size ( ) || ft_push.front ( ) != std_push.front ( ) || ft_push.back ( ) != std_push.back ( ) ) {
        std::cout << "ERROR: deque push pop values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK push pop" << std::endl;
    }

    ft::deque<int> ft_insert_single ( values, values + 5 );
    std::deque<int> std_insert_single ( values, values + 5 );

    ft_insert_single.insert ( ft_insert_single.begin ( ) + 2, 42 );
    std_insert_single.insert ( std_insert_single.begin ( ) + 2, 42 );
    if ( ft_insert_single.size ( ) != std_insert_single.size ( ) || ft_insert_single[2] != std_insert_single[2] || ft_insert_single[3] != std_insert_single[3] ) {
        std::cout << "ERROR: deque insert single values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert single" << std::endl;
    }

    ft::deque<int> ft_insert_count ( values, values + 5 );
    std::deque<int> std_insert_count ( values, values + 5 );

    ft_insert_count.insert ( ft_insert_count.begin ( ) + 1, 3, 77 );
    std_insert_count.insert ( std_insert_count.begin ( ) + 1, 3, 77 );
    if ( ft_insert_count.size ( ) != std_insert_count.size ( ) || ft_insert_count[1] != std_insert_count[1] || ft_insert_count[3] != std_insert_count[3] ) {
        std::cout << "ERROR: deque insert count values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert count" << std::endl;
    }

    ft::deque<int> ft_insert_range ( values, values + 5 );
    std::deque<int> std_insert_range ( values, values + 5 );

    ft_insert_range.insert ( ft_insert_range.end ( ), insert_values, insert_values + 3 );
    std_insert_range.insert ( std_insert_range.end ( ), insert_values, insert_values + 3 );
    if ( ft_insert_range.size ( ) != std_insert_range.size ( ) || ft_insert_range[5] != std_insert_range[5] || ft_insert_range[7] != std_insert_range[7] ) {
        std::cout << "ERROR: deque insert range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK insert range" << std::endl;
    }

    ft::deque<int> ft_erase_single ( values, values + 5 );
    std::deque<int> std_erase_single ( values, values + 5 );

    ft_erase_single.erase ( ft_erase_single.begin ( ) + 1 );
    std_erase_single.erase ( std_erase_single.begin ( ) + 1 );
    if ( ft_erase_single.size ( ) != std_erase_single.size ( ) || ft_erase_single[1] != std_erase_single[1] || ft_erase_single[3] != std_erase_single[3] ) {
        std::cout << "ERROR: deque erase single values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK erase single" << std::endl;
    }

    ft::deque<int> ft_erase_range ( values, values + 5 );
    std::deque<int> std_erase_range ( values, values + 5 );

    ft_erase_range.erase ( ft_erase_range.begin ( ) + 1, ft_erase_range.begin ( ) + 3 );
    std_erase_range.erase ( std_erase_range.begin ( ) + 1, std_erase_range.begin ( ) + 3 );
    if ( ft_erase_range.size ( ) != std_erase_range.size ( ) || ft_erase_range[1] != std_erase_range[1] || ft_erase_range[2] != std_erase_range[2] ) {
        std::cout << "ERROR: deque erase range values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK erase range" << std::endl;
    }

    ft::deque<int> ft_swap_a ( 2, 1 );
    ft::deque<int> ft_swap_b ( 3, 9 );
    std::deque<int> std_swap_a ( 2, 1 );
    std::deque<int> std_swap_b ( 3, 9 );

    ft_swap_a.swap ( ft_swap_b );
    std_swap_a.swap ( std_swap_b );
    ft::swap ( ft_swap_a, ft_swap_b );
    std::swap ( std_swap_a, std_swap_b );
    if ( ft_swap_a.size ( ) != std_swap_a.size ( ) || ft_swap_a.back ( ) != std_swap_a.back ( ) || ft_swap_b.size ( ) != std_swap_b.size ( ) || ft_swap_b.back ( ) != std_swap_b.back ( ) ) {
        std::cout << "ERROR: deque swap values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK swap" << std::endl;
    }

    ft::deque<int> ft_stable_a;
    ft::deque<int> ft_stable_b;

    ft_stable_a.push_back ( 10 );
    ft_stable_a.push_back ( 20 );
    ft_stable_b.push_back ( 90 );
    ft::deque<int>::iterator ft_stable_iterator = ft_stable_a.begin ( );
    int* ft_stable_pointer = &( *ft_stable_iterator );
    int& ft_stable_reference = *ft_stable_iterator;
    ft_stable_a.swap ( ft_stable_b );
    if ( *ft_stable_iterator != 10 || *ft_stable_pointer != 10 || ft_stable_reference != 10 || ft_stable_iterator != ft_stable_b.begin ( ) ) {
        std::cout << "ERROR: deque swap invalidated an iterator, pointer or reference" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK swap iterator stability" << std::endl;
    }

    ft::deque<int> ft_clear ( values, values + 5 );
    std::deque<int> std_clear ( values, values + 5 );

    ft_clear.clear ( );
    std_clear.clear ( );
    if ( ft_clear.size ( ) != std_clear.size ( ) || ft_clear.empty ( ) != std_clear.empty ( ) ) {
        std::cout << "ERROR: deque clear values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK clear" << std::endl;
    }

    ft::deque<int> ft_blocks;
    std::deque<int> std_blocks;

    i = 0;
    while ( i < 400 ) {
        ft_blocks.push_back ( i );
        std_blocks.push_back ( i );
        ++i;
    }
    i = 0;
    while ( i < 200 ) {
        ft_blocks.push_front ( 1000 + i );
        std_blocks.push_front ( 1000 + i );
        ++i;
    }
    ft_blocks.pop_front ( );
    ft_blocks.pop_back ( );
    std_blocks.pop_front ( );
    std_blocks.pop_back ( );
    if ( ft_blocks.size ( ) != std_blocks.size ( ) || ft_blocks.front ( ) != std_blocks.front ( ) || ft_blocks.back ( ) != std_blocks.back ( ) || ft_blocks[100] != std_blocks[100] ) {
        std::cout << "ERROR: deque block growth values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK block growth" << std::endl;
    }

    ft::deque<int> ft_cmp_a;
    ft::deque<int> ft_cmp_b;
    std::deque<int> std_cmp_a;
    std::deque<int> std_cmp_b;

    ft_cmp_a.push_back ( 1 );
    ft_cmp_a.push_back ( 2 );
    ft_cmp_b.push_back ( 1 );
    ft_cmp_b.push_back ( 3 );
    std_cmp_a.push_back ( 1 );
    std_cmp_a.push_back ( 2 );
    std_cmp_b.push_back ( 1 );
    std_cmp_b.push_back ( 3 );
    if ( ( ft_cmp_a == ft_cmp_b ) != ( std_cmp_a == std_cmp_b ) || ( ft_cmp_a != ft_cmp_b ) != ( std_cmp_a != std_cmp_b ) || ( ft_cmp_a < ft_cmp_b ) != ( std_cmp_a < std_cmp_b ) || ( ft_cmp_a <= ft_cmp_b ) != ( std_cmp_a <= std_cmp_b ) || ( ft_cmp_a > ft_cmp_b ) != ( std_cmp_a > std_cmp_b ) || ( ft_cmp_a >= ft_cmp_b ) != ( std_cmp_a >= std_cmp_b ) ) {
        std::cout << "ERROR: deque relational operator values do not match" << std::endl;
        std::exit ( 1 );
    } else {
        std::cout << "OK relational operators" << std::endl;
    }
}
