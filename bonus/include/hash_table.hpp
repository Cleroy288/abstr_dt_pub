#ifndef HASH_TABLE_HPP
# define HASH_TABLE_HPP

# include <cstddef>
# include <iterator>
# include <memory>
# include "../../include/pair.hpp"

namespace ft {

    template <typename Pair>
    struct hash_select1st {
        typedef typename Pair::first_type result_type;

        const result_type& operator() ( const Pair& value ) const {
            return ( value.first );
        }
    };

    template <typename T>
    struct hash_identity {
        const T& operator() ( const T& value ) const {
            return ( value );
        }
    };

    template <
        typename Key,
        typename Value,
        typename KeyOfValue,
        typename Hash,
        typename Pred,
        typename Alloc
    >
    class hash_table {
        public:

            typedef Key key_type;
            typedef Value value_type;
            typedef KeyOfValue key_of_value;
            typedef Hash hasher;
            typedef Pred key_equal;
            typedef Alloc allocator_type;
            typedef typename allocator_type::reference reference;
            typedef typename allocator_type::const_reference const_reference;
            typedef typename allocator_type::pointer pointer;
            typedef typename allocator_type::const_pointer const_pointer;
            typedef typename allocator_type::difference_type difference_type;
            typedef typename allocator_type::size_type size_type;

        private:

            struct _node {

                value_type _value;

                _node* _next;

                _node ( const value_type& value ) : _value ( value ), _next ( NULL ) {
                }
            };

            typedef typename Alloc::template rebind<_node>::other _node_allocator;

            typedef typename Alloc::template rebind<_node*>::other _bucket_allocator;

            typedef _node** _bucket_pointer;

            _bucket_pointer _buckets;

            size_type _bucket_count;

            size_type _size;

            float _max_load_factor;

            hasher _hash;

            key_equal _equal;

            key_of_value _get_key;

            allocator_type _alloc;

            _node_allocator _node_alloc;

            _bucket_allocator _bucket_alloc;

        public:
            class const_iterator;
            class local_iterator;
            class const_local_iterator;

            class iterator {
                public:
                    typedef std::forward_iterator_tag iterator_category;
                    typedef Value value_type;
                    typedef typename allocator_type::difference_type difference_type;
                    typedef typename allocator_type::pointer pointer;
                    typedef typename allocator_type::reference reference;

                private:

                    hash_table* _table;

                    _node* _node_ptr;

                    size_type _bucket_index;

                    iterator ( hash_table* table, _node* node, size_type bucket_index )
                        : _table ( table ), _node_ptr ( node ), _bucket_index ( bucket_index ) {
                    }

                    friend class hash_table;
                    friend class const_iterator;

                public:
                    iterator ( ) : _table ( NULL ), _node_ptr ( NULL ), _bucket_index ( 0 ) {
                    }

                    reference operator* ( ) const {
                        return ( _node_ptr->_value );
                    }

                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    iterator& operator++ ( ) {
                        if ( _node_ptr == NULL )
                            return ( *this );

                        if ( _node_ptr->_next != NULL ) {
                            _node_ptr = _node_ptr->_next;
                            return ( *this );
                        }

                        ++_bucket_index;
                        while ( _bucket_index < _table->_bucket_count && _table->_buckets[_bucket_index] == NULL )
                            ++_bucket_index;
                        if ( _bucket_index == _table->_bucket_count )
                            _node_ptr = NULL;
                        else
                            _node_ptr = _table->_buckets[_bucket_index];
                        return ( *this );
                    }

                    iterator operator++ ( int ) {
                        iterator tmp ( *this );

                        ++( *this );
                        return ( tmp );
                    }

                    bool operator== ( const iterator& other ) const {
                        return ( _node_ptr == other._node_ptr );
                    }

                    bool operator!= ( const iterator& other ) const {
                        return ( _node_ptr != other._node_ptr );
                    }
            };

            class const_iterator {
                public:
                    typedef std::forward_iterator_tag iterator_category;
                    typedef Value value_type;
                    typedef typename allocator_type::difference_type difference_type;
                    typedef typename allocator_type::const_pointer pointer;
                    typedef typename allocator_type::const_reference reference;

                private:
                    const hash_table* _table;
                    _node* _node_ptr;
                    size_type _bucket_index;

                    const_iterator ( const hash_table* table, _node* node, size_type bucket_index )
                        : _table ( table ), _node_ptr ( node ), _bucket_index ( bucket_index ) {
                    }

                    friend class hash_table;

                public:
                    const_iterator ( ) : _table ( NULL ), _node_ptr ( NULL ), _bucket_index ( 0 ) {
                    }

                    const_iterator ( const iterator& other )
                        : _table ( other._table ), _node_ptr ( other._node_ptr ), _bucket_index ( other._bucket_index ) {
                    }

                    reference operator* ( ) const {
                        return ( _node_ptr->_value );
                    }

                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    const_iterator& operator++ ( ) {
                        if ( _node_ptr == NULL )
                            return ( *this );
                        if ( _node_ptr->_next != NULL ) {
                            _node_ptr = _node_ptr->_next;
                            return ( *this );
                        }
                        ++_bucket_index;
                        while ( _bucket_index < _table->_bucket_count && _table->_buckets[_bucket_index] == NULL )
                            ++_bucket_index;
                        if ( _bucket_index == _table->_bucket_count )
                            _node_ptr = NULL;
                        else
                            _node_ptr = _table->_buckets[_bucket_index];
                        return ( *this );
                    }

                    const_iterator operator++ ( int ) {
                        const_iterator tmp ( *this );

                        ++( *this );
                        return ( tmp );
                    }

                    bool operator== ( const const_iterator& other ) const {
                        return ( _node_ptr == other._node_ptr );
                    }

                    bool operator!= ( const const_iterator& other ) const {
                        return ( _node_ptr != other._node_ptr );
                    }
            };

            class local_iterator {
                public:
                    typedef std::forward_iterator_tag iterator_category;
                    typedef Value value_type;
                    typedef typename allocator_type::difference_type difference_type;
                    typedef typename allocator_type::pointer pointer;
                    typedef typename allocator_type::reference reference;

                private:
                    _node* _node_ptr;

                    local_iterator ( _node* node ) : _node_ptr ( node ) {
                    }

                    friend class hash_table;
                    friend class const_local_iterator;

                public:
                    local_iterator ( ) : _node_ptr ( NULL ) {
                    }

                    reference operator* ( ) const {
                        return ( _node_ptr->_value );
                    }

                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    local_iterator& operator++ ( ) {
                        if ( _node_ptr != NULL )
                            _node_ptr = _node_ptr->_next;
                        return ( *this );
                    }

                    local_iterator operator++ ( int ) {
                        local_iterator tmp ( *this );

                        ++( *this );
                        return ( tmp );
                    }

                    bool operator== ( const local_iterator& other ) const {
                        return ( _node_ptr == other._node_ptr );
                    }

                    bool operator!= ( const local_iterator& other ) const {
                        return ( _node_ptr != other._node_ptr );
                    }
            };

            class const_local_iterator {
                public:
                    typedef std::forward_iterator_tag iterator_category;
                    typedef Value value_type;
                    typedef typename allocator_type::difference_type difference_type;
                    typedef typename allocator_type::const_pointer pointer;
                    typedef typename allocator_type::const_reference reference;

                private:
                    _node* _node_ptr;

                    const_local_iterator ( _node* node ) : _node_ptr ( node ) {
                    }

                    friend class hash_table;

                public:
                    const_local_iterator ( ) : _node_ptr ( NULL ) {
                    }

                    const_local_iterator ( const local_iterator& other ) : _node_ptr ( other._node_ptr ) {
                    }

                    reference operator* ( ) const {
                        return ( _node_ptr->_value );
                    }

                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    const_local_iterator& operator++ ( ) {
                        if ( _node_ptr != NULL )
                            _node_ptr = _node_ptr->_next;
                        return ( *this );
                    }

                    const_local_iterator operator++ ( int ) {
                        const_local_iterator tmp ( *this );

                        ++( *this );
                        return ( tmp );
                    }

                    bool operator== ( const const_local_iterator& other ) const {
                        return ( _node_ptr == other._node_ptr );
                    }

                    bool operator!= ( const const_local_iterator& other ) const {
                        return ( _node_ptr != other._node_ptr );
                    }
            };

        private:

            static size_type _prime_count ( ) {
                return ( 28 );
            }

            static size_type _prime_at ( size_type index ) {
                static const size_type primes[28] = {
                    11, 23, 53, 97, 193, 389, 769, 1543,
                    3079, 6151, 12289, 24593, 49157, 98317,
                    196613, 393241, 786433, 1572869, 3145739,
                    6291469, 12582917, 25165843, 50331653,
                    100663319, 201326611, 402653189, 805306457,
                    1610612741
                };

                return ( primes[index] );
            }

            static size_type _next_bucket_count ( size_type requested ) {
                size_type i;

                i = 0;
                while ( i < _prime_count ( ) ) {
                    if ( _prime_at ( i ) >= requested )
                        return ( _prime_at ( i ) );
                    ++i;
                }
                return ( requested );
            }

            const key_type& _key_from_value ( const value_type& value ) const {
                return ( _get_key ( value ) );
            }

            const key_type& _node_key ( _node* node ) const {
                return ( _key_from_value ( node->_value ) );
            }

            _bucket_pointer _allocate_buckets ( size_type count ) {
                _bucket_pointer buckets;
                size_type i;

                buckets = _bucket_alloc.allocate ( count );
                i = 0;
                while ( i < count ) {
                    buckets[i] = NULL;
                    ++i;
                }
                return ( buckets );
            }

            void _deallocate_buckets ( ) {
                if ( _buckets != NULL )
                    _bucket_alloc.deallocate ( _buckets, _bucket_count );
                _buckets = NULL;
                _bucket_count = 0;
            }

            size_type _bucket_for_key ( const key_type& key, size_type count ) const {
                if ( count == 0 )
                    return ( 0 );
                return ( static_cast<size_type>( _hash ( key ) % count ) );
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

            _node* _find_node_in_bucket ( const key_type& key, size_type bucket_index ) const {
                _node* current;

                current = _buckets[bucket_index];
                while ( current != NULL ) {
                    if ( _equal ( _node_key ( current ), key ) == true )
                        return ( current );
                    current = current->_next;
                }
                return ( NULL );
            }

            bool _need_rehash ( size_type next_size ) const {
                if ( _bucket_count == 0 )
                    return ( true );
                return ( static_cast<float>( next_size ) > static_cast<float>( _bucket_count ) * _max_load_factor );
            }

            size_type _bucket_count_for_size ( size_type wanted_size ) const {
                size_type requested;

                requested = static_cast<size_type>( static_cast<float>( wanted_size ) / _max_load_factor ) + 1;
                return ( _next_bucket_count ( requested ) );
            }

            iterator _iterator_from_bucket_link ( _node* node, size_type bucket_index ) {
                if ( node != NULL )
                    return ( iterator ( this, node, bucket_index ) );
                ++bucket_index;
                while ( bucket_index < _bucket_count && _buckets[bucket_index] == NULL )
                    ++bucket_index;
                if ( bucket_index == _bucket_count )
                    return ( end ( ) );
                return ( iterator ( this, _buckets[bucket_index], bucket_index ) );
            }

            const_iterator _const_iterator_from_bucket_link ( _node* node, size_type bucket_index ) const {
                if ( node != NULL )
                    return ( const_iterator ( this, node, bucket_index ) );
                ++bucket_index;
                while ( bucket_index < _bucket_count && _buckets[bucket_index] == NULL )
                    ++bucket_index;
                if ( bucket_index == _bucket_count )
                    return ( end ( ) );
                return ( const_iterator ( this, _buckets[bucket_index], bucket_index ) );
            }

        public:

            explicit hash_table (
                size_type bucket_count = 11,
                const hasher& hash = hasher ( ),
                const key_equal& equal = key_equal ( ),
                const allocator_type& alloc = allocator_type ( )
            ) : _buckets ( NULL ), _bucket_count ( 0 ), _size ( 0 ), _max_load_factor ( 1.0f ), _hash ( hash ), _equal ( equal ), _get_key ( key_of_value ( ) ), _alloc ( alloc ), _node_alloc ( alloc ), _bucket_alloc ( _bucket_allocator ( ) ) {
                bucket_count = _next_bucket_count ( bucket_count );
                _buckets = _allocate_buckets ( bucket_count );
                _bucket_count = bucket_count;
            }

            hash_table ( const hash_table& other )
                : _buckets ( NULL ), _bucket_count ( 0 ), _size ( 0 ), _max_load_factor ( other._max_load_factor ), _hash ( other._hash ), _equal ( other._equal ), _get_key ( other._get_key ), _alloc ( other._alloc ), _node_alloc ( other._node_alloc ), _bucket_alloc ( _bucket_allocator ( ) ) {
                _buckets = _allocate_buckets ( other._bucket_count );
                _bucket_count = other._bucket_count;
                insert_equal ( other.begin ( ), other.end ( ) );
            }

            ~hash_table ( ) {
                clear ( );
                _deallocate_buckets ( );
            }

            hash_table& operator= ( const hash_table& other ) {
                if ( this == &other )
                    return ( *this );
                clear ( );
                _deallocate_buckets ( );
                _max_load_factor = other._max_load_factor;
                _hash = other._hash;
                _equal = other._equal;
                _get_key = other._get_key;
                _alloc = other._alloc;
                _node_alloc = other._node_alloc;
                _buckets = _allocate_buckets ( other._bucket_count );
                _bucket_count = other._bucket_count;
                insert_equal ( other.begin ( ), other.end ( ) );
                return ( *this );
            }

            iterator begin ( ) {
                size_type bucket_index;

                bucket_index = 0;
                while ( bucket_index < _bucket_count && _buckets[bucket_index] == NULL )
                    ++bucket_index;
                if ( bucket_index == _bucket_count )
                    return ( end ( ) );
                return ( iterator ( this, _buckets[bucket_index], bucket_index ) );
            }

            const_iterator begin ( ) const {
                size_type bucket_index;

                bucket_index = 0;
                while ( bucket_index < _bucket_count && _buckets[bucket_index] == NULL )
                    ++bucket_index;
                if ( bucket_index == _bucket_count )
                    return ( end ( ) );
                return ( const_iterator ( this, _buckets[bucket_index], bucket_index ) );
            }

            const_iterator cbegin ( ) const {
                return ( begin ( ) );
            }

            iterator end ( ) {
                return ( iterator ( this, NULL, _bucket_count ) );
            }

            const_iterator end ( ) const {
                return ( const_iterator ( this, NULL, _bucket_count ) );
            }

            const_iterator cend ( ) const {
                return ( end ( ) );
            }

            bool empty ( ) const {
                return ( _size == 0 );
            }

            size_type size ( ) const {
                return ( _size );
            }

            size_type max_size ( ) const {
                return ( _node_alloc.max_size ( ) );
            }

            allocator_type get_allocator ( ) const {
                return ( _alloc );
            }

            ft::pair<iterator, bool> insert_unique ( const value_type& value ) {
                size_type bucket_index;
                _node* found;
                _node* node;
                const key_type& key = _key_from_value ( value );

                bucket_index = _bucket_for_key ( key, _bucket_count );
                found = _find_node_in_bucket ( key, bucket_index );
                if ( found != NULL )
                    return ( ft::make_pair ( iterator ( this, found, bucket_index ), false ) );

                if ( _need_rehash ( _size + 1 ) == true ) {
                    rehash ( _bucket_count_for_size ( _size + 1 ) );
                    bucket_index = _bucket_for_key ( key, _bucket_count );
                }

                node = _create_node ( value );
                node->_next = _buckets[bucket_index];
                _buckets[bucket_index] = node;
                ++_size;
                return ( ft::make_pair ( iterator ( this, node, bucket_index ), true ) );
            }

            iterator insert_unique ( iterator position, const value_type& value ) {
                ( void ) position;
                return ( insert_unique ( value ).first );
            }

            template <typename InputIterator>
            void insert_unique ( InputIterator first, InputIterator last ) {
                while ( first != last ) {
                    insert_unique ( *first );
                    ++first;
                }
            }

            iterator insert_equal ( const value_type& value ) {
                size_type bucket_index;
                _node* current;
                _node* node;
                const key_type& key = _key_from_value ( value );

                if ( _need_rehash ( _size + 1 ) == true )
                    rehash ( _bucket_count_for_size ( _size + 1 ) );
                bucket_index = _bucket_for_key ( key, _bucket_count );
                current = _buckets[bucket_index];

                while ( current != NULL ) {
                    if ( _equal ( _node_key ( current ), key ) == true ) {
                        node = _create_node ( value );
                        node->_next = current->_next;
                        current->_next = node;
                        ++_size;
                        return ( iterator ( this, node, bucket_index ) );
                    }
                    current = current->_next;
                }

                node = _create_node ( value );
                node->_next = _buckets[bucket_index];
                _buckets[bucket_index] = node;
                ++_size;
                return ( iterator ( this, node, bucket_index ) );
            }

            iterator insert_equal ( iterator position, const value_type& value ) {
                ( void ) position;
                return ( insert_equal ( value ) );
            }

            template <typename InputIterator>
            void insert_equal ( InputIterator first, InputIterator last ) {
                while ( first != last ) {
                    insert_equal ( *first );
                    ++first;
                }
            }

            iterator erase ( iterator position ) {
                iterator next;
                _node* current;
                _node* previous;
                size_type bucket_index;

                if ( position == end ( ) )
                    return ( end ( ) );

                next = position;
                ++next;
                bucket_index = position._bucket_index;
                current = _buckets[bucket_index];
                previous = NULL;
                while ( current != NULL ) {
                    if ( current == position._node_ptr ) {

                        if ( previous == NULL )
                            _buckets[bucket_index] = current->_next;
                        else

                            previous->_next = current->_next;
                        _destroy_node ( current );
                        --_size;
                        return ( next );
                    }
                    previous = current;
                    current = current->_next;
                }
                return ( next );
            }

            const_iterator erase ( const_iterator position ) {

                return ( const_iterator ( erase ( iterator ( this, position._node_ptr, position._bucket_index ) ) ) );
            }

            size_type erase_unique ( const key_type& key ) {
                iterator found;

                found = find ( key );
                if ( found == end ( ) )
                    return ( 0 );
                erase ( found );
                return ( 1 );
            }

            size_type erase_equal ( const key_type& key ) {
                size_type bucket_index;
                size_type removed;
                _node* current;
                _node* previous;
                _node* next;

                bucket_index = _bucket_for_key ( key, _bucket_count );
                current = _buckets[bucket_index];
                previous = NULL;
                removed = 0;
                while ( current != NULL ) {
                    next = current->_next;
                    if ( _equal ( _node_key ( current ), key ) == true ) {
                        if ( previous == NULL )
                            _buckets[bucket_index] = next;
                        else
                            previous->_next = next;
                        _destroy_node ( current );
                        --_size;
                        ++removed;
                    }
                    else

                        previous = current;
                    current = next;
                }
                return ( removed );
            }

            iterator erase ( iterator first, iterator last ) {
                while ( first != last )
                    first = erase ( first );
                return ( last );
            }

            const_iterator erase ( const_iterator first, const_iterator last ) {
                while ( first != last )
                    first = erase ( first );
                return ( last );
            }

            void clear ( ) {
                _node* current;
                _node* next;
                size_type bucket_index;

                bucket_index = 0;
                while ( bucket_index < _bucket_count ) {
                    current = _buckets[bucket_index];
                    while ( current != NULL ) {

                        next = current->_next;
                        _destroy_node ( current );
                        current = next;
                    }
                    _buckets[bucket_index] = NULL;
                    ++bucket_index;
                }
                _size = 0;
            }

            void swap ( hash_table& other ) {
                _bucket_pointer tmp_buckets;
                size_type tmp_bucket_count;
                size_type tmp_size;
                float tmp_max_load_factor;
                hasher tmp_hash ( _hash );
                key_equal tmp_equal ( _equal );
                key_of_value tmp_get_key ( _get_key );
                allocator_type tmp_alloc ( _alloc );
                _node_allocator tmp_node_alloc ( _node_alloc );

                tmp_buckets = _buckets;
                tmp_bucket_count = _bucket_count;
                tmp_size = _size;
                tmp_max_load_factor = _max_load_factor;
                _buckets = other._buckets;
                _bucket_count = other._bucket_count;
                _size = other._size;
                _max_load_factor = other._max_load_factor;
                _hash = other._hash;
                _equal = other._equal;
                _get_key = other._get_key;
                _alloc = other._alloc;
                _node_alloc = other._node_alloc;
                other._buckets = tmp_buckets;
                other._bucket_count = tmp_bucket_count;
                other._size = tmp_size;
                other._max_load_factor = tmp_max_load_factor;
                other._hash = tmp_hash;
                other._equal = tmp_equal;
                other._get_key = tmp_get_key;
                other._alloc = tmp_alloc;
                other._node_alloc = tmp_node_alloc;
            }

            iterator find ( const key_type& key ) {
                size_type bucket_index;
                _node* found;

                bucket_index = _bucket_for_key ( key, _bucket_count );
                found = _find_node_in_bucket ( key, bucket_index );
                if ( found == NULL )
                    return ( end ( ) );
                return ( iterator ( this, found, bucket_index ) );
            }

            const_iterator find ( const key_type& key ) const {
                size_type bucket_index;
                _node* found;

                bucket_index = _bucket_for_key ( key, _bucket_count );
                found = _find_node_in_bucket ( key, bucket_index );
                if ( found == NULL )
                    return ( end ( ) );
                return ( const_iterator ( this, found, bucket_index ) );
            }

            size_type count_unique ( const key_type& key ) const {
                if ( find ( key ) == end ( ) )
                    return ( 0 );
                return ( 1 );
            }

            size_type count_equal ( const key_type& key ) const {
                size_type bucket_index;
                size_type result;
                _node* current;

                bucket_index = _bucket_for_key ( key, _bucket_count );
                result = 0;
                current = _buckets[bucket_index];
                while ( current != NULL ) {
                    if ( _equal ( _node_key ( current ), key ) == true )
                        ++result;
                    current = current->_next;
                }
                return ( result );
            }

            ft::pair<iterator, iterator> equal_range ( const key_type& key ) {
                size_type bucket_index;
                _node* current;
                _node* after_equal;

                bucket_index = _bucket_for_key ( key, _bucket_count );
                current = _buckets[bucket_index];
                while ( current != NULL ) {
                    if ( _equal ( _node_key ( current ), key ) == true ) {
                        after_equal = current->_next;
                        while ( after_equal != NULL && _equal ( _node_key ( after_equal ), key ) == true )
                            after_equal = after_equal->_next;
                        return ( ft::make_pair ( iterator ( this, current, bucket_index ), _iterator_from_bucket_link ( after_equal, bucket_index ) ) );
                    }
                    current = current->_next;
                }
                return ( ft::make_pair ( end ( ), end ( ) ) );
            }

            ft::pair<const_iterator, const_iterator> equal_range ( const key_type& key ) const {
                size_type bucket_index;
                _node* current;
                _node* after_equal;

                bucket_index = _bucket_for_key ( key, _bucket_count );
                current = _buckets[bucket_index];
                while ( current != NULL ) {
                    if ( _equal ( _node_key ( current ), key ) == true ) {
                        after_equal = current->_next;
                        while ( after_equal != NULL && _equal ( _node_key ( after_equal ), key ) == true )
                            after_equal = after_equal->_next;
                        return ( ft::make_pair ( const_iterator ( this, current, bucket_index ), _const_iterator_from_bucket_link ( after_equal, bucket_index ) ) );
                    }
                    current = current->_next;
                }
                return ( ft::make_pair ( end ( ), end ( ) ) );
            }

            local_iterator begin ( size_type bucket_index ) {
                if ( bucket_index >= _bucket_count )
                    return ( local_iterator ( NULL ) );
                return ( local_iterator ( _buckets[bucket_index] ) );
            }

            const_local_iterator begin ( size_type bucket_index ) const {
                if ( bucket_index >= _bucket_count )
                    return ( const_local_iterator ( NULL ) );
                return ( const_local_iterator ( _buckets[bucket_index] ) );
            }

            const_local_iterator cbegin ( size_type bucket_index ) const {
                return ( begin ( bucket_index ) );
            }

            local_iterator end ( size_type bucket_index ) {
                ( void ) bucket_index;
                return ( local_iterator ( NULL ) );
            }

            const_local_iterator end ( size_type bucket_index ) const {
                ( void ) bucket_index;
                return ( const_local_iterator ( NULL ) );
            }

            const_local_iterator cend ( size_type bucket_index ) const {
                return ( end ( bucket_index ) );
            }

            size_type bucket_count ( ) const {
                return ( _bucket_count );
            }

            size_type max_bucket_count ( ) const {
                return ( _bucket_alloc.max_size ( ) );
            }

            size_type bucket_size ( size_type bucket_index ) const {
                _node* current;
                size_type result;

                if ( bucket_index >= _bucket_count )
                    return ( 0 );
                result = 0;
                current = _buckets[bucket_index];
                while ( current != NULL ) {
                    ++result;
                    current = current->_next;
                }
                return ( result );
            }

            size_type bucket ( const key_type& key ) const {
                return ( _bucket_for_key ( key, _bucket_count ) );
            }

            float load_factor ( ) const {
                if ( _bucket_count == 0 )
                    return ( 0.0f );
                return ( static_cast<float>( _size ) / static_cast<float>( _bucket_count ) );
            }

            float max_load_factor ( ) const {
                return ( _max_load_factor );
            }

            void max_load_factor ( float factor ) {
                if ( factor > 0.0f )
                    _max_load_factor = factor;
            }

            void rehash ( size_type count ) {
                _bucket_pointer new_buckets;
                _node* current;
                _node* next;
                size_type old_bucket;
                size_type new_bucket;
                size_type minimum_count;

                minimum_count = _bucket_count_for_size ( _size );
                if ( count < minimum_count )
                    count = minimum_count;
                count = _next_bucket_count ( count );
                if ( count == _bucket_count )
                    return ;
                new_buckets = _allocate_buckets ( count );
                old_bucket = 0;
                while ( old_bucket < _bucket_count ) {
                    current = _buckets[old_bucket];
                    while ( current != NULL ) {

                        next = current->_next;
                        new_bucket = _bucket_for_key ( _node_key ( current ), count );

                        current->_next = new_buckets[new_bucket];
                        new_buckets[new_bucket] = current;
                        current = next;
                    }
                    ++old_bucket;
                }
                _bucket_alloc.deallocate ( _buckets, _bucket_count );
                _buckets = new_buckets;
                _bucket_count = count;
            }

            void reserve ( size_type count ) {
                rehash ( _bucket_count_for_size ( count ) );
            }

            hasher hash_function ( ) const {
                return ( _hash );
            }

            key_equal key_eq ( ) const {
                return ( _equal );
            }
    };
}

#endif
