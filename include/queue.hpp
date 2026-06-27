#ifndef QUEUE_HPP
# define QUEUE_HPP

# include "deque.hpp"

namespace ft {

    template <typename T, typename Container = ft::deque<T> >
    class queue;

    template <typename T, typename Container>
    bool operator== ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator!= ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator< ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator<= ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator> ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator>= ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs );

    template <typename T, typename Container>
    class queue {
        public:

            typedef Container container_type;

            typedef typename container_type::value_type value_type;

            typedef typename container_type::reference reference;

            typedef typename container_type::const_reference const_reference;

            typedef typename container_type::size_type size_type;

        protected:

            container_type c;

        public:

            explicit queue ( const container_type& cont = container_type ( ) ) : c( cont ) {
            }

            bool empty ( ) const {
                return ( c.empty ( ) );
            }

            size_type size ( ) const {
                return ( c.size ( ) );
            }

            reference front ( ) {
                return ( c.front ( ) );
            }

            const_reference front ( ) const {
                return ( c.front ( ) );
            }

            reference back ( ) {
                return ( c.back ( ) );
            }

            const_reference back ( ) const {
                return ( c.back ( ) );
            }

            void push ( const value_type& value ) {
                c.push_back ( value );
            }

            void pop ( ) {
                c.pop_front ( );
            }

            friend bool operator== <T, Container> ( const queue& lhs, const queue& rhs );
            friend bool operator!= <T, Container> ( const queue& lhs, const queue& rhs );
            friend bool operator< <T, Container> ( const queue& lhs, const queue& rhs );
            friend bool operator<= <T, Container> ( const queue& lhs, const queue& rhs );
            friend bool operator> <T, Container> ( const queue& lhs, const queue& rhs );
            friend bool operator>= <T, Container> ( const queue& lhs, const queue& rhs );
    };

    template <typename T, typename Container>
    bool operator== ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs ) {
        return ( lhs.c == rhs.c );
    }

    template <typename T, typename Container>
    bool operator!= ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename T, typename Container>
    bool operator< ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs ) {
        return ( lhs.c < rhs.c );
    }

    template <typename T, typename Container>
    bool operator<= ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs ) {
        return ( !( rhs < lhs ) );
    }

    template <typename T, typename Container>
    bool operator> ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs ) {
        return ( rhs < lhs );
    }

    template <typename T, typename Container>
    bool operator>= ( const ft::queue<T, Container>& lhs, const ft::queue<T, Container>& rhs ) {
        return ( !( lhs < rhs ) );
    }
}

# include "priority_queue.hpp"

#endif
