#ifndef VECTOR_BOOL_HPP
#define VECTOR_BOOL_HPP

# include <cstddef>
# include <iterator>
# include "vector.hpp"
# include "reverse_iterator.hpp"
# include "exception.hpp"
# include "type_traits.hpp"

namespace ft {

    typedef unsigned long _bit_word_type;

    const std::size_t _bits_per_word = sizeof ( _bit_word_type ) * 8;

    class _bit_reference {

        _bit_word_type* _word;

        _bit_word_type  _mask;

        public:

            _bit_reference ( _bit_word_type* word, _bit_word_type mask ) : _word ( word ), _mask ( mask ) {
            }

            operator bool ( ) const {
                return ( ( *_word & _mask ) != 0 );
            }

            _bit_reference& operator= ( bool value ) {
                if ( value ) {
                    *_word |= _mask;
                }
                else {
                    *_word &= ~_mask;
                }
                return ( *this );
            }

            _bit_reference& operator= ( const _bit_reference& other ) {
                return ( *this = static_cast<bool> ( other ) );
            }

            void flip ( ) {
                *_word ^= _mask;
            }
    };

    class _bit_iterator_base {

        public:

            _bit_word_type* _word;

            std::size_t     _offset;

            _bit_iterator_base ( ) : _word ( NULL ), _offset ( 0 ) {
            }

            _bit_iterator_base ( _bit_word_type* word, std::size_t offset ) : _word ( word ), _offset ( offset ) {
            }

            void _increment ( ) {
                ++_offset;
                if ( _offset == _bits_per_word ) {
                    _offset = 0;
                    ++_word;
                }
            }

            void _decrement ( ) {
                if ( _offset == 0 ) {
                    _offset = _bits_per_word - 1;
                    --_word;
                }
                else {
                    --_offset;
                }
            }

            void _advance ( std::ptrdiff_t n ) {
                std::ptrdiff_t word_bits;
                std::ptrdiff_t total;

                word_bits = static_cast<std::ptrdiff_t> ( _bits_per_word );

                total = n + static_cast<std::ptrdiff_t> ( _offset );

                _word += total / word_bits;
                total = total % word_bits;

                if ( total < 0 ) {
                    total += word_bits;
                    --_word;
                }
                _offset = static_cast<std::size_t> ( total );
            }
    };

    class _bit_iterator : public _bit_iterator_base {

        public:
            typedef std::ptrdiff_t                  difference_type;
            typedef bool                            value_type;
            typedef bool*                           pointer;
            typedef _bit_reference                  reference;
            typedef std::random_access_iterator_tag iterator_category;

            _bit_iterator ( ) : _bit_iterator_base ( ) {
            }

            _bit_iterator ( _bit_word_type* word, std::size_t offset ) : _bit_iterator_base ( word, offset ) {
            }

            reference operator* ( ) const {
                return ( reference ( _word, static_cast<_bit_word_type> ( 1 ) << _offset ) );
            }

            reference operator[] ( difference_type n ) const {
                return ( *( *this + n ) );
            }

            _bit_iterator& operator++ ( ) {
                _increment ( );
                return ( *this );
            }

            _bit_iterator operator++ ( int ) {
                _bit_iterator tmp ( *this );

                _increment ( );
                return ( tmp );
            }

            _bit_iterator& operator-- ( ) {
                _decrement ( );
                return ( *this );
            }

            _bit_iterator operator-- ( int ) {
                _bit_iterator tmp ( *this );

                _decrement ( );
                return ( tmp );
            }

            _bit_iterator& operator+= ( difference_type n ) {
                _advance ( n );
                return ( *this );
            }

            _bit_iterator& operator-= ( difference_type n ) {
                _advance ( -n );
                return ( *this );
            }

            _bit_iterator operator+ ( difference_type n ) const {
                _bit_iterator tmp ( *this );

                tmp._advance ( n );
                return ( tmp );
            }

            _bit_iterator operator- ( difference_type n ) const {
                _bit_iterator tmp ( *this );

                tmp._advance ( -n );
                return ( tmp );
            }
    };

    inline _bit_iterator operator+ ( std::ptrdiff_t n, const _bit_iterator& it ) {
        return ( it + n );
    }

    class _bit_const_iterator : public _bit_iterator_base {

        public:
            typedef std::ptrdiff_t                  difference_type;
            typedef bool                            value_type;
            typedef const bool*                     pointer;
            typedef bool                            reference;
            typedef std::random_access_iterator_tag iterator_category;

            _bit_const_iterator ( ) : _bit_iterator_base ( ) {
            }

            _bit_const_iterator ( _bit_word_type* word, std::size_t offset ) : _bit_iterator_base ( word, offset ) {
            }

            _bit_const_iterator ( const _bit_iterator& other ) : _bit_iterator_base ( other._word, other._offset ) {
            }

            reference operator* ( ) const {
                return ( ( *_word & ( static_cast<_bit_word_type> ( 1 ) << _offset ) ) != 0 );
            }

            reference operator[] ( difference_type n ) const {
                return ( *( *this + n ) );
            }

            _bit_const_iterator& operator++ ( ) {
                _increment ( );
                return ( *this );
            }

            _bit_const_iterator operator++ ( int ) {
                _bit_const_iterator tmp ( *this );

                _increment ( );
                return ( tmp );
            }

            _bit_const_iterator& operator-- ( ) {
                _decrement ( );
                return ( *this );
            }

            _bit_const_iterator operator-- ( int ) {
                _bit_const_iterator tmp ( *this );

                _decrement ( );
                return ( tmp );
            }

            _bit_const_iterator& operator+= ( difference_type n ) {
                _advance ( n );
                return ( *this );
            }

            _bit_const_iterator& operator-= ( difference_type n ) {
                _advance ( -n );
                return ( *this );
            }

            _bit_const_iterator operator+ ( difference_type n ) const {
                _bit_const_iterator tmp ( *this );

                tmp._advance ( n );
                return ( tmp );
            }

            _bit_const_iterator operator- ( difference_type n ) const {
                _bit_const_iterator tmp ( *this );

                tmp._advance ( -n );
                return ( tmp );
            }
    };

    inline _bit_const_iterator operator+ ( std::ptrdiff_t n, const _bit_const_iterator& it ) {
        return ( it + n );
    }

    inline bool operator== ( const _bit_iterator_base& lhs, const _bit_iterator_base& rhs ) {
        return ( lhs._word == rhs._word && lhs._offset == rhs._offset );
    }

    inline bool operator!= ( const _bit_iterator_base& lhs, const _bit_iterator_base& rhs ) {
        return ( !( lhs == rhs ) );
    }

    inline bool operator< ( const _bit_iterator_base& lhs, const _bit_iterator_base& rhs ) {
        return ( lhs._word < rhs._word || ( lhs._word == rhs._word && lhs._offset < rhs._offset ) );
    }

    inline bool operator> ( const _bit_iterator_base& lhs, const _bit_iterator_base& rhs ) {
        return ( rhs < lhs );
    }

    inline bool operator<= ( const _bit_iterator_base& lhs, const _bit_iterator_base& rhs ) {
        return ( !( rhs < lhs ) );
    }

    inline bool operator>= ( const _bit_iterator_base& lhs, const _bit_iterator_base& rhs ) {
        return ( !( lhs < rhs ) );
    }

    inline std::ptrdiff_t operator- ( const _bit_iterator_base& lhs, const _bit_iterator_base& rhs ) {
        return ( static_cast<std::ptrdiff_t> ( _bits_per_word ) * ( lhs._word - rhs._word )
            + ( static_cast<std::ptrdiff_t> ( lhs._offset ) - static_cast<std::ptrdiff_t> ( rhs._offset ) ) );
    }

    template <typename Alloc>
    class vector<bool, Alloc> {

        public:

            typedef bool                                            value_type;
            typedef Alloc                                           allocator_type;
            typedef _bit_reference                                  reference;
            typedef bool                                            const_reference;
            typedef _bit_reference*                                 pointer;
            typedef const bool*                                     const_pointer;
            typedef std::size_t                                     size_type;
            typedef std::ptrdiff_t                                  difference_type;
            typedef _bit_iterator                                   iterator;
            typedef _bit_const_iterator                             const_iterator;
            typedef ft::reverse_iterator<iterator>                  reverse_iterator;
            typedef ft::reverse_iterator<const_iterator>            const_reverse_iterator;

        private:

            typedef typename Alloc::template rebind<_bit_word_type>::other _word_allocator_type;

            _word_allocator_type _alloc;
            _bit_word_type*      _data;
            size_type            _size;
            size_type            _capacity;

            size_type _words_for_bits ( size_type bits ) const {
                return ( ( bits + _bits_per_word - 1 ) / _bits_per_word );
            }

            bool _get_bit ( size_type i ) const {
                return ( ( _data[i / _bits_per_word] & ( static_cast<_bit_word_type> ( 1 ) << ( i % _bits_per_word ) ) ) != 0 );
            }

            void _set_bit ( size_type i, bool value ) {
                _bit_word_type mask;

                mask = static_cast<_bit_word_type> ( 1 ) << ( i % _bits_per_word );
                if ( value ) {
                    _data[i / _bits_per_word] |= mask;
                }
                else {
                    _data[i / _bits_per_word] &= ~mask;
                }
            }

            void _fill ( size_type from, size_type to, bool value ) {
                size_type i;

                i = from;
                while ( i < to ) {
                    _set_bit ( i, value );
                    ++i;
                }
            }

            size_type _new_capacity ( size_type required ) const {
                size_type added;
                size_type growth;
                size_type new_capacity;

                if ( required > max_size ( ) ) {
                    throw ft::length_error ( "vector<bool>" );
                }

                if ( required <= _size ) {
                    return ( _capacity );
                }
                added = required - _size;
                growth = _size;

                if ( growth < added ) {
                    growth = added;
                }
                new_capacity = _size + growth;

                if ( new_capacity < _size || new_capacity > max_size ( ) ) {
                    new_capacity = max_size ( );
                }
                return ( new_capacity );
            }

            void _grow ( size_type new_capacity ) {
                size_type       new_words;
                _bit_word_type* new_data;
                size_type       old_words;
                size_type       i;

                if ( new_capacity > max_size ( ) ) {
                    throw ft::length_error ( "vector<bool>" );
                }
                new_words = _words_for_bits ( new_capacity );
                new_data = _alloc.allocate ( new_words );

                old_words = _words_for_bits ( _size );
                i = 0;
                while ( i < old_words ) {
                    new_data[i] = _data[i];
                    ++i;
                }

                if ( _capacity > 0 ) {
                    _alloc.deallocate ( _data, _words_for_bits ( _capacity ) );
                }
                _data = new_data;
                _capacity = new_words * _bits_per_word;
            }

            void _open_gap ( size_type index, size_type n ) {
                size_type old_size;
                size_type i;

                if ( n == 0 ) {
                    return ;
                }
                if ( n > max_size ( ) - _size ) {
                    throw ft::length_error ( "vector<bool>::insert" );
                }
                old_size = _size;

                if ( _size + n > _capacity ) {
                    _grow ( _new_capacity ( _size + n ) );
                }

                i = old_size;
                while ( i > index ) {
                    --i;
                    _set_bit ( i + n, _get_bit ( i ) );
                }
                _size = old_size + n;
            }

            void _insert_fill ( size_type index, size_type n, bool value ) {
                if ( n == 0 ) {
                    return ;
                }
                _open_gap ( index, n );
                _fill ( index, index + n, value );
            }

            template <typename InputIterator>
            void _insert_range ( iterator position, InputIterator first, InputIterator last ) {
                vector    tmp ( get_allocator ( ) );
                size_type index;
                size_type i;

                while ( first != last ) {
                    tmp.push_back ( *first );
                    ++first;
                }
                index = static_cast<size_type> ( position - begin ( ) );
                _open_gap ( index, tmp._size );

                i = 0;
                while ( i < tmp._size ) {
                    _set_bit ( index + i, tmp._get_bit ( i ) );
                    ++i;
                }
            }

            template <typename Integer>
            void _insert_dispatch ( iterator position, Integer n, Integer value, ft::true_type ) {
                _insert_fill ( static_cast<size_type> ( position - begin ( ) ), static_cast<size_type> ( n ), static_cast<bool> ( value ) );
            }

            template <typename InputIterator>
            void _insert_dispatch ( iterator position, InputIterator first, InputIterator last, ft::false_type ) {
                _insert_range ( position, first, last );
            }

            template <typename Integer>
            void _assign_dispatch ( Integer n, Integer value, ft::true_type ) {
                assign ( static_cast<size_type> ( n ), static_cast<bool> ( value ) );
            }

            template <typename InputIterator>
            void _assign_dispatch ( InputIterator first, InputIterator last, ft::false_type ) {
                vector tmp ( get_allocator ( ) );

                while ( first != last ) {
                    tmp.push_back ( *first );
                    ++first;
                }
                swap ( tmp );
            }

        public:

            explicit vector ( const allocator_type& alloc = allocator_type ( ) ) : _alloc ( alloc ), _data ( NULL ), _size ( 0 ), _capacity ( 0 ) {
            }

            explicit vector ( size_type n, bool value = bool ( ), const allocator_type& alloc = allocator_type ( ) ) : _alloc ( alloc ), _data ( NULL ), _size ( 0 ), _capacity ( 0 ) {
                assign ( n, value );
            }

            template <typename InputIterator>
            vector ( InputIterator first, InputIterator last, const allocator_type& alloc = allocator_type ( ) ) : _alloc ( alloc ), _data ( NULL ), _size ( 0 ), _capacity ( 0 ) {
                _assign_dispatch ( first, last, typename ft::is_integral<InputIterator>::type ( ) );
            }

            vector ( const vector& other ) : _alloc ( other._alloc ), _data ( NULL ), _size ( 0 ), _capacity ( 0 ) {
                size_type words;
                size_type i;

                if ( other._size > 0 ) {
                    _grow ( other._size );
                    words = _words_for_bits ( other._size );
                    i = 0;
                    while ( i < words ) {
                        _data[i] = other._data[i];
                        ++i;
                    }
                    _size = other._size;
                }
            }

            ~vector ( ) {
                if ( _capacity > 0 ) {
                    _alloc.deallocate ( _data, _words_for_bits ( _capacity ) );
                }
            }

            vector& operator= ( const vector& other ) {
                size_type words;
                size_type i;

                if ( this == &other ) {
                    return ( *this );
                }
                if ( other._size > _capacity ) {
                    _grow ( other._size );
                }
                words = _words_for_bits ( other._size );
                i = 0;
                while ( i < words ) {
                    _data[i] = other._data[i];
                    ++i;
                }
                _size = other._size;
                return ( *this );
            }

            template <typename InputIterator>
            void assign ( InputIterator first, InputIterator last ) {
                _assign_dispatch ( first, last, typename ft::is_integral<InputIterator>::type ( ) );
            }

            void assign ( size_type n, bool value ) {
                if ( n > max_size ( ) ) {
                    throw ft::length_error ( "vector<bool>::assign" );
                }
                if ( n > _capacity ) {
                    _grow ( n );
                }
                _fill ( 0, n, value );
                _size = n;
            }

            allocator_type get_allocator ( ) const {
                return ( allocator_type ( _alloc ) );
            }

            iterator begin ( ) {
                return ( iterator ( _data, 0 ) );
            }

            const_iterator begin ( ) const {
                return ( const_iterator ( _data, 0 ) );
            }

            iterator end ( ) {
                return ( iterator ( _data + _size / _bits_per_word, _size % _bits_per_word ) );
            }

            const_iterator end ( ) const {
                return ( const_iterator ( _data + _size / _bits_per_word, _size % _bits_per_word ) );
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
                size_type word_max;
                size_type bit_max;

                word_max = _alloc.max_size ( );
                bit_max = word_max * _bits_per_word;

                if ( bit_max / _bits_per_word != word_max ) {
                    return ( static_cast<size_type> ( -1 ) );
                }
                return ( bit_max );
            }

            void resize ( size_type n, bool value = false ) {

                if ( n < _size ) {
                    _size = n;
                }

                else if ( n > _size ) {
                    reserve ( n );
                    _fill ( _size, n, value );
                    _size = n;
                }
            }

            size_type capacity ( ) const {
                return ( _capacity );
            }

            bool empty ( ) const {
                return ( _size == 0 );
            }

            void reserve ( size_type n ) {
                if ( n > max_size ( ) ) {
                    throw ft::length_error ( "vector<bool>::reserve" );
                }
                if ( n > _capacity ) {
                    _grow ( n );
                }
            }

            reference operator[] ( size_type n ) {
                return ( reference ( _data + n / _bits_per_word, static_cast<_bit_word_type> ( 1 ) << ( n % _bits_per_word ) ) );
            }

            const_reference operator[] ( size_type n ) const {
                return ( _get_bit ( n ) );
            }

            reference at ( size_type n ) {
                if ( n >= _size ) {
                    throw ft::out_of_range ( "vector<bool>::at" );
                }
                return ( ( *this )[n] );
            }

            const_reference at ( size_type n ) const {
                if ( n >= _size ) {
                    throw ft::out_of_range ( "vector<bool>::at" );
                }
                return ( _get_bit ( n ) );
            }

            reference front ( ) {
                return ( ( *this )[0] );
            }

            const_reference front ( ) const {
                return ( _get_bit ( 0 ) );
            }

            reference back ( ) {
                return ( ( *this )[_size - 1] );
            }

            const_reference back ( ) const {
                return ( _get_bit ( _size - 1 ) );
            }

            void push_back ( bool value ) {
                if ( _size == _capacity ) {
                    _grow ( _new_capacity ( _size + 1 ) );
                }
                _set_bit ( _size, value );
                ++_size;
            }

            void pop_back ( ) {
                if ( _size > 0 ) {
                    --_size;
                }
            }

            iterator insert ( iterator position, bool value ) {
                size_type index;

                index = static_cast<size_type> ( position - begin ( ) );
                _insert_fill ( index, 1, value );
                return ( begin ( ) + static_cast<difference_type> ( index ) );
            }

            void insert ( iterator position, size_type n, bool value ) {
                _insert_fill ( static_cast<size_type> ( position - begin ( ) ), n, value );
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
                size_type count;
                size_type i;

                index = static_cast<size_type> ( first - begin ( ) );
                count = static_cast<size_type> ( last - first );
                if ( count == 0 ) {
                    return ( begin ( ) + static_cast<difference_type> ( index ) );
                }

                i = index;
                while ( i + count < _size ) {
                    _set_bit ( i, _get_bit ( i + count ) );
                    ++i;
                }
                _size -= count;
                return ( begin ( ) + static_cast<difference_type> ( index ) );
            }

            void flip ( ) {
                size_type words;
                size_type i;

                words = _words_for_bits ( _size );
                i = 0;
                while ( i < words ) {
                    _data[i] = ~_data[i];
                    ++i;
                }
            }

            static void swap ( reference x, reference y ) {
                bool tmp;

                tmp = x;
                x = y;
                y = tmp;
            }

            void swap ( vector& other ) {
                _word_allocator_type tmp_alloc ( _alloc );
                _bit_word_type*      tmp_data;
                size_type            tmp_size;
                size_type            tmp_capacity;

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
                _size = 0;
            }
    };
}

#endif
