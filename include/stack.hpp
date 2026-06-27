# ifndef STACK_HPP
# define STACK_HPP

# include "deque.hpp"

namespace ft {

    template <typename T, typename Container = ft::deque<T> >
    class stack;

    template <typename T, typename Container>
    bool operator== ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator!= ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator< ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator<= ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator> ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs );

    template <typename T, typename Container>
    bool operator>= ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs );

    template <typename T, typename Container>
    class stack {

        public:

            typedef Container container_type;

            typedef typename Container::value_type value_type;

            typedef typename Container::size_type size_type;

        protected:

            container_type c;

        public:

            explicit stack ( const container_type& cont = container_type ( ) ) : c( cont ) {
            }

            bool empty ( ) const {
                return ( c.empty ( ) );
            }

            size_type size ( ) const {
                return ( c.size ( ) );
            }

            value_type& top ( ) {
                return ( c.back ( ) );
            }

            const value_type& top ( ) const {
                return ( c.back ( ) );
            }

            void push ( const value_type& value ) {
                c.push_back ( value );
            }

            void pop ( ) {
                c.pop_back ( );
            }

            friend bool operator== <T, Container> ( const stack& lhs, const stack& rhs );
            friend bool operator!= <T, Container> ( const stack& lhs, const stack& rhs );
            friend bool operator< <T, Container> ( const stack& lhs, const stack& rhs );
            friend bool operator<= <T, Container> ( const stack& lhs, const stack& rhs );
            friend bool operator> <T, Container> ( const stack& lhs, const stack& rhs );
            friend bool operator>= <T, Container> ( const stack& lhs, const stack& rhs );
    };

    template <typename T, typename Container>
    bool operator== ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs ) {
        return ( lhs.c == rhs.c );
    }

    template <typename T, typename Container>
    bool operator!= ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename T, typename Container>
    bool operator< ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs ) {
        return ( lhs.c < rhs.c );
    }

    template <typename T, typename Container>
    bool operator<= ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs ) {
        return ( !( rhs < lhs ) );
    }

    template <typename T, typename Container>
    bool operator> ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs ) {
        return ( rhs < lhs );
    }

    template <typename T, typename Container>
    bool operator>= ( const ft::stack<T, Container>& lhs, const ft::stack<T, Container>& rhs ) {
        return ( !( lhs < rhs ) );
    }

}

# endif
