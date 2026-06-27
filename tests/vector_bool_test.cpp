#include "vector_bool_test.hpp"

#include "../include/vector_bool.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

static bool same_bits ( const ft::vector<bool>& ft_v, const std::vector<bool>& std_v ) {
    if ( ft_v.size ( ) != std_v.size ( ) ) {
        return ( false );
    }
    for ( std::size_t i = 0; i < std_v.size ( ); ++i ) {
        if ( ft_v[i] != std_v[i] ) {
            return ( false );
        }
    }
    return ( true );
}

void test_vector_bool ( ) {

    {
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        if ( ft_v.size ( ) != std_v.size ( ) || ft_v.empty ( ) != std_v.empty ( ) ) {
            std::cout << "ERROR: vector<bool> default constructor values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK default constructor" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 70, true );
        std::vector<bool> std_v ( 70, true );

        if ( ft_v.size ( ) != std_v.size ( ) || !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> fill constructor values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK fill constructor" << std::endl;
        }
    }

    {
        bool source[6] = {true, false, true, true, false, true};
        ft::vector<bool> ft_v ( source, source + 6 );
        std::vector<bool> std_v ( source, source + 6 );

        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> range constructor values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK range constructor" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_src ( 65, true );
        ft_src[10] = false;
        std::vector<bool> std_src ( 65, true );
        std_src[10] = false;
        ft::vector<bool> ft_v ( ft_src );
        std::vector<bool> std_v ( std_src );

        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> copy constructor values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK copy constructor" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_src ( 80, true );
        std::vector<bool> std_src ( 80, true );
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        ft_v = ft_src;
        std_v = std_src;
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> operator= values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK operator=" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        ft_v.assign ( 100, true );
        std_v.assign ( 100, true );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> assign count values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK assign count" << std::endl;
        }
    }

    {
        bool source[5] = {true, true, false, true, false};
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        ft_v.assign ( source, source + 5 );
        std_v.assign ( source, source + 5 );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> assign range values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK assign range" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 3, true );
        std::vector<bool> std_v ( 3, true );
        ft::vector<bool>::allocator_type ft_alloc = ft_v.get_allocator ( );
        std::vector<bool>::allocator_type std_alloc = std_v.get_allocator ( );
        bool* ft_ptr = ft_alloc.allocate ( 1 );
        bool* std_ptr = std_alloc.allocate ( 1 );

        ft_alloc.construct ( ft_ptr, true );
        std_alloc.construct ( std_ptr, true );
        if ( *ft_ptr != *std_ptr ) {
            std::cout << "ERROR: vector<bool> get_allocator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK get_allocator" << std::endl;
        }
        ft_alloc.destroy ( ft_ptr );
        std_alloc.destroy ( std_ptr );
        ft_alloc.deallocate ( ft_ptr, 1 );
        std_alloc.deallocate ( std_ptr, 1 );
    }

    {
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        for ( int i = 0; i < 130; ++i ) {
            bool value = ( i % 2 ) == 0;
            ft_v.push_back ( value );
            std_v.push_back ( value );
        }
        ft::vector<bool>::iterator ft_it = ft_v.begin ( );
        std::vector<bool>::iterator std_it = std_v.begin ( );
        ft_it += 70;
        std_it += 70;
        bool mid_ft = *ft_it;
        bool mid_std = *std_it;
        bool last_ft = *( ft_v.end ( ) - 1 );
        bool last_std = *( std_v.end ( ) - 1 );
        if ( mid_ft != mid_std || last_ft != last_std || ( ft_v.end ( ) - ft_v.begin ( ) ) != static_cast<std::ptrdiff_t> ( ft_v.size ( ) ) ) {
            std::cout << "ERROR: vector<bool> iterator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK iterator" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        for ( int i = 0; i < 90; ++i ) {
            bool value = ( i % 3 ) == 0;
            ft_v.push_back ( value );
            std_v.push_back ( value );
        }
        ft::vector<bool>::reverse_iterator ft_rit = ft_v.rbegin ( );
        std::vector<bool>::reverse_iterator std_rit = std_v.rbegin ( );
        bool first_ft = *ft_rit;
        bool first_std = *std_rit;
        bool last_ft = *( ft_v.rend ( ) - 1 );
        bool last_std = *( std_v.rend ( ) - 1 );
        if ( first_ft != first_std || last_ft != last_std ) {
            std::cout << "ERROR: vector<bool> reverse iterator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK reverse iterator" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 75, true );
        std::vector<bool> std_v ( 75, true );

        ft_v[40] = false;
        std_v[40] = false;
        const ft::vector<bool>& const_ft = ft_v;
        const std::vector<bool>& const_std = std_v;
        ft::vector<bool>::const_iterator ft_it = const_ft.begin ( );
        std::vector<bool>::const_iterator std_it = const_std.begin ( );
        bool match = true;
        while ( ft_it != const_ft.end ( ) && std_it != const_std.end ( ) ) {
            if ( *ft_it != *std_it ) {
                match = false;
                break;
            }
            ++ft_it;
            ++std_it;
        }
        if ( !match ) {
            std::cout << "ERROR: vector<bool> const iterator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK const iterator" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        ft_v.reserve ( 200 );
        std_v.reserve ( 200 );
        if ( ft_v.size ( ) != std_v.size ( ) || ft_v.empty ( ) != std_v.empty ( ) || ( ft_v.max_size ( ) > 0 ) != ( std_v.max_size ( ) > 0 ) || ft_v.capacity ( ) < 200 || std_v.capacity ( ) < 200 ) {
            std::cout << "ERROR: vector<bool> capacity values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK size max_size capacity empty reserve" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 10, true );
        std::vector<bool> std_v ( 10, true );

        ft_v.resize ( 100, true );
        std_v.resize ( 100, true );
        ft_v.resize ( 30 );
        std_v.resize ( 30 );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> resize values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK resize" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 66, false );
        std::vector<bool> std_v ( 66, false );

        ft_v[0] = true;
        ft_v[65] = true;
        std_v[0] = true;
        std_v[65] = true;
        bool access_ft = ft_v[1];
        bool access_std = std_v[1];
        bool at_ft = ft_v.at ( 65 );
        bool at_std = std_v.at ( 65 );
        bool front_ft = ft_v.front ( );
        bool front_std = std_v.front ( );
        bool back_ft = ft_v.back ( );
        bool back_std = std_v.back ( );
        if ( access_ft != access_std || at_ft != at_std || front_ft != front_std || back_ft != back_std ) {
            std::cout << "ERROR: vector<bool> access values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK operator[] at front back" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 80, false );
        std::vector<bool> std_v ( 80, false );

        ft_v[0] = true;
        ft_v[31] = true;
        ft_v[64] = true;
        ft_v[79] = true;
        std_v[0] = true;
        std_v[31] = true;
        std_v[64] = true;
        std_v[79] = true;
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> proxy write values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK operator[] proxy write" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 5, true );
        std::vector<bool> std_v ( 5, true );
        bool ft_caught = false;
        bool std_caught = false;

        try {
            ft_v.at ( 99 );
        }
        catch ( ft::out_of_range& ) {
            ft_caught = true;
        }
        try {
            std_v.at ( 99 );
        }
        catch ( std::out_of_range& ) {
            std_caught = true;
        }
        if ( ft_caught != std_caught ) {
            std::cout << "ERROR: vector<bool> at exception values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK at exception" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        for ( int i = 0; i < 150; ++i ) {
            bool value = ( i % 5 ) == 0;
            ft_v.push_back ( value );
            std_v.push_back ( value );
        }
        ft_v.pop_back ( );
        std_v.pop_back ( );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> push_back pop_back values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK push_back pop_back" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 100, false );
        std::vector<bool> std_v ( 100, false );

        ft::vector<bool>::iterator ft_ret = ft_v.insert ( ft_v.begin ( ) + 50, true );
        std_v.insert ( std_v.begin ( ) + 50, true );
        if ( !same_bits ( ft_v, std_v ) || *ft_ret != true ) {
            std::cout << "ERROR: vector<bool> insert single values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert single" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 60, false );
        std::vector<bool> std_v ( 60, false );

        ft_v.insert ( ft_v.begin ( ) + 20, 40, true );
        std_v.insert ( std_v.begin ( ) + 20, 40, true );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> insert count values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert count" << std::endl;
        }
    }

    {
        bool source[10] = {true, false, true, false, true, false, true, false, true, false};
        ft::vector<bool> ft_v ( 30, true );
        std::vector<bool> std_v ( 30, true );

        ft_v.insert ( ft_v.begin ( ) + 5, source, source + 10 );
        std_v.insert ( std_v.begin ( ) + 5, source, source + 10 );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> insert range values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK insert range" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        for ( int i = 0; i < 80; ++i ) {
            bool value = ( i % 2 ) == 0;
            ft_v.push_back ( value );
            std_v.push_back ( value );
        }
        ft_v.erase ( ft_v.begin ( ) + 10 );
        std_v.erase ( std_v.begin ( ) + 10 );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> erase single values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK erase single" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        for ( int i = 0; i < 120; ++i ) {
            bool value = ( i % 3 ) == 0;
            ft_v.push_back ( value );
            std_v.push_back ( value );
        }
        ft_v.erase ( ft_v.begin ( ) + 10, ft_v.begin ( ) + 70 );
        std_v.erase ( std_v.begin ( ) + 10, std_v.begin ( ) + 70 );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> erase range values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK erase range" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v;
        std::vector<bool> std_v;

        for ( int i = 0; i < 100; ++i ) {
            bool value = ( i % 4 ) == 0;
            ft_v.push_back ( value );
            std_v.push_back ( value );
        }
        ft_v.flip ( );
        std_v.flip ( );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> flip values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK flip" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 70, false );
        std::vector<bool> std_v ( 70, false );

        ft_v[5].flip ( );
        ft_v[64].flip ( );
        std_v[5].flip ( );
        std_v[64].flip ( );
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> reference flip values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK reference flip" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 4, false );
        std::vector<bool> std_v ( 4, false );

        ft_v[0] = true;
        std_v[0] = true;
        ft::vector<bool>::swap ( ft_v[0], ft_v[1] );
        bool tmp = std_v[0];
        std_v[0] = std_v[1];
        std_v[1] = tmp;
        if ( !same_bits ( ft_v, std_v ) ) {
            std::cout << "ERROR: vector<bool> static swap values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK static swap reference" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_a ( 20, true );
        ft::vector<bool> ft_b ( 90, false );
        std::vector<bool> std_a ( 20, true );
        std::vector<bool> std_b ( 90, false );

        ft_a.swap ( ft_b );
        std_a.swap ( std_b );
        ft::swap ( ft_a, ft_b );
        std::swap ( std_a, std_b );
        if ( !same_bits ( ft_a, std_a ) || !same_bits ( ft_b, std_b ) ) {
            std::cout << "ERROR: vector<bool> swap values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK swap" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_v ( 50, true );
        std::vector<bool> std_v ( 50, true );

        ft_v.clear ( );
        std_v.clear ( );
        if ( ft_v.size ( ) != std_v.size ( ) || ft_v.empty ( ) != std_v.empty ( ) ) {
            std::cout << "ERROR: vector<bool> clear values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK clear" << std::endl;
        }
    }

    {
        ft::vector<bool> ft_a;
        ft::vector<bool> ft_b;
        std::vector<bool> std_a;
        std::vector<bool> std_b;

        ft_a.push_back ( true );
        ft_a.push_back ( false );
        ft_b.push_back ( true );
        ft_b.push_back ( true );
        std_a.push_back ( true );
        std_a.push_back ( false );
        std_b.push_back ( true );
        std_b.push_back ( true );
        if ( ( ft_a == ft_b ) != ( std_a == std_b ) || ( ft_a != ft_b ) != ( std_a != std_b ) || ( ft_a < ft_b ) != ( std_a < std_b ) || ( ft_a <= ft_b ) != ( std_a <= std_b ) || ( ft_a > ft_b ) != ( std_a > std_b ) || ( ft_a >= ft_b ) != ( std_a >= std_b ) ) {
            std::cout << "ERROR: vector<bool> relational operator values do not match" << std::endl;
            std::exit ( 1 );
        } else {
            std::cout << "OK relational operators" << std::endl;
        }
    }
}
