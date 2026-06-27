#ifndef LIST_HPP
#define LIST_HPP

# include <memory>
# include <cstddef>
# include <iterator>
# include <limits>
# include "reverse_iterator.hpp"
# include "type_traits.hpp"

namespace ft {

    template <typename T, typename Alloc = std::allocator<T> >
    class list {

        public:

            typedef T value_type;
            typedef Alloc allocator_type;
            typedef typename allocator_type::reference reference;
            typedef typename allocator_type::const_reference const_reference;
            typedef typename allocator_type::pointer pointer;
            typedef typename allocator_type::const_pointer const_pointer;
            typedef typename allocator_type::size_type size_type;
            typedef typename allocator_type::difference_type difference_type;

        private:

            struct _node_base {

                _node_base* _prev;

                _node_base* _next;

                _node_base ( ) : _prev( NULL ), _next( NULL ) {
                }
            };

            struct _node : public _node_base {

                value_type _data;

                _node ( const value_type& value ) : _node_base ( ), _data( value ) {
                }

                value_type& _value ( ) {
                    return ( _data );
                }
            };

            typedef typename Alloc::template rebind<_node>::other _node_allocator;

        public:
            class const_iterator;

            class iterator {
                public:

                    typedef std::bidirectional_iterator_tag iterator_category;
                    typedef T value_type;
                    typedef typename allocator_type::difference_type difference_type;
                    typedef T* pointer;
                    typedef T& reference;

                private:

                    _node_base* _ptr;

                    iterator ( _node_base* node ) : _ptr( node ) {
                    }

                    friend class list;
                    friend class const_iterator;

                public:

                    iterator ( ) : _ptr( NULL ) {
                    }

                    reference operator* ( ) const {
                        return ( static_cast<_node*>( _ptr )->_value ( ) );
                    }

                    pointer operator-> ( ) const {
                        return ( &( static_cast<_node*>( _ptr )->_value ( ) ) );
                    }

                    iterator& operator++ ( ) {
                        _ptr = _ptr->_next;
                        return ( *this );
                    }

                    iterator operator++ ( int ) {
                        iterator tmp ( *this );

                        _ptr = _ptr->_next;
                        return ( tmp );
                    }

                    iterator& operator-- ( ) {
                        _ptr = _ptr->_prev;
                        return ( *this );
                    }

                    iterator operator-- ( int ) {
                        iterator tmp ( *this );

                        _ptr = _ptr->_prev;
                        return ( tmp );
                    }

                    bool operator== ( const iterator& other ) const {
                        return ( _ptr == other._ptr );
                    }

                    bool operator== ( const const_iterator& other ) const;

                    bool operator!= ( const iterator& other ) const {
                        return ( _ptr != other._ptr );
                    }

                    bool operator!= ( const const_iterator& other ) const;
            };

            class const_iterator {
                public:
                    typedef std::bidirectional_iterator_tag iterator_category;
                    typedef T value_type;
                    typedef typename allocator_type::difference_type difference_type;
                    typedef const T* pointer;
                    typedef const T& reference;

                private:

                    _node_base* _ptr;

                    const_iterator ( _node_base* node ) : _ptr( node ) {
                    }

                    friend class list;
                    friend class iterator;

                public:
                    const_iterator ( ) : _ptr( NULL ) {
                    }

                    const_iterator ( const iterator& other ) : _ptr( other._ptr ) {
                    }

                    reference operator* ( ) const {
                        return ( static_cast<_node*>( _ptr )->_value ( ) );
                    }

                    pointer operator-> ( ) const {
                        return ( &( static_cast<_node*>( _ptr )->_value ( ) ) );
                    }

                    const_iterator& operator++ ( ) {
                        _ptr = _ptr->_next;
                        return ( *this );
                    }

                    const_iterator operator++ ( int ) {
                        const_iterator tmp ( *this );

                        _ptr = _ptr->_next;
                        return ( tmp );
                    }

                    const_iterator& operator-- ( ) {
                        _ptr = _ptr->_prev;
                        return ( *this );
                    }

                    const_iterator operator-- ( int ) {
                        const_iterator tmp ( *this );

                        _ptr = _ptr->_prev;
                        return ( tmp );
                    }

                    bool operator== ( const const_iterator& other ) const {
                        return ( _ptr == other._ptr );
                    }

                    bool operator== ( const iterator& other ) const {
                        return ( _ptr == other._ptr );
                    }

                    bool operator!= ( const const_iterator& other ) const {
                        return ( _ptr != other._ptr );
                    }

                    bool operator!= ( const iterator& other ) const {
                        return ( _ptr != other._ptr );
                    }
            };

            typedef ft::reverse_iterator<iterator> reverse_iterator;
            typedef ft::reverse_iterator<const_iterator> const_reverse_iterator;

        private:

            struct _less_than {
                bool operator() ( const value_type& a, const value_type& b ) const {
                    return ( a < b );
                }
            };

            struct _equal_to {
                bool operator() ( const value_type& a, const value_type& b ) const {
                    return ( a == b );
                }
            };

            allocator_type  _alloc;

            _node_allocator _node_alloc;

            _node_base      _end;

            size_type       _size;

            void _init ( ) {
                _end._prev = &_end;
                _end._next = &_end;
            }

            _node_base* _end_link ( ) const {
                return ( const_cast<_node_base*>( &_end ) );
            }

            _node* _create_node ( const value_type& value ) {
                _node* node;

                node = _node_alloc.allocate ( 1 );
                try {

                    _node_alloc.construct ( node, _node ( value ) );
                }
                catch (...) {

                    _node_alloc.deallocate ( node, 1 );
                    throw;
                }
                return ( node );
            }

            void _destroy_node ( _node* node ) {
                _node_alloc.destroy ( node );
                _node_alloc.deallocate ( node, 1 );
            }

            void _link ( _node_base* position, _node_base* first, _node_base* last ) {

                first->_prev = position->_prev;

                last->_next = position;

                position->_prev->_next = first;

                position->_prev = last;
            }

            void _unlink ( _node_base* first, _node_base* last ) {

                first->_prev->_next = last->_next;

                last->_next->_prev = first->_prev;
            }

            void _transfer ( iterator position, iterator first, iterator last ) {
                _node_base* first_node;
                _node_base* last_node;

                if ( first == last || position == last )
                    return ;

                first_node = first._ptr;

                last_node = last._ptr->_prev;

                _unlink ( first_node, last_node );

                _link ( position._ptr, first_node, last_node );
            }

            size_type _distance ( iterator first, iterator last ) const {
                size_type n;

                n = 0;
                while ( first != last ) {
                    ++n;
                    ++first;
                }
                return ( n );
            }

            template <typename Integer>
            void _assign_dispatch ( Integer n, Integer value, ft::true_type ) {
                assign ( static_cast<size_type>( n ), static_cast<value_type>( value ) );
            }

            template <typename InputIterator>
            void _assign_dispatch ( InputIterator first, InputIterator last, ft::false_type ) {
                list tmp ( _alloc );

                while ( first != last ) {
                    tmp.push_back ( *first );
                    ++first;
                }

                swap ( tmp );
            }

            template <typename Integer>
            void _insert_dispatch ( iterator position, Integer n, Integer value, ft::true_type ) {
                insert ( position, static_cast<size_type>( n ), static_cast<value_type>( value ) );
            }

            template <typename InputIterator>
            void _insert_dispatch ( iterator position, InputIterator first, InputIterator last, ft::false_type ) {
                while ( first != last ) {

                    insert ( position, *first );
                    ++first;
                }
            }

            void _swap_links ( list& other ) {
                _node_base* this_first;
                _node_base* this_last;
                _node_base* other_first;
                _node_base* other_last;

                this_first = _end._next;
                this_last = _end._prev;
                other_first = other._end._next;
                other_last = other._end._prev;

                _adopt_links ( _end, other_first, other_last, other._end );

                _adopt_links ( other._end, this_first, this_last, _end );
            }

            void _adopt_links ( _node_base& owner, _node_base* first, _node_base* last, _node_base& source ) {

                if ( first == &source ) {
                    owner._next = &owner;
                    owner._prev = &owner;
                    return ;
                }

                owner._next = first;
                owner._prev = last;

                first->_prev = &owner;
                last->_next = &owner;
            }

        public:

            explicit list ( const allocator_type& alloc = allocator_type ( ) ) : _alloc( alloc ), _node_alloc( alloc ), _size( 0 ) {
                _init ( );
            }

            explicit list ( size_type n, const value_type& value = value_type ( ), const allocator_type& alloc = allocator_type ( ) ) : _alloc( alloc ), _node_alloc( alloc ), _size( 0 ) {
                _init ( );
                try {
                    assign ( n, value );
                }
                catch (...) {

                    clear ( );
                    throw;
                }
            }

            template <typename InputIterator>
            list ( InputIterator first, InputIterator last, const allocator_type& alloc = allocator_type ( ) ) : _alloc( alloc ), _node_alloc( alloc ), _size( 0 ) {
                _init ( );
                try {
                    _assign_dispatch ( first, last, typename ft::is_integral<InputIterator>::type ( ) );
                }
                catch (...) {
                    clear ( );
                    throw;
                }
            }

            list ( const list& other ) : _alloc( other._alloc ), _node_alloc( other._node_alloc ), _size( 0 ) {
                _init ( );
                try {
                    assign ( other.begin ( ), other.end ( ) );
                }
                catch (...) {
                    clear ( );
                    throw;
                }
            }

            ~list ( ) {
                clear ( );
            }

            list& operator= ( const list& other ) {
                if ( this == &other )
                    return ( *this );
                assign ( other.begin ( ), other.end ( ) );
                return ( *this );
            }

            template <typename InputIterator>
            void assign ( InputIterator first, InputIterator last ) {
                _assign_dispatch ( first, last, typename ft::is_integral<InputIterator>::type ( ) );
            }

            void assign ( size_type n, const value_type& value ) {
                value_type value_copy ( value );

                clear ( );
                while ( n > 0 ) {
                    push_back ( value_copy );
                    --n;
                }
            }

            allocator_type get_allocator ( ) const {
                return ( _alloc );
            }

            iterator begin ( ) {
                return ( iterator ( _end._next ) );
            }

            const_iterator begin ( ) const {
                return ( const_iterator ( _end._next ) );
            }

            iterator end ( ) {
                return ( iterator ( _end_link ( ) ) );
            }

            const_iterator end ( ) const {
                return ( const_iterator ( _end_link ( ) ) );
            }

            reverse_iterator rbegin ( ) {
                return ( reverse_iterator ( end ( ) ) );
            }

            const_reverse_iterator rbegin ( ) const {
                return ( const_reverse_iterator ( end ( ) ) );
            }

            reverse_iterator rend ( ) {
                return ( reverse_iterator ( begin ( ) ) );
            }

            const_reverse_iterator rend ( ) const {
                return ( const_reverse_iterator ( begin ( ) ) );
            }

            bool empty ( ) const {
                return ( _size == 0 );
            }

            size_type size ( ) const {
                return ( _size );
            }

            size_type max_size ( ) const {
                size_type node_max;
                size_type diff_max;

                node_max = _node_alloc.max_size ( );
                diff_max = static_cast<size_type>( std::numeric_limits<difference_type>::max ( ) );
                if ( node_max < diff_max )
                    return ( node_max );
                return ( diff_max );
            }

            reference front ( ) {
                return ( static_cast<_node*>( _end._next )->_value ( ) );
            }

            const_reference front ( ) const {
                return ( static_cast<_node*>( _end._next )->_value ( ) );
            }

            reference back ( ) {
                return ( static_cast<_node*>( _end._prev )->_value ( ) );
            }

            const_reference back ( ) const {
                return ( static_cast<_node*>( _end._prev )->_value ( ) );
            }

            void push_front ( const value_type& value ) {
                insert ( begin ( ), value );
            }

            void pop_front ( ) {
                if ( empty ( ) )
                    return ;
                erase ( begin ( ) );
            }

            void push_back ( const value_type& value ) {
                insert ( end ( ), value );
            }

            void pop_back ( ) {
                iterator tmp;

                if ( empty ( ) )
                    return ;
                tmp = end ( );
                --tmp;
                erase ( tmp );
            }

            iterator insert ( iterator position, const value_type& value ) {
                _node* node;

                node = _create_node ( value );
                _link ( position._ptr, node, node );
                ++_size;
                return ( iterator ( node ) );
            }

            void insert ( iterator position, size_type n, const value_type& value ) {
                value_type value_copy ( value );

                while ( n > 0 ) {
                    insert ( position, value_copy );
                    --n;
                }
            }

            template <typename InputIterator>
            void insert ( iterator position, InputIterator first, InputIterator last ) {
                _insert_dispatch ( position, first, last, typename ft::is_integral<InputIterator>::type ( ) );
            }

            iterator erase ( iterator position ) {
                _node_base* node;
                _node_base* next;

                node = position._ptr;
                next = node->_next;

                _unlink ( node, node );

                _destroy_node ( static_cast<_node*>( node ) );
                --_size;
                return ( iterator ( next ) );
            }

            iterator erase ( iterator first, iterator last ) {
                while ( first != last )
                    first = erase ( first );
                return ( last );
            }

            void swap ( list& other ) {
                allocator_type  tmp_alloc ( _alloc );
                _node_allocator tmp_node_alloc ( _node_alloc );
                size_type       tmp_size;

                _alloc = other._alloc;
                _node_alloc = other._node_alloc;
                other._alloc = tmp_alloc;
                other._node_alloc = tmp_node_alloc;
                tmp_size = _size;
                _size = other._size;
                other._size = tmp_size;

                _swap_links ( other );
            }

            void resize ( size_type n, value_type value = value_type ( ) ) {
                value_type value_copy ( value );

                while ( _size > n )
                    pop_back ( );
                while ( _size < n )
                    push_back ( value_copy );
            }

            void clear ( ) {
                _node_base* current;
                _node_base* next;

                current = _end._next;
                while ( current != &_end ) {

                    next = current->_next;
                    _destroy_node ( static_cast<_node*>( current ) );
                    current = next;
                }
                _init ( );
                _size = 0;
            }

            void splice ( iterator position, list& other ) {
                if ( other.empty ( ) )
                    return ;

                _transfer ( position, other.begin ( ), other.end ( ) );
                _size += other._size;
                other._size = 0;
            }

            void splice ( iterator position, list& other, iterator i ) {
                iterator j ( i );

                ++j;

                if ( position == i || position == j )
                    return ;

                _transfer ( position, i, j );
                ++_size;
                --other._size;
            }

            void splice ( iterator position, list& other, iterator first, iterator last ) {
                size_type n;

                if ( first == last )
                    return ;

                if ( this == &other ) {
                    _transfer ( position, first, last );
                    return ;
                }

                n = _distance ( first, last );

                _transfer ( position, first, last );
                _size += n;
                other._size -= n;
            }

            void remove ( const value_type& value ) {
                list deleted ( _alloc );
                iterator it ( begin ( ) );
                iterator stop ( end ( ) );
                iterator next;

                while ( it != stop ) {

                    next = it;
                    ++next;

                    if ( *it == value )
                        deleted.splice ( deleted.end ( ), *this, it );
                    it = next;
                }
            }

            template <typename Predicate>
            void remove_if ( Predicate pred ) {
                list deleted ( _alloc );
                iterator it ( begin ( ) );
                iterator stop ( end ( ) );
                iterator next;

                while ( it != stop ) {
                    next = it;
                    ++next;

                    if ( pred ( *it ) )
                        deleted.splice ( deleted.end ( ), *this, it );
                    it = next;
                }
            }

            void unique ( ) {
                unique ( _equal_to ( ) );
            }

            template <typename BinaryPredicate>
            void unique ( BinaryPredicate binary_pred ) {
                list deleted ( _alloc );
                iterator first ( begin ( ) );
                iterator stop ( end ( ) );
                iterator next;

                if ( first == stop )
                    return ;
                next = first;
                ++next;
                while ( next != stop ) {

                    if ( binary_pred ( *first, *next ) ) {
                        iterator doomed ( next );

                        ++next;
                        deleted.splice ( deleted.end ( ), *this, doomed );
                    }
                    else {

                        first = next;
                        ++next;
                    }
                }
            }

            void merge ( list& other ) {
                merge ( other, _less_than ( ) );
            }

            template <typename Compare>
            void merge ( list& other, Compare comp ) {
                iterator f1 ( begin ( ) );
                iterator e1 ( end ( ) );
                iterator f2 ( other.begin ( ) );
                iterator e2 ( other.end ( ) );

                if ( this == &other )
                    return ;
                while ( f1 != e1 && f2 != e2 ) {

                    if ( comp ( *f2, *f1 ) ) {
                        iterator next ( f2 );

                        ++next;
                        _transfer ( f1, f2, next );
                        ++_size;
                        --other._size;
                        f2 = next;
                    }
                    else

                        ++f1;
                }
                if ( f2 != e2 ) {

                    _transfer ( e1, f2, e2 );
                    _size += other._size;
                    other._size = 0;
                }
            }

            void sort ( ) {
                sort ( _less_than ( ) );
            }

            template <typename Compare>
            void sort ( Compare comp ) {
                list carry ( _alloc );
                list counter[64];
                int fill;
                int i;

                if ( _size < 2 )
                    return ;
                fill = 0;
                while ( !empty ( ) ) {

                    carry.splice ( carry.begin ( ), *this, begin ( ) );
                    i = 0;

                    while ( i < fill && !counter[i].empty ( ) ) {
                        counter[i].merge ( carry, comp );
                        carry.swap ( counter[i] );
                        ++i;
                    }

                    carry.swap ( counter[i] );
                    if ( i == fill )
                        ++fill;
                }
                i = 1;
                while ( i < fill ) {

                    counter[i].merge ( counter[i - 1], comp );
                    ++i;
                }

                swap ( counter[fill - 1] );
            }

            void reverse ( ) {
                _node_base* current;
                _node_base* tmp;

                if ( _size < 2 )
                    return ;
                current = &_end;
                do {

                    tmp = current->_next;
                    current->_next = current->_prev;
                    current->_prev = tmp;

                    current = tmp;
                } while ( current != &_end );
            }
    };

    template <typename T, typename Alloc>
    bool list<T, Alloc>::iterator::operator== ( const typename list<T, Alloc>::const_iterator& other ) const {
        return ( other == *this );
    }

    template <typename T, typename Alloc>
    bool list<T, Alloc>::iterator::operator!= ( const typename list<T, Alloc>::const_iterator& other ) const {
        return ( other != *this );
    }

    template <typename T, typename Alloc>
    bool operator== ( const ft::list<T, Alloc>& lhs, const ft::list<T, Alloc>& rhs ) {
        typename ft::list<T, Alloc>::const_iterator l;
        typename ft::list<T, Alloc>::const_iterator r;

        if ( lhs.size ( ) != rhs.size ( ) )
            return ( false );
        l = lhs.begin ( );
        r = rhs.begin ( );
        while ( l != lhs.end ( ) ) {
            if ( !( *l == *r ) )
                return ( false );
            ++l;
            ++r;
        }
        return ( true );
    }

    template <typename T, typename Alloc>
    bool operator!= ( const ft::list<T, Alloc>& lhs, const ft::list<T, Alloc>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename T, typename Alloc>
    bool operator< ( const ft::list<T, Alloc>& lhs, const ft::list<T, Alloc>& rhs ) {
        typename ft::list<T, Alloc>::const_iterator l;
        typename ft::list<T, Alloc>::const_iterator r;

        l = lhs.begin ( );
        r = rhs.begin ( );
        while ( l != lhs.end ( ) && r != rhs.end ( ) ) {
            if ( *l < *r )
                return ( true );
            if ( *r < *l )
                return ( false );
            ++l;
            ++r;
        }
        return ( ( l == lhs.end ( ) ) && ( r != rhs.end ( ) ) );
    }

    template <typename T, typename Alloc>
    bool operator<= ( const ft::list<T, Alloc>& lhs, const ft::list<T, Alloc>& rhs ) {
        return ( !( rhs < lhs ) );
    }

    template <typename T, typename Alloc>
    bool operator> ( const ft::list<T, Alloc>& lhs, const ft::list<T, Alloc>& rhs ) {
        return ( rhs < lhs );
    }

    template <typename T, typename Alloc>
    bool operator>= ( const ft::list<T, Alloc>& lhs, const ft::list<T, Alloc>& rhs ) {
        return ( !( lhs < rhs ) );
    }

    template <typename T, typename Alloc>
    void swap ( ft::list<T, Alloc>& lhs, ft::list<T, Alloc>& rhs ) {
        lhs.swap ( rhs );
    }
}

#endif
