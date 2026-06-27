#ifndef PRIORITY_QUEUE_HPP
# define PRIORITY_QUEUE_HPP

# include "less.hpp"
# include "vector.hpp"

namespace ft {

    template <
        typename T,
        typename Container = ft::vector<T>,
        typename Compare = ft::less<typename Container::value_type>
    >
    class priority_queue {
        public:

            typedef Container container_type;

            typedef Compare value_compare;

            typedef typename container_type::value_type value_type;

            typedef typename container_type::reference reference;

            typedef typename container_type::const_reference const_reference;

            typedef typename container_type::size_type size_type;

        protected:

            container_type c;

            value_compare comp;

        private:

            typedef typename container_type::iterator iterator;

            void _swap_value ( iterator lhs, iterator rhs ) {
                value_type tmp ( *lhs );

                *lhs = *rhs;
                *rhs = tmp;
            }

            bool _has_child ( size_type parent, size_type length ) const {
                size_type left_child;

                left_child = parent * 2 + 1;
                if ( left_child < length )
                    return ( true );
                else
                    return ( false );
            }

            size_type _best_child ( size_type parent, size_type length ) {
                size_type child;
                size_type right;

                child = parent * 2 + 1;

                right = child + 1;

                if ( right < length && comp ( *( c.begin ( ) + child ), *( c.begin ( ) + right ) ) )
                    child = right;
                return ( child );
            }

            void _sift_down ( size_type parent, size_type length ) {
                size_type child;
                iterator parent_it;
                iterator child_it;

                while ( _has_child ( parent, length ) ) {

                    child = _best_child ( parent, length );

                    parent_it = c.begin ( ) + parent;
                    child_it = c.begin ( ) + child;

                    if ( !comp ( *parent_it, *child_it ) )
                        return ;

                    _swap_value ( parent_it, child_it );

                    parent = child;
                }
            }

            void _sift_up ( size_type child ) {
                size_type parent;
                iterator parent_it;
                iterator child_it;

                while ( child > 0 ) {

                    parent = ( child - 1 ) / 2;
                    parent_it = c.begin ( ) + parent;
                    child_it = c.begin ( ) + child;

                    if ( !comp ( *parent_it, *child_it ) )
                        return ;

                    _swap_value ( parent_it, child_it );

                    child = parent;
                }
            }

            void _make_heap ( ) {
                size_type parent;

                if ( c.size ( ) < 2 )
                    return ;

                parent = ( c.size ( ) - 2 ) / 2 + 1;
                while ( parent > 0 ) {
                    --parent;

                    _sift_down ( parent, c.size ( ) );
                }
            }

            void _push_heap ( ) {
                if ( c.size ( ) > 1 )
                    _sift_up ( c.size ( ) - 1 );
            }

            void _pop_heap ( ) {
                if ( c.size ( ) < 2 )
                    return ;

                _swap_value ( c.begin ( ), c.end ( ) - 1 );

                _sift_down ( 0, c.size ( ) - 1 );
            }

        public:

            explicit priority_queue ( const value_compare& compare = value_compare ( ), const container_type& cont = container_type ( ) ) : c( cont ), comp( compare ) {
                _make_heap ( );
            }

            template <typename InputIterator>
            priority_queue ( InputIterator first, InputIterator last, const value_compare& compare = value_compare ( ), const container_type& cont = container_type ( ) ) : c( cont ), comp( compare ) {
                c.insert ( c.end ( ), first, last );
                _make_heap ( );
            }

            bool empty ( ) const {
                return ( c.empty ( ) );
            }

            size_type size ( ) const {
                return ( c.size ( ) );
            }

            const_reference top ( ) const {
                return ( c.front ( ) );
            }

            void push ( const value_type& value ) {
                c.push_back ( value );
                _push_heap ( );
            }

            void pop ( ) {
                _pop_heap ( );
                c.pop_back ( );
            }
    };
}

#endif
