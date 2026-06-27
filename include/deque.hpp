#ifndef DEQUE_HPP
#define DEQUE_HPP

# include <memory>
# include <cstddef>
# include <iterator>
# include "exception.hpp"
# include "type_traits.hpp"
# include "reverse_iterator.hpp"

namespace ft {

    template <typename T, typename Alloc = std::allocator<T> >
    class deque {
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
            typedef typename allocator_type::pointer* iterator_map_pointer;

        public:

            class const_iterator;


            class iterator {
                public:
                    typedef std::random_access_iterator_tag iterator_category;
                    typedef T value_type;
                    typedef ::ptrdiff_t difference_type;
                    typedef T* pointer;
                    typedef T& reference;

                private:
                    iterator_map_pointer _map;
                    difference_type _absolute;
                    difference_type _block_length;

                    iterator ( iterator_map_pointer map, difference_type absolute, difference_type block_length ) : _map( map ), _absolute( absolute ), _block_length( block_length ) {
                    }

                    friend class deque;
                    friend class const_iterator;

                public:
                    iterator ( ) : _map( NULL ), _absolute( 0 ), _block_length( 1 ) {
                    }

                    reference operator* ( ) const {
                        difference_type block;
                        difference_type offset;

                        block = _absolute / _block_length;
                        offset = _absolute % _block_length;
                        return ( _map[block][offset] );
                    }

                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    iterator& operator++ ( ) {
                        ++_absolute;
                        return ( *this );
                    }

                    iterator operator++ ( int ) {
                        iterator old_position ( *this );

                        ++_absolute;
                        return ( old_position );
                    }

                    iterator& operator-- ( ) {
                        --_absolute;
                        return ( *this );
                    }

                    iterator operator-- ( int ) {
                        iterator old_position ( *this );

                        --_absolute;
                        return ( old_position );
                    }

                    iterator operator+ ( difference_type distance ) const {
                        return ( iterator ( _map, _absolute + distance, _block_length ) );
                    }

                    iterator& operator+= ( difference_type distance ) {
                        _absolute += distance;
                        return ( *this );
                    }

                    iterator operator- ( difference_type distance ) const {
                        return ( iterator ( _map, _absolute - distance, _block_length ) );
                    }

                    difference_type operator- ( const iterator& other ) const {
                        return ( _absolute - other._absolute );
                    }

                    iterator& operator-= ( difference_type distance ) {
                        _absolute -= distance;
                        return ( *this );
                    }

                    reference operator[] ( difference_type distance ) const {
                        return ( *( *this + distance ) );
                    }

                    bool operator== ( const iterator& other ) const {
                        return ( _map == other._map && _absolute == other._absolute );
                    }

                    bool operator!= ( const iterator& other ) const {
                        return ( !( *this == other ) );
                    }

                    bool operator< ( const iterator& other ) const {
                        return ( _absolute < other._absolute );
                    }

                    bool operator<= ( const iterator& other ) const {
                        return ( _absolute <= other._absolute );
                    }

                    bool operator> ( const iterator& other ) const {
                        return ( _absolute > other._absolute );
                    }

                    bool operator>= ( const iterator& other ) const {
                        return ( _absolute >= other._absolute );
                    }

                    friend iterator operator+ ( difference_type distance, const iterator& position ) {
                        return ( position + distance );
                    }
            };

            class const_iterator {
                public:
                    typedef std::random_access_iterator_tag iterator_category;
                    typedef T value_type;
                    typedef ::ptrdiff_t difference_type;
                    typedef const T* pointer;
                    typedef const T& reference;

                private:
                    iterator_map_pointer _map;
                    difference_type _absolute;
                    difference_type _block_length;

                    const_iterator ( iterator_map_pointer map, difference_type absolute, difference_type block_length ) : _map( map ), _absolute( absolute ), _block_length( block_length ) {
                    }

                    friend class deque;

                public:
                    const_iterator ( ) : _map( NULL ), _absolute( 0 ), _block_length( 1 ) {
                    }

                    const_iterator ( const iterator& other ) : _map( other._map ), _absolute( other._absolute ), _block_length( other._block_length ) {
                    }

                    reference operator* ( ) const {
                        difference_type block;
                        difference_type offset;

                        block = _absolute / _block_length;
                        offset = _absolute % _block_length;
                        return ( _map[block][offset] );
                    }

                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    const_iterator& operator++ ( ) {
                        ++_absolute;
                        return ( *this );
                    }

                    const_iterator operator++ ( int ) {
                        const_iterator old_position ( *this );

                        ++_absolute;
                        return ( old_position );
                    }

                    const_iterator& operator-- ( ) {
                        --_absolute;
                        return ( *this );
                    }

                    const_iterator operator-- ( int ) {
                        const_iterator old_position ( *this );

                        --_absolute;
                        return ( old_position );
                    }

                    const_iterator operator+ ( difference_type distance ) const {
                        return ( const_iterator ( _map, _absolute + distance, _block_length ) );
                    }

                    const_iterator& operator+= ( difference_type distance ) {
                        _absolute += distance;
                        return ( *this );
                    }

                    const_iterator operator- ( difference_type distance ) const {
                        return ( const_iterator ( _map, _absolute - distance, _block_length ) );
                    }

                    difference_type operator- ( const const_iterator& other ) const {
                        return ( _absolute - other._absolute );
                    }

                    difference_type operator- ( const iterator& other ) const {
                        return ( _absolute - other._absolute );
                    }

                    const_iterator& operator-= ( difference_type distance ) {
                        _absolute -= distance;
                        return ( *this );
                    }

                    reference operator[] ( difference_type distance ) const {
                        return ( *( *this + distance ) );
                    }

                    bool operator== ( const const_iterator& other ) const {
                        return ( _map == other._map && _absolute == other._absolute );
                    }

                    bool operator!= ( const const_iterator& other ) const {
                        return ( !( *this == other ) );
                    }

                    bool operator< ( const const_iterator& other ) const {
                        return ( _absolute < other._absolute );
                    }

                    bool operator<= ( const const_iterator& other ) const {
                        return ( _absolute <= other._absolute );
                    }

                    bool operator> ( const const_iterator& other ) const {
                        return ( _absolute > other._absolute );
                    }

                    bool operator>= ( const const_iterator& other ) const {
                        return ( _absolute >= other._absolute );
                    }

                    bool operator== ( const iterator& other ) const {
                        return ( *this == const_iterator ( other ) );
                    }

                    bool operator!= ( const iterator& other ) const {
                        return ( !( *this == other ) );
                    }

                    bool operator< ( const iterator& other ) const {
                        return ( *this < const_iterator ( other ) );
                    }

                    bool operator<= ( const iterator& other ) const {
                        return ( *this <= const_iterator ( other ) );
                    }

                    bool operator> ( const iterator& other ) const {
                        return ( *this > const_iterator ( other ) );
                    }

                    bool operator>= ( const iterator& other ) const {
                        return ( *this >= const_iterator ( other ) );
                    }

                    friend const_iterator operator+ ( difference_type distance, const const_iterator& position ) {
                        return ( position + distance );
                    }

                    friend difference_type operator- ( const iterator& lhs, const const_iterator& rhs ) {
                        return ( const_iterator ( lhs ) - rhs );
                    }

                    friend bool operator== ( const iterator& lhs, const const_iterator& rhs ) {
                        return ( const_iterator ( lhs ) == rhs );
                    }

                    friend bool operator!= ( const iterator& lhs, const const_iterator& rhs ) {
                        return ( !( lhs == rhs ) );
                    }

                    friend bool operator< ( const iterator& lhs, const const_iterator& rhs ) {
                        return ( const_iterator ( lhs ) < rhs );
                    }

                    friend bool operator<= ( const iterator& lhs, const const_iterator& rhs ) {
                        return ( const_iterator ( lhs ) <= rhs );
                    }

                    friend bool operator> ( const iterator& lhs, const const_iterator& rhs ) {
                        return ( const_iterator ( lhs ) > rhs );
                    }

                    friend bool operator>= ( const iterator& lhs, const const_iterator& rhs ) {
                        return ( const_iterator ( lhs ) >= rhs );
                    }
            };

            typedef ft::reverse_iterator<iterator> reverse_iterator;
            typedef ft::reverse_iterator<const_iterator> const_reverse_iterator;

        private:

            typedef pointer* map_pointer;

            typedef typename allocator_type::template rebind<pointer>::other map_allocator_type;

            allocator_type     _alloc;

            map_allocator_type _map_alloc;

            map_pointer        _map;

            size_type          _map_size;

            size_type          _start_block;

            size_type          _start_index;

            size_type          _size;

            static size_type _block_size ( ) {

                if ( sizeof( value_type ) < 512 )
                    return ( 512 / sizeof( value_type ) );
                return ( 1 );
            }

            void _fill_map_null ( map_pointer map, size_type map_size ) {
                size_type i;

                i = 0;
                while ( i < map_size ) {
                    map[i] = NULL;
                    ++i;
                }
            }

            void _initialize_map ( size_type element_capacity ) {
                size_type blocks;

                if ( element_capacity > max_size ( ) )
                    throw ft::length_error ( "deque" );

                blocks = element_capacity / _block_size ( ) + 1;

                _map_size = blocks + 2;

                if ( _map_size < 8 )
                    _map_size = 8;

                _map = _map_alloc.allocate ( _map_size );

                _fill_map_null ( _map, _map_size );

                _start_block = ( _map_size - blocks ) / 2;

                _start_index = _block_size ( ) / 2;
            }

            void _ensure_map ( ) {
                if ( _map == NULL )
                    _initialize_map ( 1 );
            }

            void _allocate_block ( size_type block ) {
                if ( _map[block] == NULL )
                    _map[block] = _alloc.allocate ( _block_size ( ) );
            }

            void _deallocate_map ( ) {
                size_type i;

                if ( _map == NULL )
                    return ;
                i = 0;

                while ( i < _map_size ) {
                    if ( _map[i] != NULL )
                        _alloc.deallocate ( _map[i], _block_size ( ) );
                    ++i;
                }

                _map_alloc.deallocate ( _map, _map_size );

                _map = NULL;
                _map_size = 0;
                _start_block = 0;
                _start_index = 0;
            }

            void _normalize_empty ( ) {
                if ( _map_size == 0 ) {
                    _start_block = 0;
                    _start_index = 0;
                    return ;
                }
                _start_block = _map_size / 2;
                _start_index = _block_size ( ) / 2;
            }

            pointer _element_pointer ( size_type index ) {
                size_type absolute;
                size_type block;
                size_type offset;

                absolute = _start_index + index;

                block = _start_block + absolute / _block_size ( );

                offset = absolute % _block_size ( );

                return ( _map[block] + offset );
            }

            const_pointer _element_pointer ( size_type index ) const {
                size_type absolute;
                size_type block;
                size_type offset;

                absolute = _start_index + index;
                block = _start_block + absolute / _block_size ( );
                offset = absolute % _block_size ( );
                return ( _map[block] + offset );
            }

            size_type _first_used_block ( ) const {
                return ( _start_block );
            }

            size_type _last_used_block ( ) const {
                size_type absolute;

                absolute = _start_index + _size - 1;
                return ( _start_block + absolute / _block_size ( ) );
            }

            void _release_blocks_outside ( size_type first_block, size_type used_blocks ) {
                size_type i;

                i = 0;
                while ( i < _map_size ) {

                    if ( ( i < first_block || i >= first_block + used_blocks ) && _map[i] != NULL )
                        _alloc.deallocate ( _map[i], _block_size ( ) );
                    ++i;
                }
            }

            void _recenter_map ( size_type requested_size ) {
                map_pointer new_map;
                size_type first_block;
                size_type used_blocks;
                size_type new_start_block;
                size_type i;

                if ( _size == 0 ) {
                    used_blocks = 1;
                    first_block = 0;
                }
                else {

                    first_block = _first_used_block ( );
                    used_blocks = _last_used_block ( ) - first_block + 1;
                }

                if ( requested_size < used_blocks + 8 )
                    requested_size = used_blocks + 8;

                new_map = _map_alloc.allocate ( requested_size );
                _fill_map_null ( new_map, requested_size );

                if ( _size == 0 )
                    new_start_block = requested_size / 2;
                else

                    new_start_block = ( requested_size - used_blocks ) / 2;
                i = 0;
                while ( _size != 0 && i < used_blocks ) {

                    new_map[new_start_block + i] = _map[first_block + i];
                    ++i;
                }
                if ( _map != NULL ) {

                    if ( _size == 0 )
                        _release_blocks_outside ( 0, 0 );
                    else
                        _release_blocks_outside ( first_block, used_blocks );
                    _map_alloc.deallocate ( _map, _map_size );
                }

                _map = new_map;
                _map_size = requested_size;
                _start_block = new_start_block;
                if ( _size == 0 )
                    _start_index = _block_size ( ) / 2;
            }

            void _ensure_back_slot ( ) {
                size_type absolute;
                size_type block;

                _ensure_map ( );

                absolute = _start_index + _size;

                block = _start_block + absolute / _block_size ( );

                if ( block >= _map_size ) {

                    _recenter_map ( _map_size * 2 + 2 );

                    absolute = _start_index + _size;
                    block = _start_block + absolute / _block_size ( );
                }

                _allocate_block ( block );
            }

            void _prepare_front_slot ( size_type& block, size_type& offset ) {
                _ensure_map ( );

                if ( _size == 0 ) {
                    block = _start_block;
                    offset = _start_index;
                    _allocate_block ( block );
                    return ;
                }

                if ( _start_index == 0 ) {

                    if ( _start_block == 0 )
                        _recenter_map ( _map_size * 2 + 2 );

                    block = _start_block - 1;
                    offset = _block_size ( ) - 1;
                }
                else {

                    block = _start_block;
                    offset = _start_index - 1;
                }

                _allocate_block ( block );
            }

            template <typename Integer>
            void _assign_dispatch ( Integer n, Integer value, ft::true_type ) {
                assign ( static_cast<size_type>( n ), static_cast<value_type>( value ) );
            }

            template <typename InputIterator>
            void _assign_dispatch ( InputIterator first, InputIterator last, ft::false_type ) {
                deque tmp ( _alloc );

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

            void _insert_fill ( size_type index, size_type n, const value_type& value ) {
                value_type value_copy ( value );
                size_type old_size;
                size_type i;

                if ( n == 0 )
                    return ;
                old_size = _size;

                if ( index == 0 ) {
                    i = 0;
                    while ( i < n ) {
                        push_front ( value_copy );
                        ++i;
                    }
                    return ;
                }

                if ( index == old_size ) {
                    i = 0;
                    while ( i < n ) {
                        push_back ( value_copy );
                        ++i;
                    }
                    return ;
                }

                if ( index < old_size - index ) {
                    i = 0;

                    while ( i < n ) {
                        push_front ( front ( ) );
                        ++i;
                    }
                    i = 0;

                    while ( i < index ) {
                        ( *this )[i] = ( *this )[i + n];
                        ++i;
                    }
                }
                else {

                    i = 0;

                    while ( i < n ) {
                        push_back ( back ( ) );
                        ++i;
                    }
                    i = old_size;

                    while ( i > index ) {
                        --i;
                        ( *this )[i + n] = ( *this )[i];
                    }
                }
                i = 0;

                while ( i < n ) {
                    ( *this )[index + i] = value_copy;
                    ++i;
                }
            }

            void _insert_values ( size_type index, const deque& values ) {
                size_type n;
                size_type old_size;
                size_type i;

                n = values.size ( );
                if ( n == 0 )
                    return ;
                old_size = _size;

                if ( index == 0 ) {
                    i = n;
                    while ( i > 0 ) {
                        --i;
                        push_front ( values[i] );
                    }
                    return ;
                }

                if ( index == old_size ) {
                    i = 0;
                    while ( i < n ) {
                        push_back ( values[i] );
                        ++i;
                    }
                    return ;
                }

                if ( index < old_size - index ) {
                    i = 0;
                    while ( i < n ) {
                        push_front ( front ( ) );
                        ++i;
                    }
                    i = 0;
                    while ( i < index ) {
                        ( *this )[i] = ( *this )[i + n];
                        ++i;
                    }
                }
                else {

                    i = 0;
                    while ( i < n ) {
                        push_back ( back ( ) );
                        ++i;
                    }
                    i = old_size;
                    while ( i > index ) {
                        --i;
                        ( *this )[i + n] = ( *this )[i];
                    }
                }
                i = 0;

                while ( i < n ) {
                    ( *this )[index + i] = values[i];
                    ++i;
                }
            }

            template <typename InputIterator>
            void _insert_dispatch ( iterator position, InputIterator first, InputIterator last, ft::false_type ) {
                deque values ( _alloc );
                size_type index;

                index = position - begin ( );

                while ( first != last ) {
                    values.push_back ( *first );
                    ++first;
                }
                _insert_values ( index, values );
            }

        public:

            explicit deque ( const allocator_type& alloc = allocator_type ( ) ) : _alloc( alloc ), _map_alloc( alloc ), _map( NULL ), _map_size( 0 ), _start_block( 0 ), _start_index( 0 ), _size( 0 ) {
            }

            explicit deque ( size_type n, const value_type& value = value_type ( ), const allocator_type& alloc = allocator_type ( ) ) : _alloc( alloc ), _map_alloc( alloc ), _map( NULL ), _map_size( 0 ), _start_block( 0 ), _start_index( 0 ), _size( 0 ) {
                try {
                    assign ( n, value );
                }
                catch (...) {

                    clear ( );
                    _deallocate_map ( );
                    throw;
                }
            }

            template <typename InputIterator>
            deque ( InputIterator first, InputIterator last, const allocator_type& alloc = allocator_type ( ) ) : _alloc( alloc ), _map_alloc( alloc ), _map( NULL ), _map_size( 0 ), _start_block( 0 ), _start_index( 0 ), _size( 0 ) {
                try {
                    _assign_dispatch ( first, last, typename ft::is_integral<InputIterator>::type ( ) );
                }
                catch (...) {
                    clear ( );
                    _deallocate_map ( );
                    throw;
                }
            }

            deque ( const deque& other ) : _alloc( other._alloc ), _map_alloc( other._map_alloc ), _map( NULL ), _map_size( 0 ), _start_block( 0 ), _start_index( 0 ), _size( 0 ) {
                try {
                    assign ( other.begin ( ), other.end ( ) );
                }
                catch (...) {
                    clear ( );
                    _deallocate_map ( );
                    throw;
                }
            }

            ~deque ( ) {
                clear ( );
                _deallocate_map ( );
            }

            deque& operator= ( const deque& other ) {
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
                difference_type absolute;

                absolute = 0;
                if ( _map != NULL )
                    absolute = static_cast<difference_type>( _start_block * _block_size ( ) + _start_index );
                return ( iterator ( _map, absolute, static_cast<difference_type>( _block_size ( ) ) ) );
            }

            const_iterator begin ( ) const {
                difference_type absolute;

                absolute = 0;
                if ( _map != NULL )
                    absolute = static_cast<difference_type>( _start_block * _block_size ( ) + _start_index );
                return ( const_iterator ( _map, absolute, static_cast<difference_type>( _block_size ( ) ) ) );
            }

            iterator end ( ) {
                iterator last ( begin ( ) );

                last += static_cast<difference_type>( _size );
                return ( last );
            }

            const_iterator end ( ) const {
                const_iterator last ( begin ( ) );

                last += static_cast<difference_type>( _size );
                return ( last );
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

            size_type size ( ) const {
                return ( _size );
            }

            size_type max_size ( ) const {
                return ( _alloc.max_size ( ) );
            }

            void resize ( size_type n, value_type value = value_type ( ) ) {
                value_type value_copy ( value );

                while ( _size > n )
                    pop_back ( );
                while ( _size < n )
                    push_back ( value_copy );
            }

            bool empty ( ) const {
                return ( _size == 0 );
            }

            reference operator[] ( size_type n ) {
                return ( *_element_pointer ( n ) );
            }

            const_reference operator[] ( size_type n ) const {
                return ( *_element_pointer ( n ) );
            }

            reference at ( size_type n ) {
                if ( n >= _size )
                    throw ft::out_of_range ( "deque::at" );
                return ( ( *this )[n] );
            }

            const_reference at ( size_type n ) const {
                if ( n >= _size )
                    throw ft::out_of_range ( "deque::at" );
                return ( ( *this )[n] );
            }

            reference front ( ) {
                return ( ( *this )[0] );
            }

            const_reference front ( ) const {
                return ( ( *this )[0] );
            }

            reference back ( ) {
                return ( ( *this )[_size - 1] );
            }

            const_reference back ( ) const {
                return ( ( *this )[_size - 1] );
            }

            void push_back ( const value_type& value ) {
                value_type value_copy ( value );

                _ensure_back_slot ( );

                _alloc.construct ( _element_pointer ( _size ), value_copy );
                ++_size;
            }

            void push_front ( const value_type& value ) {
                value_type value_copy ( value );
                size_type block;
                size_type offset;

                _prepare_front_slot ( block, offset );

                _alloc.construct ( _map[block] + offset, value_copy );

                _start_block = block;
                _start_index = offset;
                ++_size;
            }

            void pop_back ( ) {
                if ( _size == 0 )
                    return ;

                _alloc.destroy ( _element_pointer ( _size - 1 ) );
                --_size;
                if ( _size == 0 )
                    _normalize_empty ( );
            }

            void pop_front ( ) {
                if ( _size == 0 )
                    return ;

                _alloc.destroy ( _element_pointer ( 0 ) );
                --_size;
                if ( _size == 0 ) {
                    _normalize_empty ( );
                    return ;
                }

                ++_start_index;

                if ( _start_index == _block_size ( ) ) {
                    _start_index = 0;
                    ++_start_block;
                }
            }

            iterator insert ( iterator position, const value_type& value ) {
                value_type value_copy ( value );
                size_type index;
                size_type i;

                index = position - begin ( );
                if ( index == 0 ) {

                    push_front ( value_copy );
                    return ( begin ( ) );
                }
                if ( index == _size ) {

                    push_back ( value_copy );
                    return ( begin ( ) + index );
                }
                if ( index < _size / 2 ) {

                    push_front ( front ( ) );
                    i = 0;
                    while ( i < index ) {
                        ( *this )[i] = ( *this )[i + 1];
                        ++i;
                    }
                }
                else {

                    push_back ( back ( ) );
                    i = _size - 1;
                    while ( i > index ) {
                        ( *this )[i] = ( *this )[i - 1];
                        --i;
                    }
                }

                ( *this )[index] = value_copy;
                return ( begin ( ) + index );
            }

            void insert ( iterator position, size_type n, const value_type& value ) {
                size_type index;

                index = position - begin ( );
                _insert_fill ( index, n, value );
            }

            template <typename InputIterator>
            void insert ( iterator position, InputIterator first, InputIterator last ) {
                _insert_dispatch ( position, first, last, typename ft::is_integral<InputIterator>::type ( ) );
            }

            iterator erase ( iterator position ) {
                size_type index;
                size_type i;

                index = position - begin ( );
                if ( index >= _size )
                    return ( end ( ) );
                if ( index == 0 ) {

                    pop_front ( );
                    return ( begin ( ) );
                }
                if ( index == _size - 1 ) {

                    pop_back ( );
                    return ( end ( ) );
                }
                if ( index < _size / 2 ) {

                    i = index;
                    while ( i > 0 ) {
                        ( *this )[i] = ( *this )[i - 1];
                        --i;
                    }
                    pop_front ( );
                }
                else {

                    i = index;
                    while ( i + 1 < _size ) {
                        ( *this )[i] = ( *this )[i + 1];
                        ++i;
                    }
                    pop_back ( );
                }
                return ( begin ( ) + index );
            }

            iterator erase ( iterator first, iterator last ) {
                size_type index;
                size_type count;
                size_type old_size;
                size_type suffix_size;
                size_type i;

                index = first - begin ( );
                count = last - first;
                if ( count == 0 )
                    return ( begin ( ) + index );
                old_size = _size;

                suffix_size = old_size - index - count;
                if ( index < suffix_size ) {

                    i = index;
                    while ( i > 0 ) {
                        --i;
                        ( *this )[i + count] = ( *this )[i];
                    }
                    i = 0;

                    while ( i < count ) {
                        pop_front ( );
                        ++i;
                    }
                }
                else {

                    i = index;
                    while ( i + count < old_size ) {
                        ( *this )[i] = ( *this )[i + count];
                        ++i;
                    }
                    i = 0;

                    while ( i < count ) {
                        pop_back ( );
                        ++i;
                    }
                }
                return ( begin ( ) + index );
            }

            void swap ( deque& other ) {
                allocator_type tmp_alloc ( _alloc );
                map_allocator_type tmp_map_alloc ( _map_alloc );
                map_pointer tmp_map;
                size_type tmp_map_size;
                size_type tmp_start_block;
                size_type tmp_start_index;
                size_type tmp_size;

                tmp_map = _map;
                tmp_map_size = _map_size;
                tmp_start_block = _start_block;
                tmp_start_index = _start_index;
                tmp_size = _size;
                _alloc = other._alloc;
                _map_alloc = other._map_alloc;
                _map = other._map;
                _map_size = other._map_size;
                _start_block = other._start_block;
                _start_index = other._start_index;
                _size = other._size;
                other._alloc = tmp_alloc;
                other._map_alloc = tmp_map_alloc;
                other._map = tmp_map;
                other._map_size = tmp_map_size;
                other._start_block = tmp_start_block;
                other._start_index = tmp_start_index;
                other._size = tmp_size;
            }

            void clear ( ) {
                size_type i;

                i = 0;
                while ( i < _size ) {
                    _alloc.destroy ( _element_pointer ( i ) );
                    ++i;
                }
                _size = 0;
                _normalize_empty ( );
            }
    };

    template <typename T, typename Alloc>
    bool operator== ( const ft::deque<T, Alloc>& lhs, const ft::deque<T, Alloc>& rhs ) {
        typename ft::deque<T, Alloc>::size_type i;

        if ( lhs.size ( ) != rhs.size ( ) )
            return ( false );
        i = 0;
        while ( i < lhs.size ( ) ) {
            if ( !( lhs[i] == rhs[i] ) )
                return ( false );
            ++i;
        }
        return ( true );
    }

    template <typename T, typename Alloc>
    bool operator!= ( const ft::deque<T, Alloc>& lhs, const ft::deque<T, Alloc>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename T, typename Alloc>
    bool operator< ( const ft::deque<T, Alloc>& lhs, const ft::deque<T, Alloc>& rhs ) {
        typename ft::deque<T, Alloc>::size_type i;

        i = 0;
        while ( i < lhs.size ( ) && i < rhs.size ( ) ) {
            if ( lhs[i] < rhs[i] )
                return ( true );
            if ( rhs[i] < lhs[i] )
                return ( false );
            ++i;
        }
        return ( lhs.size ( ) < rhs.size ( ) );
    }

    template <typename T, typename Alloc>
    bool operator<= ( const ft::deque<T, Alloc>& lhs, const ft::deque<T, Alloc>& rhs ) {
        return ( !( rhs < lhs ) );
    }

    template <typename T, typename Alloc>
    bool operator> ( const ft::deque<T, Alloc>& lhs, const ft::deque<T, Alloc>& rhs ) {
        return ( rhs < lhs );
    }

    template <typename T, typename Alloc>
    bool operator>= ( const ft::deque<T, Alloc>& lhs, const ft::deque<T, Alloc>& rhs ) {
        return ( !( lhs < rhs ) );
    }

    template <typename T, typename Alloc>
    void swap ( ft::deque<T, Alloc>& lhs, ft::deque<T, Alloc>& rhs ) {
        lhs.swap ( rhs );
    }
}

#endif
