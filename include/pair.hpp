#ifndef PAIR_HPP
#define PAIR_HPP

namespace ft {

    template <typename T1, typename T2>
    struct pair {

        typedef T1 first_type;

        typedef T2 second_type;

        first_type first;

        second_type second;

        pair ( ) : first ( ), second ( ) {
        }

        pair ( const first_type& first_value, const second_type& second_value ) : first( first_value ), second( second_value ) {
        }

        template <typename U, typename V>
        pair ( const pair<U, V>& other ) : first( other.first ), second( other.second ) {
        }
    };

    template <typename T1, typename T2>
    pair<T1, T2> make_pair ( T1 first, T2 second ) {
        return ( pair<T1, T2> ( first, second ) );
    }

    template <typename T1, typename T2>
    bool operator== ( const pair<T1, T2>& lhs, const pair<T1, T2>& rhs ) {
        return ( lhs.first == rhs.first && lhs.second == rhs.second );
    }

    template <typename T1, typename T2>
    bool operator!= ( const pair<T1, T2>& lhs, const pair<T1, T2>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename T1, typename T2>
    bool operator< ( const pair<T1, T2>& lhs, const pair<T1, T2>& rhs ) {
        if ( lhs.first < rhs.first )
            return ( true );
        if ( rhs.first < lhs.first )
            return ( false );
        return ( lhs.second < rhs.second );
    }

    template <typename T1, typename T2>
    bool operator<= ( const pair<T1, T2>& lhs, const pair<T1, T2>& rhs ) {
        return ( !( rhs < lhs ) );
    }

    template <typename T1, typename T2>
    bool operator> ( const pair<T1, T2>& lhs, const pair<T1, T2>& rhs ) {
        return ( rhs < lhs );
    }

    template <typename T1, typename T2>
    bool operator>= ( const pair<T1, T2>& lhs, const pair<T1, T2>& rhs ) {
        return ( !( lhs < rhs ) );
    }
}

#endif
