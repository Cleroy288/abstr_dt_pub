#ifndef BTREE_MAP_HPP
# define BTREE_MAP_HPP

// btree_map
//
// Ordered associative container storing key/value pairs, like ft::map.
// The difference is the internal storage: one B-tree node stores several sorted values.
// This gives better cache locality than a classic red black tree, because iteration and
// search touch fewer allocations and fewer pointers.
//
// Tradeoff: values can move inside nodes during insert/erase, so iterator/reference
// stability is weaker than std::map. Each public method below documents its effects,
// parameters, return value, exceptions, invalidations and complexity.

# include <cstddef>
# include <iterator>
# include <memory>
# include "../../include/exception.hpp"
# include "../../include/less.hpp"
# include "../../include/pair.hpp"
# include "../../include/reverse_iterator.hpp"

namespace ft {
    template <
        typename Key,
        typename T,
        typename Compare = ft::less<Key>,
        typename Alloc = std::allocator<ft::pair<const Key, T> >
    >
    class btree_map {
        public:
            typedef Key key_type;
            typedef T mapped_type;
            typedef ft::pair<const Key, T> value_type;
            typedef Compare key_compare;
            typedef Alloc allocator_type;
            typedef typename allocator_type::reference reference;
            typedef typename allocator_type::const_reference const_reference;
            typedef typename allocator_type::pointer pointer;
            typedef typename allocator_type::const_pointer const_pointer;
            typedef typename allocator_type::difference_type difference_type;
            typedef typename allocator_type::size_type size_type;

            class value_compare {
                friend class btree_map;

                private:
                    key_compare _comp;

                    value_compare ( key_compare comp ) : _comp ( comp ) {
                    }

                public:
                    // Effects: compares two stored values using only their keys.
                    // Parameters: lhs and rhs are values from the container.
                    // Returns: true if lhs must be ordered before rhs.
                    // Throws: whatever the key comparison object throws.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    bool operator() ( const value_type& lhs, const value_type& rhs ) const {
                        return ( _comp ( lhs.first, rhs.first ) );
                    }
            };

        private:
            enum {

                _target_node_bytes = 256,
                _node_header_bytes = sizeof(bool) + sizeof(size_type) + sizeof(void*) * 2,
                _node_payload_bytes = (
                    _target_node_bytes > _node_header_bytes
                    ? _target_node_bytes - _node_header_bytes
                    : 0
                ),
                _raw_max_values = _node_payload_bytes / sizeof(value_type),
                _max_values = (_raw_max_values < 4 ? 4 : _raw_max_values),
                _max_children = _max_values + 1
            };

            struct _node_base {
                bool _leaf;
                size_type _count;
                _node_base* _parent;
                value_type* _values;

                _node_base ( bool leaf ) : _leaf ( leaf ), _count ( 0 ), _parent ( NULL ), _values ( NULL ) {
                }
            };

            struct _internal_node : public _node_base {
                _node_base** _children;

                _internal_node ( ) : _node_base ( false ), _children ( NULL ) {
                }
            };

            typedef typename Alloc::template rebind<_node_base>::other _node_allocator;
            typedef typename Alloc::template rebind<_internal_node>::other _internal_node_allocator;
            typedef typename Alloc::template rebind<_node_base*>::other _child_allocator;

            _node_base* _root;
            size_type _size;
            key_compare _comp;
            allocator_type _alloc;
            _node_allocator _node_alloc;
            _internal_node_allocator _internal_node_alloc;
            _child_allocator _child_alloc;

            struct _search_result {
                _node_base* node;
                size_type index;
                bool found;

                _search_result ( ) : node ( NULL ), index ( 0 ), found ( false ) {
                }
            };

        public:
            class const_iterator;

            class iterator {
                public:
                    typedef std::bidirectional_iterator_tag iterator_category;
                    typedef typename ft::btree_map<Key, T, Compare, Alloc>::value_type value_type;
                    typedef typename ft::btree_map<Key, T, Compare, Alloc>::difference_type difference_type;
                    typedef typename ft::btree_map<Key, T, Compare, Alloc>::pointer pointer;
                    typedef typename ft::btree_map<Key, T, Compare, Alloc>::reference reference;

                private:
                    btree_map* _tree;
                    _node_base* _node_ptr;
                    size_type _index;

                    iterator ( btree_map* tree, _node_base* node, size_type index ) : _tree ( tree ), _node_ptr ( node ), _index ( index ) {
                    }

                    friend class btree_map;
                    friend class const_iterator;

                public:
                    // Effects: constructs a singular iterator.
                    // Parameters: none.
                    // Returns: none.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    iterator ( ) : _tree ( NULL ), _node_ptr ( NULL ), _index ( 0 ) {
                    }

                    // Effects: accesses the value currently denoted by this iterator.
                    // Parameters: none.
                    // Returns: a mutable reference to the current value.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    reference operator* ( ) const {
                        return ( _node_ptr->_values[_index] );
                    }

                    // Effects: accesses the current value as a pointer.
                    // Parameters: none.
                    // Returns: a mutable pointer to the current value.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    // Effects: advances this iterator to the next value in key order.
                    // Parameters: none.
                    // Returns: *this after increment.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (amortized O(1), worst case O(log n)).
                    iterator& operator++ ( ) {
                        _tree->_next_position ( _node_ptr, _index );
                        return ( *this );
                    }

                    // Effects: advances this iterator to the next value in key order.
                    // Parameters: int is the dummy postfix parameter.
                    // Returns: the iterator value before increment.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (amortized O(1), worst case O(log n)).
                    iterator operator++ ( int ) {
                        iterator tmp ( *this );

                        ++( *this );
                        return ( tmp );
                    }

                    // Effects: moves this iterator to the previous value in key order.
                    // Parameters: none.
                    // Returns: *this after decrement.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (amortized O(1), worst case O(log n)).
                    iterator& operator-- ( ) {
                        _tree->_previous_position ( _node_ptr, _index );
                        return ( *this );
                    }

                    // Effects: moves this iterator to the previous value in key order.
                    // Parameters: int is the dummy postfix parameter.
                    // Returns: the iterator value before decrement.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (amortized O(1), worst case O(log n)).
                    iterator operator-- ( int ) {
                        iterator tmp ( *this );

                        --( *this );
                        return ( tmp );
                    }

                    // Effects: compares iterator position.
                    // Parameters: other is the iterator to compare with.
                    // Returns: true if both iterators denote the same position.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    bool operator== ( const iterator& other ) const {
                        return ( _node_ptr == other._node_ptr && _index == other._index );
                    }

                    // Effects: compares iterator position.
                    // Parameters: other is the iterator to compare with.
                    // Returns: true if both iterators denote different positions.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    bool operator!= ( const iterator& other ) const {
                        return ( !( *this == other ) );
                    }
            };

            class const_iterator {
                public:
                    typedef std::bidirectional_iterator_tag iterator_category;
                    typedef typename ft::btree_map<Key, T, Compare, Alloc>::value_type value_type;
                    typedef typename ft::btree_map<Key, T, Compare, Alloc>::difference_type difference_type;
                    typedef typename ft::btree_map<Key, T, Compare, Alloc>::const_pointer pointer;
                    typedef typename ft::btree_map<Key, T, Compare, Alloc>::const_reference reference;

                private:
                    const btree_map* _tree;
                    _node_base* _node_ptr;
                    size_type _index;

                    const_iterator ( const btree_map* tree, _node_base* node, size_type index ) : _tree ( tree ), _node_ptr ( node ), _index ( index ) {
                    }

                    friend class btree_map;

                public:
                    // Effects: constructs a singular const iterator.
                    // Parameters: none.
                    // Returns: none.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    const_iterator ( ) : _tree ( NULL ), _node_ptr ( NULL ), _index ( 0 ) {
                    }

                    // Effects: converts a mutable iterator into a const iterator.
                    // Parameters: other is the source iterator.
                    // Returns: none.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    const_iterator ( const iterator& other ) : _tree ( other._tree ), _node_ptr ( other._node_ptr ), _index ( other._index ) {
                    }

                    // Effects: accesses the value currently denoted by this iterator.
                    // Parameters: none.
                    // Returns: a const reference to the current value.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    reference operator* ( ) const {
                        return ( _node_ptr->_values[_index] );
                    }

                    // Effects: accesses the current value as a pointer.
                    // Parameters: none.
                    // Returns: a const pointer to the current value.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    // Effects: advances this iterator to the next value in key order.
                    // Parameters: none.
                    // Returns: *this after increment.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (amortized O(1), worst case O(log n)).
                    const_iterator& operator++ ( ) {
                        _tree->_next_position ( _node_ptr, _index );
                        return ( *this );
                    }

                    // Effects: advances this iterator to the next value in key order.
                    // Parameters: int is the dummy postfix parameter.
                    // Returns: the iterator value before increment.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (amortized O(1), worst case O(log n)).
                    const_iterator operator++ ( int ) {
                        const_iterator tmp ( *this );

                        ++( *this );
                        return ( tmp );
                    }

                    // Effects: moves this iterator to the previous value in key order.
                    // Parameters: none.
                    // Returns: *this after decrement.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (amortized O(1), worst case O(log n)).
                    const_iterator& operator-- ( ) {
                        _tree->_previous_position ( _node_ptr, _index );
                        return ( *this );
                    }

                    // Effects: moves this iterator to the previous value in key order.
                    // Parameters: int is the dummy postfix parameter.
                    // Returns: the iterator value before decrement.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (amortized O(1), worst case O(log n)).
                    const_iterator operator-- ( int ) {
                        const_iterator tmp ( *this );

                        --( *this );
                        return ( tmp );
                    }

                    // Effects: compares iterator position.
                    // Parameters: other is the iterator to compare with.
                    // Returns: true if both iterators denote the same position.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    bool operator== ( const const_iterator& other ) const {
                        return ( _node_ptr == other._node_ptr && _index == other._index );
                    }

                    // Effects: compares iterator position.
                    // Parameters: other is the iterator to compare with.
                    // Returns: true if both iterators denote different positions.
                    // Throws: none.
                    // Invalidation: none.
                    // Complexity: (O(1)).
                    bool operator!= ( const const_iterator& other ) const {
                        return ( !( *this == other ) );
                    }
            };

            typedef ft::reverse_iterator<iterator> reverse_iterator;
            typedef ft::reverse_iterator<const_iterator> const_reverse_iterator;

        private:
            _node_base** _children ( _node_base* node ) const {
                return ( static_cast<_internal_node*>(node)->_children );
            }

            bool _key_equal ( const key_type& lhs, const key_type& rhs ) const {
                return ( _comp ( lhs, rhs ) == false && _comp ( rhs, lhs ) == false );
            }

            size_type _find_value_index ( _node_base* node, const key_type& key ) const {
                size_type index;

                index = 0;
                while ( index < node->_count && _comp ( node->_values[index].first, key ) == true )
                    ++index;
                return ( index );
            }

            _node_base* _create_leaf_node ( ) {
                _node_base* node;

                node = _node_alloc.allocate ( 1 );
                try {
                    _node_alloc.construct ( node, _node_base ( true ) );
                    node->_values = _alloc.allocate ( _max_values );
                }
                catch (...) {
                    if ( node->_values != NULL )
                        _alloc.deallocate ( node->_values, _max_values );
                    _node_alloc.destroy ( node );
                    _node_alloc.deallocate ( node, 1 );
                    throw;
                }
                return ( node );
            }

            _node_base* _create_internal_node ( ) {
                _internal_node* node;
                size_type i;

                node = _internal_node_alloc.allocate ( 1 );
                try {
                    _internal_node_alloc.construct ( node, _internal_node ( ) );
                    node->_values = _alloc.allocate ( _max_values );
                    node->_children = _child_alloc.allocate ( _max_children );
                }
                catch (...) {
                    if ( node->_children != NULL )
                        _child_alloc.deallocate ( node->_children, _max_children );
                    if ( node->_values != NULL )
                        _alloc.deallocate ( node->_values, _max_values );
                    _internal_node_alloc.destroy ( node );
                    _internal_node_alloc.deallocate ( node, 1 );
                    throw;
                }
                i = 0;
                while ( i < _max_children ) {
                    node->_children[i] = NULL;
                    ++i;
                }
                return ( node );
            }

            _node_base* _create_node ( bool leaf ) {
                if ( leaf == true )
                    return ( _create_leaf_node ( ) );
                return ( _create_internal_node ( ) );
            }

            void _destroy_node_only ( _node_base* node ) {
                _alloc.deallocate ( node->_values, _max_values );
                if ( node->_leaf == true ) {
                    _node_alloc.destroy ( node );
                    _node_alloc.deallocate ( node, 1 );
                }
                else {
                    _internal_node* internal;

                    internal = static_cast<_internal_node*>(node);
                    _child_alloc.deallocate ( internal->_children, _max_children );
                    _internal_node_alloc.destroy ( internal );
                    _internal_node_alloc.deallocate ( internal, 1 );
                }
            }

            void _destroy_subtree ( _node_base* node ) {
                size_type i;

                if ( node == NULL )
                    return ;
                if ( node->_leaf == false ) {
                    i = 0;
                    while ( i <= node->_count ) {
                        _destroy_subtree ( _children ( node )[i] );
                        ++i;
                    }
                }
                i = 0;
                while ( i < node->_count ) {
                    _alloc.destroy ( node->_values + i );
                    ++i;
                }
                _destroy_node_only ( node );
            }

            void _construct_value ( _node_base* node, size_type index, const value_type& value ) {
                _alloc.construct ( node->_values + index, value );
            }

            void _destroy_value ( _node_base* node, size_type index ) {
                _alloc.destroy ( node->_values + index );
            }

            void _shift_values_right ( _node_base* node, size_type first_index ) {
                size_type index;

                index = node->_count;
                while ( index > first_index ) {
                    _construct_value ( node, index, node->_values[index - 1] );
                    _destroy_value ( node, index - 1 );
                    --index;
                }
            }

            void _shift_children_right ( _node_base* node, size_type first_index ) {
                size_type index;
                _node_base** children;

                children = _children ( node );
                index = node->_count + 1;
                while ( index > first_index ) {
                    children[index] = children[index - 1];
                    --index;
                }
            }

            void _split_child ( _node_base* parent, size_type child_index ) {
                _node_base* left;
                _node_base* right;
                _node_base** parent_children;
                _node_base** left_children;
                _node_base** right_children;
                size_type middle;
                size_type right_count;
                size_type index;

                parent_children = _children ( parent );
                left = parent_children[child_index];
                right = _create_node ( left->_leaf );
                right->_parent = parent;
                middle = left->_count / 2;
                right_count = left->_count - middle - 1;
                index = 0;
                while ( index < right_count ) {
                    _construct_value ( right, index, left->_values[middle + 1 + index] );
                    _destroy_value ( left, middle + 1 + index );
                    ++index;
                }
                if ( left->_leaf == false ) {
                    left_children = _children ( left );
                    right_children = _children ( right );
                    index = 0;
                    while ( index <= right_count ) {
                        right_children[index] = left_children[middle + 1 + index];
                        if ( right_children[index] != NULL )
                            right_children[index]->_parent = right;
                        left_children[middle + 1 + index] = NULL;
                        ++index;
                    }
                }
                right->_count = right_count;
                _shift_children_right ( parent, child_index + 1 );
                parent_children = _children ( parent );
                parent_children[child_index + 1] = right;
                _shift_values_right ( parent, child_index );
                _construct_value ( parent, child_index, left->_values[middle] );
                _destroy_value ( left, middle );
                left->_count = middle;
                ++parent->_count;
            }

            void _insert_non_full ( _node_base* node, const value_type& value ) {
                size_type index;
                _node_base** children;

                index = node->_count;
                if ( node->_leaf == true ) {
                    while ( index > 0 && _comp ( value.first, node->_values[index - 1].first ) == true ) {
                        _construct_value ( node, index, node->_values[index - 1] );
                        _destroy_value ( node, index - 1 );
                        --index;
                    }
                    _construct_value ( node, index, value );
                    ++node->_count;
                    return ;
                }
                while ( index > 0 && _comp ( value.first, node->_values[index - 1].first ) == true )
                    --index;
                children = _children ( node );
                if ( children[index]->_count == _max_values ) {
                    _split_child ( node, index );
                    children = _children ( node );
                    if ( _comp ( node->_values[index].first, value.first ) == true )
                        ++index;
                }
                _insert_non_full ( children[index], value );
            }

            _search_result _search ( const key_type& key ) const {
                _search_result result;
                _node_base* current;
                size_type index;

                current = _root;
                while ( current != NULL ) {
                    index = _find_value_index ( current, key );
                    if ( index < current->_count && _key_equal ( current->_values[index].first, key ) == true ) {
                        result.node = current;
                        result.index = index;
                        result.found = true;
                        return ( result );
                    }
                    if ( current->_leaf == true )
                        return ( result );
                    current = _children ( current )[index];
                }
                return ( result );
            }

            _search_result _minimum_position ( _node_base* node ) const {
                _search_result result;

                while ( node != NULL && node->_leaf == false )
                    node = _children ( node )[0];
                if ( node != NULL && node->_count > 0 ) {
                    result.node = node;
                    result.index = 0;
                    result.found = true;
                }
                return ( result );
            }

            _search_result _maximum_position ( _node_base* node ) const {
                _search_result result;

                while ( node != NULL && node->_leaf == false )
                    node = _children ( node )[node->_count];
                if ( node != NULL && node->_count > 0 ) {
                    result.node = node;
                    result.index = node->_count - 1;
                    result.found = true;
                }
                return ( result );
            }

            size_type _child_index ( _node_base* parent, _node_base* child ) const {
                size_type index;
                _node_base** children;

                children = _children ( parent );
                index = 0;
                while ( index <= parent->_count ) {
                    if ( children[index] == child )
                        return ( index );
                    ++index;
                }
                return ( parent->_count );
            }

            void _next_position ( _node_base*& node, size_type& index ) const {
                _search_result result;
                _node_base* parent;
                size_type child_index;
                _node_base** children;

                if ( node == NULL )
                    return ;

                if ( node->_leaf == false && _children ( node )[index + 1] != NULL ) {
                    children = _children ( node );
                    result = _minimum_position ( children[index + 1] );
                    node = result.node;
                    index = result.index;
                    return ;
                }

                if ( index + 1 < node->_count ) {
                    ++index;
                    return ;
                }
                while ( node->_parent != NULL ) {
                    parent = node->_parent;
                    child_index = _child_index ( parent, node );

                    if ( child_index < parent->_count ) {
                        node = parent;
                        index = child_index;
                        return ;
                    }
                    node = parent;
                }
                node = NULL;
                index = 0;
            }

            void _previous_position ( _node_base*& node, size_type& index ) const {
                _search_result result;
                _node_base* parent;
                size_type child_index;
                _node_base** children;

                if ( node == NULL ) {
                    result = _maximum_position ( _root );
                    node = result.node;
                    index = result.index;
                    return ;
                }
                if ( node->_leaf == false && _children ( node )[index] != NULL ) {
                    children = _children ( node );
                    result = _maximum_position ( children[index] );
                    node = result.node;
                    index = result.index;
                    return ;
                }
                if ( index > 0 ) {
                    --index;
                    return ;
                }
                while ( node->_parent != NULL ) {
                    parent = node->_parent;
                    child_index = _child_index ( parent, node );
                    if ( child_index > 0 ) {
                        node = parent;
                        index = child_index - 1;
                        return ;
                    }
                    node = parent;
                }
                node = NULL;
                index = 0;
            }

            _search_result _lower_bound_position ( const key_type& key ) const {
                _search_result result;
                _node_base* current;
                size_type index;

                current = _root;
                while ( current != NULL ) {
                    index = _find_value_index ( current, key );
                    if ( index < current->_count ) {
                        result.node = current;
                        result.index = index;
                        result.found = true;
                        if ( current->_leaf == true )
                            return ( result );
                        current = _children ( current )[index];
                    }
                    else {
                        if ( current->_leaf == true )
                            return ( result );
                        current = _children ( current )[current->_count];
                    }
                }
                return ( result );
            }

            _search_result _upper_bound_position ( const key_type& key ) const {
                _search_result result;
                _node_base* current;
                size_type index;

                current = _root;
                while ( current != NULL ) {
                    index = 0;
                    while ( index < current->_count && _comp ( key, current->_values[index].first ) == false )
                        ++index;
                    if ( index < current->_count ) {
                        result.node = current;
                        result.index = index;
                        result.found = true;
                        if ( current->_leaf == true )
                            return ( result );
                        current = _children ( current )[index];
                    }
                    else {
                        if ( current->_leaf == true )
                            return ( result );
                        current = _children ( current )[current->_count];
                    }
                }
                return ( result );
            }

            void _copy_from ( const btree_map& other ) {
                const_iterator it;

                it = other.begin ( );
                while ( it != other.end ( ) ) {
                    insert ( *it );
                    ++it;
                }
            }

        public:
            // Effects: constructs an empty btree_map.
            // Parameters: comp is the key ordering relation, alloc is the allocator.
            // Returns: none.
            // Throws: whatever copying comp or alloc throws.
            // Invalidation: none, because no iterator or reference exists yet.
            // Complexity: (O(1)).
            explicit btree_map ( const key_compare& comp = key_compare ( ), const allocator_type& alloc = allocator_type ( ) )
                : _root ( NULL ), _size ( 0 ), _comp ( comp ), _alloc ( alloc ), _node_alloc ( alloc ), _internal_node_alloc ( alloc ), _child_alloc ( _child_allocator ( ) ) {
            }

            // Effects: constructs a btree_map containing the values in [first, last).
            // Parameters: first and last delimit the input range; comp and alloc configure the container.
            // Returns: none.
            // Throws: allocation, value construction, iterator operations or comparison may throw.
            // Invalidation: none outside the object being constructed.
            // Complexity: (O(n log n)), where n is the number of inserted values.
            template <typename InputIterator>
            btree_map ( InputIterator first, InputIterator last, const key_compare& comp = key_compare ( ), const allocator_type& alloc = allocator_type ( ) )
                : _root ( NULL ), _size ( 0 ), _comp ( comp ), _alloc ( alloc ), _node_alloc ( alloc ), _internal_node_alloc ( alloc ), _child_alloc ( _child_allocator ( ) ) {
                insert ( first, last );
            }

            // Effects: constructs a btree_map with the same values and ordering as other.
            // Parameters: other is the source container.
            // Returns: none.
            // Throws: allocation, value construction or comparison may throw.
            // Invalidation: none outside the object being constructed.
            // Complexity: (O(n log n)), where n is other.size().
            btree_map ( const btree_map& other )
                : _root ( NULL ), _size ( 0 ), _comp ( other._comp ), _alloc ( other._alloc ), _node_alloc ( other._node_alloc ), _internal_node_alloc ( other._internal_node_alloc ), _child_alloc ( _child_allocator ( ) ) {
                _copy_from ( other );
            }

            // Effects: destroys all values and releases all nodes.
            // Parameters: none.
            // Returns: none.
            // Throws: nothing, assuming value destructors do not throw.
            // Invalidation: invalidates all iterators, references and pointers.
            // Complexity: (O(n)), where n is size().
            ~btree_map ( ) {
                clear ( );
            }

            // Effects: replaces the current contents with a copy of other.
            // Parameters: other is the source container.
            // Returns: *this.
            // Throws: allocation, value construction or comparison may throw.
            // Invalidation: invalidates all iterators, references and pointers to this container.
            // Complexity: (O(n log n)), where n is other.size().
            btree_map& operator= ( const btree_map& other ) {
                if ( this == &other )
                    return ( *this );
                clear ( );
                _comp = other._comp;
                _alloc = other._alloc;
                _node_alloc = other._node_alloc;
                _internal_node_alloc = other._internal_node_alloc;
                _copy_from ( other );
                return ( *this );
            }

            // Effects: obtains an iterator to the first value in key order.
            // Parameters: none.
            // Returns: begin iterator, or end() if the container is empty.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(log n)).
            iterator begin ( ) {
                _search_result result;

                result = _minimum_position ( _root );
                if ( result.found == false )
                    return ( end ( ) );
                return ( iterator ( this, result.node, result.index ) );
            }

            // Effects: obtains a const iterator to the first value in key order.
            // Parameters: none.
            // Returns: const begin iterator, or end() if the container is empty.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(log n)).
            const_iterator begin ( ) const {
                _search_result result;

                result = _minimum_position ( _root );
                if ( result.found == false )
                    return ( end ( ) );
                return ( const_iterator ( this, result.node, result.index ) );
            }

            // Effects: obtains the past-the-end iterator.
            // Parameters: none.
            // Returns: end iterator.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(1)).
            iterator end ( ) {
                return ( iterator ( this, NULL, 0 ) );
            }

            // Effects: obtains the const past-the-end iterator.
            // Parameters: none.
            // Returns: const end iterator.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(1)).
            const_iterator end ( ) const {
                return ( const_iterator ( this, NULL, 0 ) );
            }

            // Effects: obtains a reverse iterator to the greatest key.
            // Parameters: none.
            // Returns: reverse begin iterator.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(1)).
            reverse_iterator rbegin ( ) {
                return ( reverse_iterator ( end ( ) ) );
            }

            // Effects: obtains a const reverse iterator to the greatest key.
            // Parameters: none.
            // Returns: const reverse begin iterator.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(1)).
            const_reverse_iterator rbegin ( ) const {
                return ( const_reverse_iterator ( end ( ) ) );
            }

            // Effects: obtains the reverse past-the-end iterator.
            // Parameters: none.
            // Returns: reverse end iterator.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(log n)) in this implementation.
            reverse_iterator rend ( ) {
                return ( reverse_iterator ( begin ( ) ) );
            }

            // Effects: obtains the const reverse past-the-end iterator.
            // Parameters: none.
            // Returns: const reverse end iterator.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(log n)) in this implementation.
            const_reverse_iterator rend ( ) const {
                return ( const_reverse_iterator ( begin ( ) ) );
            }

            // Effects: tests whether the container is empty.
            // Parameters: none.
            // Returns: true if size() == 0.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(1)).
            bool empty ( ) const {
                return ( _size == 0 );
            }

            // Effects: returns the number of stored values.
            // Parameters: none.
            // Returns: current element count.
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(1)).
            size_type size ( ) const {
                return ( _size );
            }

            // Effects: returns the largest theoretical element count.
            // Parameters: none.
            // Returns: allocator max_size().
            // Throws: none.
            // Invalidation: none.
            // Complexity: (O(1)).
            size_type max_size ( ) const {
                return ( _alloc.max_size ( ) );
            }

            // Effects: returns a copy of the allocator associated with the container.
            // Parameters: none.
            // Returns: allocator_type.
            // Throws: whatever copying allocator_type throws.
            // Invalidation: none.
            // Complexity: (O(1)).
            allocator_type get_allocator ( ) const {
                return ( _alloc );
            }

            // Effects: returns the mapped value for key, inserting a default value if absent.
            // Parameters: key is the key to find or insert.
            // Returns: mutable reference to the mapped value.
            // Throws: allocation, value construction or comparison may throw.
            // Invalidation: insertion may invalidate all iterators, references and pointers.
            // Complexity: (O(log n)).
            mapped_type& operator[] ( const key_type& key ) {
                ft::pair<iterator, bool> result;

                result = insert ( value_type ( key, mapped_type ( ) ) );
                return ( result.first->second );
            }

            // Effects: returns the mapped value for key.
            // Parameters: key is the key to find.
            // Returns: mutable reference to the mapped value.
            // Throws: ft::out_of_range if key is absent; comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            mapped_type& at ( const key_type& key ) {
                iterator found;

                found = find ( key );
                if ( found == end ( ) )
                    throw ft::out_of_range ( "btree_map::at" );
                return ( found->second );
            }

            // Effects: returns the mapped value for key.
            // Parameters: key is the key to find.
            // Returns: const reference to the mapped value.
            // Throws: ft::out_of_range if key is absent; comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            const mapped_type& at ( const key_type& key ) const {
                const_iterator found;

                found = find ( key );
                if ( found == end ( ) )
                    throw ft::out_of_range ( "btree_map::at" );
                return ( found->second );
            }

            // Effects: inserts value if no equivalent key is already present.
            // Parameters: value is the key/value pair to insert.
            // Returns: pair(iterator, bool); bool is true only when insertion happened.
            // Throws: allocation, value construction or comparison may throw.
            // Invalidation: successful insertion may invalidate all iterators, references and pointers.
            // Complexity: (O(log n)).
            ft::pair<iterator, bool> insert ( const value_type& value ) {
                _node_base* new_root;
                _search_result existing;
                iterator found;
                _node_base** root_children;

                existing = _search ( value.first );
                if ( existing.found == true )
                    return ( ft::make_pair ( iterator ( this, existing.node, existing.index ), false ) );
                if ( _root == NULL )
                    _root = _create_node ( true );
                if ( _root->_count == _max_values ) {
                    new_root = _create_node ( false );
                    root_children = _children ( new_root );
                    root_children[0] = _root;
                    _root->_parent = new_root;
                    _root = new_root;
                    _split_child ( _root, 0 );
                }
                _insert_non_full ( _root, value );
                ++_size;
                found = find ( value.first );
                return ( ft::make_pair ( found, true ) );
            }

            // Effects: inserts value if no equivalent key is present; position is accepted as a hint.
            // Parameters: position is the insertion hint, value is the pair to insert.
            // Returns: iterator to the inserted value or to the existing equivalent key.
            // Throws: allocation, value construction or comparison may throw.
            // Invalidation: successful insertion may invalidate all iterators, references and pointers.
            // Complexity: (O(log n)); the hint is not exploited in this implementation.
            iterator insert ( iterator position, const value_type& value ) {
                ( void ) position;
                return ( insert ( value ).first );
            }

            // Effects: inserts each value in [first, last).
            // Parameters: first and last delimit the input range.
            // Returns: none.
            // Throws: allocation, value construction, iterator operations or comparison may throw.
            // Invalidation: any successful insertion may invalidate all iterators, references and pointers.
            // Complexity: (O(m log n)), where m is the range size.
            template <typename InputIterator>
            void insert ( InputIterator first, InputIterator last ) {
                while ( first != last ) {
                    insert ( *first );
                    ++first;
                }
            }

            // Effects: removes the value with key if it exists.
            // Parameters: key is the key to erase.
            // Returns: 1 if a value was erased, otherwise 0.
            // Throws: allocation, value construction or comparison may throw, because erase rebuilds.
            // Invalidation: erasing invalidates all iterators, references and pointers.
            // Complexity: (O(n log n)).
            size_type erase ( const key_type& key ) {
                btree_map tmp ( _comp, _alloc );
                iterator it;
                size_type removed;

                removed = 0;
                it = begin ( );
                while ( it != end ( ) ) {
                    if ( _key_equal ( it->first, key ) == true )
                        removed = 1;
                    else
                        tmp.insert ( *it );
                    ++it;
                }
                if ( removed == 1 )
                    swap ( tmp );
                return ( removed );
            }

            // Effects: removes the value denoted by position.
            // Parameters: position is an iterator into this container.
            // Returns: none.
            // Throws: allocation, value construction or comparison may throw, because erase rebuilds.
            // Invalidation: erasing invalidates all iterators, references and pointers.
            // Complexity: (O(n log n)).
            void erase ( iterator position ) {
                if ( position != end ( ) )
                    erase ( position->first );
            }

            // Effects: removes all values in [first, last).
            // Parameters: first and last delimit the erased range.
            // Returns: none.
            // Throws: allocation, value construction or comparison may throw, because erase rebuilds.
            // Invalidation: erasing invalidates all iterators, references and pointers.
            // Complexity: (O(m * n log n)), because this simple version erases one key at a time.
            void erase ( iterator first, iterator last ) {
                while ( first != last ) {
                    key_type key ( first->first );
                    ++first;
                    erase ( key );
                }
            }

            // Effects: removes all values from the container.
            // Parameters: none.
            // Returns: none.
            // Throws: nothing, assuming value destructors do not throw.
            // Invalidation: invalidates all iterators, references and pointers.
            // Complexity: (O(n)), where n is size().
            void clear ( ) {
                _destroy_subtree ( _root );
                _root = NULL;
                _size = 0;
            }

            // Effects: exchanges the contents and policy objects with other.
            // Parameters: other is the container to exchange with.
            // Returns: none.
            // Throws: copying comparator or allocator objects may throw.
            // Invalidation: iterators/references/pointers now belong to the container owning their nodes.
            // Complexity: (O(1)).
            void swap ( btree_map& other ) {
                _node_base* tmp_root;
                size_type tmp_size;
                key_compare tmp_comp ( _comp );
                allocator_type tmp_alloc ( _alloc );
                _node_allocator tmp_node_alloc ( _node_alloc );
                _internal_node_allocator tmp_internal_node_alloc ( _internal_node_alloc );

                tmp_root = _root;
                tmp_size = _size;
                _root = other._root;
                _size = other._size;
                _comp = other._comp;
                _alloc = other._alloc;
                _node_alloc = other._node_alloc;
                _internal_node_alloc = other._internal_node_alloc;
                other._root = tmp_root;
                other._size = tmp_size;
                other._comp = tmp_comp;
                other._alloc = tmp_alloc;
                other._node_alloc = tmp_node_alloc;
                other._internal_node_alloc = tmp_internal_node_alloc;
            }

            // Effects: searches for key.
            // Parameters: key is the key to find.
            // Returns: iterator to the matching value, or end() if none exists.
            // Throws: comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            iterator find ( const key_type& key ) {
                _search_result result;

                result = _search ( key );
                if ( result.found == false )
                    return ( end ( ) );
                return ( iterator ( this, result.node, result.index ) );
            }

            // Effects: searches for key.
            // Parameters: key is the key to find.
            // Returns: const_iterator to the matching value, or end() if none exists.
            // Throws: comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            const_iterator find ( const key_type& key ) const {
                _search_result result;

                result = _search ( key );
                if ( result.found == false )
                    return ( end ( ) );
                return ( const_iterator ( this, result.node, result.index ) );
            }

            // Effects: counts values equivalent to key.
            // Parameters: key is the key to count.
            // Returns: 1 if key exists, otherwise 0.
            // Throws: comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            size_type count ( const key_type& key ) const {
                if ( find ( key ) == end ( ) )
                    return ( 0 );
                return ( 1 );
            }

            // Effects: finds the first value whose key is not ordered before key.
            // Parameters: key is the search key.
            // Returns: iterator to the lower bound, or end() if no such value exists.
            // Throws: comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            iterator lower_bound ( const key_type& key ) {
                _search_result result;

                result = _lower_bound_position ( key );
                if ( result.found == false )
                    return ( end ( ) );
                return ( iterator ( this, result.node, result.index ) );
            }

            // Effects: finds the first value whose key is not ordered before key.
            // Parameters: key is the search key.
            // Returns: const_iterator to the lower bound, or end() if no such value exists.
            // Throws: comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            const_iterator lower_bound ( const key_type& key ) const {
                _search_result result;

                result = _lower_bound_position ( key );
                if ( result.found == false )
                    return ( end ( ) );
                return ( const_iterator ( this, result.node, result.index ) );
            }

            // Effects: finds the first value whose key is ordered after key.
            // Parameters: key is the search key.
            // Returns: iterator to the upper bound, or end() if no such value exists.
            // Throws: comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            iterator upper_bound ( const key_type& key ) {
                _search_result result;

                result = _upper_bound_position ( key );
                if ( result.found == false )
                    return ( end ( ) );
                return ( iterator ( this, result.node, result.index ) );
            }

            // Effects: finds the first value whose key is ordered after key.
            // Parameters: key is the search key.
            // Returns: const_iterator to the upper bound, or end() if no such value exists.
            // Throws: comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            const_iterator upper_bound ( const key_type& key ) const {
                _search_result result;

                result = _upper_bound_position ( key );
                if ( result.found == false )
                    return ( end ( ) );
                return ( const_iterator ( this, result.node, result.index ) );
            }

            // Effects: obtains the half-open range of values equivalent to key.
            // Parameters: key is the search key.
            // Returns: pair(lower_bound(key), upper_bound(key)).
            // Throws: comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            ft::pair<iterator, iterator> equal_range ( const key_type& key ) {
                return ( ft::make_pair ( lower_bound ( key ), upper_bound ( key ) ) );
            }

            // Effects: obtains the half-open range of values equivalent to key.
            // Parameters: key is the search key.
            // Returns: pair(lower_bound(key), upper_bound(key)).
            // Throws: comparison may throw.
            // Invalidation: none.
            // Complexity: (O(log n)).
            ft::pair<const_iterator, const_iterator> equal_range ( const key_type& key ) const {
                return ( ft::make_pair ( lower_bound ( key ), upper_bound ( key ) ) );
            }

            // Effects: returns the comparison object used to order keys.
            // Parameters: none.
            // Returns: key_compare.
            // Throws: whatever copying key_compare throws.
            // Invalidation: none.
            // Complexity: (O(1)).
            key_compare key_comp ( ) const {
                return ( _comp );
            }

            // Effects: returns a comparison object for value_type.
            // Parameters: none.
            // Returns: value_compare.
            // Throws: whatever copying key_compare throws.
            // Invalidation: none.
            // Complexity: (O(1)).
            value_compare value_comp ( ) const {
                return ( value_compare ( _comp ) );
            }
    };

    // Effects: exchanges the contents of lhs and rhs.
    // Parameters: lhs and rhs are the containers to exchange.
    // Returns: none.
    // Throws: same as btree_map::swap.
    // Invalidation: same as btree_map::swap.
    // Complexity: (O(1)).
    template <typename Key, typename T, typename Compare, typename Alloc>
    void swap ( ft::btree_map<Key, T, Compare, Alloc>& lhs, ft::btree_map<Key, T, Compare, Alloc>& rhs ) {
        lhs.swap ( rhs );
    }
}

#endif
