#ifndef VECTOR_HPP
#define VECTOR_HPP

# include <memory>
# include <cstddef>
# include "exception.hpp"
# include "type_traits.hpp"
# include "vector_reverse_iterator.hpp"

namespace ft {

    template <typename T, typename Alloc = std::allocator<T> >
    class vector {

        public:

            typedef T value_type;
            typedef Alloc allocator_type;
            typedef typename allocator_type::reference reference;
            typedef typename allocator_type::const_reference const_reference;
            typedef typename allocator_type::pointer pointer;
            typedef typename allocator_type::const_pointer const_pointer;
            typedef typename allocator_type::size_type size_type;
            typedef typename allocator_type::difference_type difference_type;
            typedef pointer iterator;
            typedef const_pointer const_iterator;
            typedef ft::vector_reverse_iterator<value_type> reverse_iterator;
            typedef ft::vector_reverse_iterator<const value_type> const_reverse_iterator;

        private:

            allocator_type _alloc;

            pointer        _data;

            size_type      _size;

            size_type      _capacity;

            size_type _new_capacity ( size_type required ) const {
                size_type added;
                size_type growth;
                size_type new_capacity;

                if ( required > max_size ( ) )
                    throw ft::length_error ( "vector" );

                if ( required <= _size )
                    return ( _capacity );

                added = required - _size;

                growth = _size;

                if ( growth < added )
                    growth = added;

                new_capacity = _size + growth;

                if ( new_capacity < _size || new_capacity > max_size ( ) )
                    new_capacity = max_size ( );
                return ( new_capacity );
            }

            void _grow ( size_type new_capacity ) {
                pointer new_data;
                size_type i;
                size_type old_size;

                if ( new_capacity > max_size ( ) )
                    throw ft::length_error ( "vector" );

                new_data = _alloc.allocate ( new_capacity );
                i = 0;
                try {

                    while ( i < _size ) {
                        _alloc.construct ( new_data + i, _data[i] );
                        ++i;
                    }
                }
                catch (...) {

                    while ( i > 0 ) {
                        --i;
                        _alloc.destroy ( new_data + i );
                    }

                    _alloc.deallocate ( new_data, new_capacity );
                    throw;
                }

                old_size = _size;
                i = 0;

                while ( i < old_size ) {
                    _alloc.destroy ( _data + i );
                    ++i;
                }

                if ( _capacity > 0 )
                    _alloc.deallocate ( _data, _capacity );

                _data = new_data;

                _capacity = new_capacity;
            }

            void _push_back_value ( const value_type& value ) {

                value_type value_copy ( value );

                if ( _size == _capacity )
                    _grow ( _new_capacity ( _size + 1 ) );

                _alloc.construct ( _data + _size, value_copy );

                ++_size;
            }

            void _assign_buffer ( const_pointer values, size_type n ) {
                pointer new_data;
                size_type i;
                size_type common;

                if ( n > max_size ( ) )
                    throw ft::length_error ( "vector::assign" );

                if ( n > _capacity ) {
                    new_data = _alloc.allocate ( n );
                    i = 0;
                    try {

                        while ( i < n ) {
                            _alloc.construct ( new_data + i, values[i] );
                            ++i;
                        }
                    }
                    catch (...) {

                        while ( i > 0 ) {
                            --i;
                            _alloc.destroy ( new_data + i );
                        }

                        _alloc.deallocate ( new_data, n );
                        throw;
                    }

                    clear ( );
                    if ( _capacity > 0 )
                        _alloc.deallocate ( _data, _capacity );

                    _data = new_data;
                    _capacity = n;
                    _size = n;
                    return ;
                }

                common = _size;

                if ( n < common )
                    common = n;
                i = 0;

                while ( i < common ) {
                    _data[i] = values[i];
                    ++i;
                }

                while ( _size > n ) {
                    --_size;
                    _alloc.destroy ( _data + _size );
                }

                while ( _size < n ) {
                    _alloc.construct ( _data + _size, values[_size] );
                    ++_size;
                }
            }

            size_type _index_from_iterator ( iterator position ) const {
                if ( _size == 0 )
                    return ( 0 );
                return ( position - begin ( ) );
            }

            template <typename Integer>
            void _assign_dispatch ( Integer n, Integer value, ft::true_type ) {
                assign ( static_cast<size_type>( n ), static_cast<value_type>( value ) );
            }

            template <typename InputIterator>
            void _assign_dispatch ( InputIterator first, InputIterator last, ft::false_type ) {
                vector tmp ( _alloc );

                while ( first != last ) {
                    tmp._push_back_value ( *first );
                    ++first;
                }

                _assign_buffer ( tmp.begin ( ), tmp.size ( ) );
            }

            void _insert_buffer_reallocate ( size_type index, const_pointer values, size_type n ) {
                pointer new_data;
                size_type new_capacity;
                size_type i;
                size_type constructed;

                new_capacity = _new_capacity ( _size + n );

                new_data = _alloc.allocate ( new_capacity );
                i = 0;

                constructed = 0;
                try {

                    while ( i < index ) {
                        _alloc.construct ( new_data + constructed, _data[i] );
                        ++i;
                        ++constructed;
                    }
                    i = 0;

                    while ( i < n ) {
                        _alloc.construct ( new_data + constructed, values[i] );
                        ++i;
                        ++constructed;
                    }
                    i = index;

                    while ( i < _size ) {
                        _alloc.construct ( new_data + constructed, _data[i] );
                        ++i;
                        ++constructed;
                    }
                }
                catch (...) {

                    while ( constructed > 0 ) {
                        --constructed;
                        _alloc.destroy ( new_data + constructed );
                    }

                    _alloc.deallocate ( new_data, new_capacity );
                    throw;
                }
                i = 0;

                while ( i < _size ) {
                    _alloc.destroy ( _data + i );
                    ++i;
                }

                if ( _capacity > 0 )
                    _alloc.deallocate ( _data, _capacity );

                _data = new_data;
                _size += n;
                _capacity = new_capacity;
            }

            void _insert_buffer_in_place ( size_type index, const_pointer values, size_type n ) {
                size_type old_size;
                size_type tail;
                size_type i;
                size_type constructed;

                old_size = _size;

                tail = old_size - index;
                constructed = 0;

                if ( n < tail ) {
                    try {
                        i = 0;

                        while ( i < n ) {
                            _alloc.construct ( _data + old_size + i, _data[old_size - n + i] );
                            ++i;
                            ++constructed;
                        }
                    }
                    catch (...) {
                        while ( constructed > 0 ) {
                            --constructed;
                            _alloc.destroy ( _data + old_size + constructed );
                        }
                        throw;
                    }
                    i = old_size - n;

                    while ( i > index ) {
                        _data[i + n - 1] = _data[i - 1];
                        --i;
                    }
                    i = 0;

                    while ( i < n ) {
                        _data[index + i] = values[i];
                        ++i;
                    }
                }
                else {

                    try {
                        i = tail;

                        while ( i < n ) {
                            _alloc.construct ( _data + old_size + (i - tail), values[i] );
                            ++i;
                            ++constructed;
                        }
                        i = 0;

                        while ( i < tail ) {
                            _alloc.construct ( _data + index + n + i, _data[index + i] );
                            ++i;
                            ++constructed;
                        }
                    }
                    catch (...) {
                        while ( constructed > 0 ) {
                            --constructed;
                            _alloc.destroy ( _data + old_size + constructed );
                        }
                        throw;
                    }
                    i = 0;

                    while ( i < tail ) {
                        _data[index + i] = values[i];
                        ++i;
                    }
                }

                _size = old_size + n;
            }

            void _insert_buffer ( size_type index, const_pointer values, size_type n ) {

                if ( n == 0 )
                    return ;

                if ( n > max_size ( ) - _size )
                    throw ft::length_error ( "vector::insert" );

                if ( _capacity < _size + n )
                    _insert_buffer_reallocate ( index, values, n );
                else

                    _insert_buffer_in_place ( index, values, n );
            }

            void _insert_fill_reallocate ( size_type index, size_type n, const value_type& value ) {
                pointer new_data;
                size_type new_capacity;
                size_type i;
                size_type constructed;

                new_capacity = _new_capacity ( _size + n );
                new_data = _alloc.allocate ( new_capacity );
                i = 0;
                constructed = 0;
                try {

                    while ( i < index ) {
                        _alloc.construct ( new_data + constructed, _data[i] );
                        ++i;
                        ++constructed;
                    }
                    i = 0;

                    while ( i < n ) {
                        _alloc.construct ( new_data + constructed, value );
                        ++i;
                        ++constructed;
                    }
                    i = index;

                    while ( i < _size ) {
                        _alloc.construct ( new_data + constructed, _data[i] );
                        ++i;
                        ++constructed;
                    }
                }
                catch (...) {

                    while ( constructed > 0 ) {
                        --constructed;
                        _alloc.destroy ( new_data + constructed );
                    }
                    _alloc.deallocate ( new_data, new_capacity );
                    throw;
                }
                i = 0;

                while ( i < _size ) {
                    _alloc.destroy ( _data + i );
                    ++i;
                }
                if ( _capacity > 0 )
                    _alloc.deallocate ( _data, _capacity );

                _data = new_data;
                _size += n;
                _capacity = new_capacity;
            }

            void _insert_fill_in_place ( size_type index, size_type n, const value_type& value ) {
                size_type old_size;
                size_type tail;
                size_type i;
                size_type constructed;

                old_size = _size;
                tail = old_size - index;
                constructed = 0;

                if ( n < tail ) {
                    try {
                        i = 0;

                        while ( i < n ) {
                            _alloc.construct ( _data + old_size + i, _data[old_size - n + i] );
                            ++i;
                            ++constructed;
                        }
                    }
                    catch (...) {
                        while ( constructed > 0 ) {
                            --constructed;
                            _alloc.destroy ( _data + old_size + constructed );
                        }
                        throw;
                    }
                    i = old_size - n;

                    while ( i > index ) {
                        _data[i + n - 1] = _data[i - 1];
                        --i;
                    }
                    i = 0;

                    while ( i < n ) {
                        _data[index + i] = value;
                        ++i;
                    }
                }
                else {

                    try {
                        i = tail;

                        while ( i < n ) {
                            _alloc.construct ( _data + old_size + (i - tail), value );
                            ++i;
                            ++constructed;
                        }
                        i = 0;

                        while ( i < tail ) {
                            _alloc.construct ( _data + index + n + i, _data[index + i] );
                            ++i;
                            ++constructed;
                        }
                    }
                    catch (...) {
                        while ( constructed > 0 ) {
                            --constructed;
                            _alloc.destroy ( _data + old_size + constructed );
                        }
                        throw;
                    }
                    i = 0;

                    while ( i < tail ) {
                        _data[index + i] = value;
                        ++i;
                    }
                }

                _size = old_size + n;
            }

            void _insert_fill ( iterator position, size_type n, const value_type& value ) {

                value_type value_copy ( value );
                size_type index;

                if ( n == 0 )
                    return ;

                if ( n > max_size ( ) - _size )
                    throw ft::length_error ( "vector::insert" );

                index = _index_from_iterator ( position );
                if ( _capacity < _size + n )
                    _insert_fill_reallocate ( index, n, value_copy );
                else
                    _insert_fill_in_place ( index, n, value_copy );
            }

            template <typename InputIterator>
            void _insert_range ( iterator position, InputIterator first, InputIterator last ) {
                vector values ( _alloc );

                while ( first != last ) {
                    values._push_back_value ( *first );
                    ++first;
                }

                _insert_buffer ( _index_from_iterator ( position ), values.begin ( ), values.size ( ) );
            }

            template <typename Integer>
            void _insert_dispatch ( iterator position, Integer n, Integer value, ft::true_type ) {
                _insert_fill ( position, static_cast<size_type>( n ), static_cast<value_type>( value ) );
            }

            template <typename InputIterator>
            void _insert_dispatch ( iterator position, InputIterator first, InputIterator last, ft::false_type ) {
                _insert_range ( position, first, last );
            }

        public:

            explicit vector ( const allocator_type& alloc = allocator_type ( ) ) : _alloc( alloc ), _data( NULL ), _size( 0 ), _capacity( 0 ) {
            }

            explicit vector ( size_type n, const value_type& value = value_type ( ), const allocator_type& alloc = allocator_type ( ) ) : _alloc( alloc ), _data( NULL ), _size( 0 ), _capacity( 0 ) {
                assign ( n, value );
            }

            template <typename InputIterator>
            vector ( InputIterator first, InputIterator last, const allocator_type& alloc = allocator_type ( ) ) : _alloc( alloc ), _data( NULL ), _size( 0 ), _capacity( 0 ) {
                _assign_dispatch ( first, last, typename ft::is_integral<InputIterator>::type ( ) );
            }

            vector ( const vector& other ) : _alloc( other._alloc ), _data( NULL ), _size( 0 ), _capacity( 0 ) {
                assign ( other.begin ( ), other.end ( ) );
            }

            ~vector ( ) {
                clear ( );
                if ( _capacity > 0 )
                    _alloc.deallocate ( _data, _capacity );
            }

            vector& operator= ( const vector& other ) {
                if ( this == &other )
                    return ( *this );
                _assign_buffer ( other._data, other._size );
                return ( *this );
            }

            template <typename InputIterator>
            void assign ( InputIterator first, InputIterator last ) {
                _assign_dispatch ( first, last, typename ft::is_integral<InputIterator>::type ( ) );
            }

            void assign ( size_type n, const value_type& value ) {
                value_type value_copy ( value );
                pointer new_data;
                size_type i;
                size_type common;

                if ( n > max_size ( ) )
                    throw ft::length_error ( "vector::assign" );

                if ( n > _capacity ) {
                    new_data = _alloc.allocate ( n );
                    i = 0;
                    try {

                        while ( i < n ) {
                            _alloc.construct ( new_data + i, value_copy );
                            ++i;
                        }
                    }
                    catch (...) {

                        while ( i > 0 ) {
                            --i;
                            _alloc.destroy ( new_data + i );
                        }
                        _alloc.deallocate ( new_data, n );
                        throw;
                    }

                    clear ( );
                    if ( _capacity > 0 )
                        _alloc.deallocate ( _data, _capacity );
                    _data = new_data;
                    _capacity = n;
                    _size = n;
                    return ;
                }

                common = _size;
                if ( n < common )
                    common = n;
                i = 0;

                while ( i < common ) {
                    _data[i] = value_copy;
                    ++i;
                }

                while ( _size > n ) {
                    --_size;
                    _alloc.destroy ( _data + _size );
                }

                while ( _size < n ) {
                    _alloc.construct ( _data + _size, value_copy );
                    ++_size;
                }
                _size = n;
            }

            allocator_type get_allocator ( ) const {
                return ( _alloc );
            }

            iterator begin ( ) {
                return ( _data );
            }

            const_iterator begin ( ) const {
                return ( _data );
            }

            iterator end ( ) {
                return ( _data + _size );
            }

            const_iterator end ( ) const {
                return ( _data + _size );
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

                if ( n < _size ) {
                    while ( _size > n ) {
                        --_size;
                        _alloc.destroy ( _data + _size );
                    }
                }

                else if ( n > _size ) {
                    reserve ( n );
                    while ( _size < n ) {
                        _alloc.construct ( _data + _size, value_copy );
                        ++_size;
                    }
                }
            }

            size_type capacity ( ) const {
                return ( _capacity );
            }

            bool empty ( ) const {
                return ( _size == 0 );
            }

            void reserve ( size_type n ) {
                if ( n > max_size ( ) )
                    throw ft::length_error ( "vector::reserve" );
                if ( n > _capacity )
                    _grow ( n );
            }

            reference operator[] ( size_type n ) {
                return ( _data[n] );
            }

            const_reference operator[] ( size_type n ) const {
                return ( _data[n] );
            }

            reference at ( size_type n ) {
                if ( n >= _size )
                    throw ft::out_of_range ( "vector::at" );
                return ( _data[n] );
            }

            const_reference at ( size_type n ) const {
                if ( n >= _size )
                    throw ft::out_of_range ( "vector::at" );
                return ( _data[n] );
            }

            reference front ( ) {
                return ( _data[0] );
            }

            const_reference front ( ) const {
                return ( _data[0] );
            }

            reference back ( ) {
                return ( _data[_size - 1] );
            }

            const_reference back ( ) const {
                return ( _data[_size - 1] );
            }

            void push_back ( const value_type& value ) {
                _push_back_value ( value );
            }

            void pop_back ( ) {
                if ( _size > 0 ) {
                    --_size;
                    _alloc.destroy ( _data + _size );
                }
            }

            iterator insert ( iterator position, const value_type& value ) {
                size_type index;

                index = _index_from_iterator ( position );
                _insert_fill ( position, 1, value );
                return ( begin ( ) + index );
            }

            void insert ( iterator position, size_type n, const value_type& value ) {
                _insert_fill ( position, n, value );
            }

            template <typename InputIterator>
            void insert ( iterator position, InputIterator first, InputIterator last ) {
                _insert_dispatch ( position, first, last, typename ft::is_integral<InputIterator>::type ( ) );
            }

            iterator erase ( iterator position ) {
                return ( erase ( position, position + 1 ) );
            }

            iterator erase ( iterator first, iterator last ) {
                size_type index;
                size_type last_index;
                size_type count;
                size_type i;

                index = _index_from_iterator ( first );
                last_index = _index_from_iterator ( last );

                count = last_index - index;
                if ( count == 0 )
                    return ( begin ( ) + index );
                i = index;

                while ( i + count < _size ) {
                    _data[i] = _data[i + count];
                    ++i;
                }

                while ( count > 0 ) {
                    --_size;
                    --count;
                    _alloc.destroy ( _data + _size );
                }
                return ( begin ( ) + index );
            }

            void swap ( vector& other ) {
                allocator_type tmp_alloc ( _alloc );
                pointer tmp_data;
                size_type tmp_size;
                size_type tmp_capacity;

                tmp_data = _data;
                tmp_size = _size;
                tmp_capacity = _capacity;

                _alloc = other._alloc;
                _data = other._data;
                _size = other._size;
                _capacity = other._capacity;

                other._alloc = tmp_alloc;
                other._data = tmp_data;
                other._size = tmp_size;
                other._capacity = tmp_capacity;
            }

            void clear ( ) {
                while ( _size > 0 ) {
                    --_size;
                    _alloc.destroy ( _data + _size );
                }
            }
    };

    template <typename T, typename Alloc>
    bool operator== ( const ft::vector<T, Alloc>& lhs, const ft::vector<T, Alloc>& rhs ) {
        typename ft::vector<T, Alloc>::size_type i;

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
    bool operator!= ( const ft::vector<T, Alloc>& lhs, const ft::vector<T, Alloc>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename T, typename Alloc>
    bool operator< ( const ft::vector<T, Alloc>& lhs, const ft::vector<T, Alloc>& rhs ) {
        typename ft::vector<T, Alloc>::size_type i;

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
    bool operator<= ( const ft::vector<T, Alloc>& lhs, const ft::vector<T, Alloc>& rhs ) {
        return ( !( rhs < lhs ) );
    }

    template <typename T, typename Alloc>
    bool operator> ( const ft::vector<T, Alloc>& lhs, const ft::vector<T, Alloc>& rhs ) {
        return ( rhs < lhs );
    }

    template <typename T, typename Alloc>
    bool operator>= ( const ft::vector<T, Alloc>& lhs, const ft::vector<T, Alloc>& rhs ) {
        return ( !( lhs < rhs ) );
    }

    template <typename T, typename Alloc>
    void swap ( ft::vector<T, Alloc>& lhs, ft::vector<T, Alloc>& rhs ) {
        lhs.swap ( rhs );
    }
}

#endif
