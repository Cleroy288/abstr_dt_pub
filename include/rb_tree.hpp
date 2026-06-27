#ifndef RB_TREE_HPP
# define RB_TREE_HPP

# include <iterator>
# include "pair.hpp"
# include "reverse_iterator.hpp"

namespace ft {

    template <typename T>
    struct identity {
        const T& operator() ( const T& value ) const {
            return ( value );
        }
    };

    template <typename Pair>
    struct select1st {
        typedef typename Pair::first_type result_type;

        const result_type& operator() ( const Pair& value ) const {
            return ( value.first );
        }
    };

    template <
        typename Key,
        typename Value,
        typename KeyOfValue,
        typename Compare,
        typename Alloc
    >
    class rb_tree {
        public:

            typedef Key key_type;
            typedef Value value_type;
            typedef KeyOfValue key_of_value;
            typedef Compare key_compare;
            typedef Alloc allocator_type;
            typedef typename allocator_type::reference reference;
            typedef typename allocator_type::const_reference const_reference;
            typedef typename allocator_type::pointer pointer;
            typedef typename allocator_type::const_pointer const_pointer;
            typedef typename allocator_type::difference_type difference_type;
            typedef typename allocator_type::size_type size_type;

        private:

            struct _node_base {

                _node_base* _parent;

                _node_base* _left;

                _node_base* _right;

                bool        _is_end;

                bool        _is_red;

                _node_base ( ) : _parent ( NULL ), _left ( NULL ), _right ( NULL ), _is_end ( false ), _is_red ( false ) {
                }
            };

            struct _node : public _node_base {
                value_type _value;

                _node ( const value_type& value ) : _node_base ( ), _value ( value ) {
                }
            };

            typedef typename Alloc::template rebind<_node>::other _node_allocator;

        public:
            class const_iterator;

            class iterator {
                public:
                    typedef std::bidirectional_iterator_tag iterator_category;
                    typedef Value value_type;
                    typedef typename allocator_type::difference_type difference_type;
                    typedef typename allocator_type::pointer pointer;
                    typedef typename allocator_type::reference reference;

                private:

                    _node_base* _ptr;

                    static _node_base* _minimum ( _node_base* node ) {
                        _node_base* current;

                        current = node;
                        while ( current->_left != NULL )
                            current = current->_left;
                        return ( current );
                    }

                    static _node_base* _maximum ( _node_base* node ) {
                        _node_base* current;

                        current = node;
                        while ( current->_right != NULL )
                            current = current->_right;
                        return ( current );
                    }

                    iterator ( _node_base* node ) : _ptr ( node ) {
                    }

                    friend class rb_tree;
                    friend class const_iterator;

                public:
                    iterator ( ) : _ptr ( NULL ) {
                    }

                    reference operator* ( ) const {
                        _node* current_node;

                        current_node = static_cast<_node*>( _ptr );
                        return ( current_node->_value );
                    }

                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    iterator& operator++ ( ) {
                        _node_base* parent;

                        if ( _ptr->_right != NULL ) {

                            _ptr = _minimum ( _ptr->_right );
                            return ( *this );
                        }

                        parent = _ptr->_parent;

                        while ( parent->_is_end == false && _ptr == parent->_right ) {
                            _ptr = parent;
                            parent = parent->_parent;
                        }
                        _ptr = parent;
                        return ( *this );
                    }

                    iterator operator++ ( int ) {
                        iterator tmp ( *this );

                        ++( *this );
                        return ( tmp );
                    }

                    iterator& operator-- ( ) {
                        _node_base* parent;

                        if ( _ptr->_is_end == true ) {

                            _ptr = _ptr->_right;
                            return ( *this );
                        }

                        if ( _ptr->_left != NULL ) {

                            _ptr = _maximum ( _ptr->_left );
                            return ( *this );
                        }

                        parent = _ptr->_parent;

                        while ( parent->_is_end == false && _ptr == parent->_left ) {
                            _ptr = parent;
                            parent = parent->_parent;
                        }
                        _ptr = parent;
                        return ( *this );
                    }

                    iterator operator-- ( int ) {
                        iterator tmp ( *this );

                        --( *this );
                        return ( tmp );
                    }

                    bool operator== ( const iterator& other ) const {
                        return ( _ptr == other._ptr );
                    }

                    bool operator!= ( const iterator& other ) const {
                        return ( _ptr != other._ptr );
                    }

            };

            class const_iterator {
                public:
                    typedef std::bidirectional_iterator_tag iterator_category;
                    typedef Value value_type;
                    typedef typename allocator_type::difference_type difference_type;
                    typedef typename allocator_type::const_pointer pointer;
                    typedef typename allocator_type::const_reference reference;

                private:
                    _node_base* _ptr;

                    static _node_base* _minimum ( _node_base* node ) {
                        _node_base* current;

                        current = node;
                        while ( current->_left != NULL )
                            current = current->_left;
                        return ( current );
                    }

                    static _node_base* _maximum ( _node_base* node ) {
                        _node_base* current;

                        current = node;
                        while ( current->_right != NULL )
                            current = current->_right;
                        return ( current );
                    }

                    const_iterator ( _node_base* node ) : _ptr ( node ) {
                    }

                    friend class rb_tree;

                public:
                    const_iterator ( ) : _ptr ( NULL ) {
                    }

                    const_iterator ( const iterator& other ) : _ptr ( other._ptr ) {
                    }

                    reference operator* ( ) const {
                        _node* current_node;

                        current_node = static_cast<_node*>( _ptr );
                        return ( current_node->_value );
                    }

                    pointer operator-> ( ) const {
                        return ( &( operator* ( ) ) );
                    }

                    const_iterator& operator++ ( ) {
                        _node_base* parent;

                        if ( _ptr->_right != NULL ) {

                            _ptr = _minimum ( _ptr->_right );
                            return ( *this );
                        }
                        parent = _ptr->_parent;

                        while ( parent->_is_end == false && _ptr == parent->_right ) {
                            _ptr = parent;
                            parent = parent->_parent;
                        }
                        _ptr = parent;
                        return ( *this );
                    }

                    const_iterator operator++ ( int ) {
                        const_iterator tmp ( *this );

                        ++( *this );
                        return ( tmp );
                    }

                    const_iterator& operator-- ( ) {
                        _node_base* parent;

                        if ( _ptr->_is_end == true ) {

                            _ptr = _ptr->_right;
                            return ( *this );
                        }
                        if ( _ptr->_left != NULL ) {

                            _ptr = _maximum ( _ptr->_left );
                            return ( *this );
                        }
                        parent = _ptr->_parent;

                        while ( parent->_is_end == false && _ptr == parent->_left ) {
                            _ptr = parent;
                            parent = parent->_parent;
                        }
                        _ptr = parent;
                        return ( *this );
                    }

                    const_iterator operator-- ( int ) {
                        const_iterator tmp ( *this );

                        --( *this );
                        return ( tmp );
                    }

                    bool operator== ( const const_iterator& other ) const {
                        return ( _ptr == other._ptr );
                    }

                    bool operator!= ( const const_iterator& other ) const {
                        return ( _ptr != other._ptr );
                    }

                    bool operator== ( const iterator& other ) const {
                        return ( _ptr == other._ptr );
                    }

                    bool operator!= ( const iterator& other ) const {
                        return ( _ptr != other._ptr );
                    }

                    friend bool operator== ( const iterator& lhs, const const_iterator& rhs ) {
                        return ( rhs == lhs );
                    }

                    friend bool operator!= ( const iterator& lhs, const const_iterator& rhs ) {
                        return ( rhs != lhs );
                    }
            };

            typedef ft::reverse_iterator<iterator> reverse_iterator;
            typedef ft::reverse_iterator<const_iterator> const_reverse_iterator;

        private:

            _node_base      _end;

            size_type       _size;

            key_compare     _comp;

            allocator_type  _alloc;

            _node_allocator _node_alloc;

            key_of_value    _key_of_value;

            template <typename U>
            void _swap_value ( U& first, U& second ) {
                U tmp ( first );

                first = second;
                second = tmp;
            }

            void _init_end ( ) {

                _end._parent = NULL;

                _end._left = &_end;

                _end._right = &_end;

                _end._is_end = true;

                _end._is_red = false;
            }

            _node_base* _root ( ) const {
                return ( _end._parent );
            }

            static _node_base* _minimum ( _node_base* node ) {
                _node_base* current;

                current = node;
                while ( current->_left != NULL )
                    current = current->_left;
                return ( current );
            }

            static _node_base* _maximum ( _node_base* node ) {
                _node_base* current;

                current = node;
                while ( current->_right != NULL )
                    current = current->_right;
                return ( current );
            }

            static value_type& _node_value ( _node_base* node ) {
                return ( static_cast<_node*>( node )->_value );
            }

            static const value_type& _node_value ( const _node_base* node ) {
                return ( static_cast<const _node*>( node )->_value );
            }

            const key_type& _node_key ( const _node_base* node ) const {
                return ( _key_of_value ( _node_value ( node ) ) );
            }

            bool _key_equal ( const key_type& lhs, const key_type& rhs ) const {
                bool lhs_is_lower;
                bool rhs_is_lower;

                lhs_is_lower = _comp ( lhs, rhs );
                rhs_is_lower = _comp ( rhs, lhs );
                return ( lhs_is_lower == false && rhs_is_lower == false );
            }

            bool _is_red ( const _node_base* node ) const {
                if ( node == NULL || node->_is_end == true )
                    return ( false );
                return ( node->_is_red == true );
            }

            bool _is_black ( const _node_base* node ) const {
                return ( _is_red ( node ) == false );
            }

            void _set_red ( _node_base* node ) {
                if ( node != NULL && node->_is_end == false )
                    node->_is_red = true;
            }

            void _set_black ( _node_base* node ) {
                if ( node != NULL )
                    node->_is_red = false;
            }

            bool _node_is_left_child ( _node_base* node ) const {
                if ( node == NULL || node->_parent == NULL || node->_parent == &_end )
                    return ( false );
                return ( node == node->_parent->_left );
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

            void _destroy_tree ( _node_base* node ) {
                _node_base* left_child;
                _node_base* right_child;

                if ( node == NULL )
                    return ;

                left_child = node->_left;
                right_child = node->_right;
                _destroy_tree ( left_child );
                _destroy_tree ( right_child );
                _destroy_node ( static_cast<_node*>( node ) );
            }

            _node_base* _clone_tree ( _node_base* source, _node_base* parent ) {
                _node* node;

                if ( source == NULL )
                    return ( NULL );

                node = _create_node ( _node_value ( source ) );
                node->_is_red = source->_is_red;
                node->_parent = parent;
                try {

                    node->_left = _clone_tree ( source->_left, node );
                    node->_right = _clone_tree ( source->_right, node );
                }
                catch (...) {

                    _destroy_tree ( node );
                    throw;
                }
                return ( node );
            }

            void _copy_tree ( const rb_tree& other ) {
                _node_base* new_root;

                new_root = _clone_tree ( other._root ( ), &_end );
                _end._parent = new_root;
                _size = other._size;

                _refresh_end ( );
            }

            void _refresh_end ( ) {
                _node_base* root;

                if ( _end._parent == NULL ) {

                    _end._left = &_end;
                    _end._right = &_end;
                    return ;
                }
                root = _end._parent;

                root->_parent = &_end;

                _end._left = _minimum ( root );
                _end._right = _maximum ( root );
            }

            void _fix_end_after_swap ( ) {
                if ( _end._parent == NULL ) {

                    _end._left = &_end;
                    _end._right = &_end;
                    return ;
                }

                _end._parent->_parent = &_end;
            }

            void _rotate_left ( _node_base* node ) {
                _node_base* right_child;
                _node_base* parent;

                right_child = node->_right;
                parent = node->_parent;

                node->_right = right_child->_left;
                if ( right_child->_left != NULL )
                    right_child->_left->_parent = node;

                right_child->_parent = parent;
                if ( parent == &_end )
                    _end._parent = right_child;
                else if ( node == parent->_left )
                    parent->_left = right_child;
                else
                    parent->_right = right_child;
                right_child->_left = node;
                node->_parent = right_child;
            }

            void _rotate_right ( _node_base* node ) {
                _node_base* left_child;
                _node_base* parent;

                left_child = node->_left;
                parent = node->_parent;

                node->_left = left_child->_right;
                if ( left_child->_right != NULL )
                    left_child->_right->_parent = node;

                left_child->_parent = parent;
                if ( parent == &_end )
                    _end._parent = left_child;
                else if ( node == parent->_left )
                    parent->_left = left_child;
                else
                    parent->_right = left_child;
                left_child->_right = node;
                node->_parent = left_child;
            }

            void _insert_fixup ( _node_base* node ) {
                _node_base* parent;
                _node_base* grandparent;
                _node_base* uncle;

                while ( _is_red ( node->_parent ) == true ) {
                    parent = node->_parent;
                    grandparent = parent->_parent;

                    if ( parent == grandparent->_left ) {
                        uncle = grandparent->_right;

                        if ( _is_red ( uncle ) == true ) {

                            _set_black ( parent );
                            _set_black ( uncle );
                            _set_red ( grandparent );
                            node = grandparent;
                        }
                        else {

                            if ( node == parent->_right ) {

                                node = parent;
                                _rotate_left ( node );
                                parent = node->_parent;
                                grandparent = parent->_parent;
                            }

                            _set_black ( parent );
                            _set_red ( grandparent );
                            _rotate_right ( grandparent );
                        }
                    }
                    else {

                        uncle = grandparent->_left;
                        if ( _is_red ( uncle ) == true ) {

                            _set_black ( parent );
                            _set_black ( uncle );
                            _set_red ( grandparent );
                            node = grandparent;
                        }
                        else {

                            if ( node == parent->_left ) {

                                node = parent;
                                _rotate_right ( node );
                                parent = node->_parent;
                                grandparent = parent->_parent;
                            }

                            _set_black ( parent );
                            _set_red ( grandparent );
                            _rotate_left ( grandparent );
                        }
                    }
                }

                _set_black ( _root ( ) );
            }

            void _transplant ( _node_base* old_node, _node_base* new_node ) {

                if ( old_node->_parent == &_end )
                    _end._parent = new_node;
                else if ( old_node == old_node->_parent->_left )
                    old_node->_parent->_left = new_node;
                else
                    old_node->_parent->_right = new_node;
                if ( new_node != NULL )

                    new_node->_parent = old_node->_parent;
            }

            void _erase_fixup ( _node_base* node, _node_base* parent, bool node_is_left_child ) {
                _node_base* sibling;
                _node_base* sibling_left;
                _node_base* sibling_right;

                while ( node != _root ( ) && _is_black ( node ) == true ) {
                    if ( parent == NULL || parent == &_end )
                        break ;
                    if ( node != NULL )
                        node_is_left_child = ( node == parent->_left );

                    if ( node_is_left_child == true ) {
                        sibling = parent->_right;

                        if ( _is_red ( sibling ) == true ) {

                            _set_black ( sibling );
                            _set_red ( parent );
                            _rotate_left ( parent );
                            sibling = parent->_right;
                        }
                        sibling_left = NULL;
                        sibling_right = NULL;
                        if ( sibling != NULL ) {
                            sibling_left = sibling->_left;
                            sibling_right = sibling->_right;
                        }

                        if ( _is_black ( sibling_left ) == true && _is_black ( sibling_right ) == true ) {

                            _set_red ( sibling );
                            node = parent;
                            parent = node->_parent;
                            node_is_left_child = _node_is_left_child ( node );
                        }
                        else {

                            if ( _is_black ( sibling_right ) == true ) {

                                _set_black ( sibling_left );
                                _set_red ( sibling );
                                _rotate_right ( sibling );
                                sibling = parent->_right;
                                sibling_right = sibling->_right;
                            }

                            sibling->_is_red = parent->_is_red;
                            _set_black ( parent );
                            _set_black ( sibling_right );
                            _rotate_left ( parent );
                            node = _root ( );
                            parent = &_end;
                            node_is_left_child = false;
                        }
                    }
                    else {

                        sibling = parent->_left;
                        if ( _is_red ( sibling ) == true ) {

                            _set_black ( sibling );
                            _set_red ( parent );
                            _rotate_right ( parent );
                            sibling = parent->_left;
                        }
                        sibling_left = NULL;
                        sibling_right = NULL;
                        if ( sibling != NULL ) {
                            sibling_left = sibling->_left;
                            sibling_right = sibling->_right;
                        }

                        if ( _is_black ( sibling_left ) == true && _is_black ( sibling_right ) == true ) {

                            _set_red ( sibling );
                            node = parent;
                            parent = node->_parent;
                            node_is_left_child = _node_is_left_child ( node );
                        }
                        else {

                            if ( _is_black ( sibling_left ) == true ) {

                                _set_black ( sibling_right );
                                _set_red ( sibling );
                                _rotate_left ( sibling );
                                sibling = parent->_left;
                                sibling_left = sibling->_left;
                            }

                            sibling->_is_red = parent->_is_red;
                            _set_black ( parent );
                            _set_black ( sibling_left );
                            _rotate_right ( parent );
                            node = _root ( );
                            parent = &_end;
                            node_is_left_child = false;
                        }
                    }
                }

                _set_black ( node );
            }

            void _erase_node ( _node_base* node ) {
                bool has_left_child;
                bool has_right_child;
                bool removed_node_was_red;
                bool moved_child_is_left_child;
                _node_base* successor;
                _node_base* moved_child;
                _node_base* moved_child_parent;
                _node_base* next_minimum;
                _node_base* next_maximum;
                bool removes_minimum;
                bool removes_maximum;

                has_left_child = ( node->_left != NULL );
                has_right_child = ( node->_right != NULL );
                removes_minimum = ( node == _end._left );
                removes_maximum = ( node == _end._right );
                next_minimum = _end._left;
                next_maximum = _end._right;

                if ( removes_minimum == true ) {
                    if ( node->_right != NULL )
                        next_minimum = _minimum ( node->_right );
                    else
                        next_minimum = node->_parent;
                }
                if ( removes_maximum == true ) {
                    if ( node->_left != NULL )
                        next_maximum = _maximum ( node->_left );
                    else
                        next_maximum = node->_parent;
                }
                removed_node_was_red = node->_is_red;
                moved_child = NULL;
                moved_child_parent = node->_parent;
                moved_child_is_left_child = ( node->_parent != &_end && node == node->_parent->_left );

                if ( has_left_child == false ) {

                    moved_child = node->_right;
                    _transplant ( node, node->_right );
                }

                else if ( has_right_child == false ) {

                    moved_child = node->_left;
                    _transplant ( node, node->_left );
                }
                else {

                    successor = _minimum ( node->_right );
                    removed_node_was_red = successor->_is_red;
                    moved_child = successor->_right;
                    if ( successor->_parent == node ) {

                        moved_child_parent = successor;
                        moved_child_is_left_child = false;
                        if ( moved_child != NULL )
                            moved_child->_parent = successor;
                    }
                    else {

                        moved_child_parent = successor->_parent;
                        moved_child_is_left_child = ( successor == successor->_parent->_left );
                        _transplant ( successor, successor->_right );
                        successor->_right = node->_right;
                        successor->_right->_parent = successor;
                    }

                    _transplant ( node, successor );
                    successor->_left = node->_left;
                    successor->_left->_parent = successor;
                    successor->_is_red = node->_is_red;
                }

                _destroy_node ( static_cast<_node*>( node ) );
                --_size;

                if ( removed_node_was_red == false )

                    _erase_fixup ( moved_child, moved_child_parent, moved_child_is_left_child );


                if ( _size == 0 ) {
                    _end._parent = NULL;
                    _end._left = &_end;
                    _end._right = &_end;
                }
                else {
                    _end._parent->_parent = &_end;
                    if ( removes_minimum == true )
                        _end._left = next_minimum;
                    if ( removes_maximum == true )
                        _end._right = next_maximum;
                }
            }

            void _attach_new_node ( _node_base* parent, _node* new_node ) {
                new_node->_parent = parent;
                if ( parent == &_end )
                    _end._parent = new_node;
                else if ( _comp ( _key_of_value ( new_node->_value ), _node_key ( parent ) ) == true )
                    parent->_left = new_node;
                else
                    parent->_right = new_node;
            }

            iterator _insert_left ( _node_base* parent, const value_type& value ) {
                _node* new_node;
                bool tree_was_empty;

                tree_was_empty = ( parent == &_end );
                new_node = _create_node ( value );
                _set_red ( new_node );
                new_node->_parent = parent;
                if ( tree_was_empty == true ) {
                    _end._parent = new_node;
                    _end._left = new_node;
                    _end._right = new_node;
                }
                else {
                    parent->_left = new_node;

                    if ( parent == _end._left )
                        _end._left = new_node;
                }
                ++_size;
                _insert_fixup ( new_node );
                return ( iterator ( new_node ) );
            }

            iterator _insert_right ( _node_base* parent, const value_type& value ) {
                _node* new_node;
                bool tree_was_empty;

                tree_was_empty = ( parent == &_end );
                new_node = _create_node ( value );
                _set_red ( new_node );
                new_node->_parent = parent;
                if ( tree_was_empty == true ) {
                    _end._parent = new_node;
                    _end._left = new_node;
                    _end._right = new_node;
                }
                else {
                    parent->_right = new_node;

                    if ( parent == _end._right )
                        _end._right = new_node;
                }
                ++_size;
                _insert_fixup ( new_node );
                return ( iterator ( new_node ) );
            }

            _node_base* _find_node ( const key_type& key ) const {
                _node_base* node;

                node = _lower_bound_node ( key );
                if ( node == &_end )
                    return ( NULL );
                if ( _key_equal ( _node_key ( node ), key ) == true )
                    return ( node );
                return ( NULL );
            }

            _node_base* _lower_bound_node ( const key_type& key ) const {
                _node_base* current;
                _node_base* result;

                current = _root ( );
                result = const_cast<_node_base*>( &_end );
                while ( current != NULL ) {

                    if ( _comp ( _node_key ( current ), key ) == false ) {

                        result = current;
                        current = current->_left;
                    }
                    else

                        current = current->_right;
                }
                return ( result );
            }

            _node_base* _upper_bound_node ( const key_type& key ) const {
                _node_base* current;
                _node_base* result;

                current = _root ( );
                result = const_cast<_node_base*>( &_end );
                while ( current != NULL ) {

                    if ( _comp ( key, _node_key ( current ) ) == true ) {

                        result = current;
                        current = current->_left;
                    }
                    else

                        current = current->_right;
                }
                return ( result );
            }

        public:

            explicit rb_tree ( const key_compare& comp = key_compare ( ), const allocator_type& alloc = allocator_type ( ) )
                : _end ( ), _size ( 0 ), _comp ( comp ), _alloc ( alloc ), _node_alloc ( alloc ), _key_of_value ( ) {
                _init_end ( );
            }

            rb_tree ( const rb_tree& other )
                : _end ( ), _size ( 0 ), _comp ( other._comp ), _alloc ( other._alloc ), _node_alloc ( other._node_alloc ), _key_of_value ( other._key_of_value ) {
                _init_end ( );
                _copy_tree ( other );
            }

            ~rb_tree ( ) {
                clear ( );
            }

            rb_tree& operator= ( const rb_tree& other ) {
                if ( this == &other )
                    return ( *this );
                clear ( );
                _comp = other._comp;
                _key_of_value = other._key_of_value;
                _copy_tree ( other );
                return ( *this );
            }

            iterator begin ( ) {
                return ( iterator ( _end._left ) );
            }

            const_iterator begin ( ) const {
                return ( const_iterator ( _end._left ) );
            }

            iterator end ( ) {
                return ( iterator ( &_end ) );
            }

            const_iterator end ( ) const {
                return ( const_iterator ( const_cast<_node_base*>( &_end ) ) );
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
                return ( _node_alloc.max_size ( ) );
            }

            allocator_type get_allocator ( ) const {
                return ( _alloc );
            }

            key_compare key_comp ( ) const {
                return ( _comp );
            }

            ft::pair<iterator, bool> insert_unique ( const value_type& value ) {
                _node_base* current;
                _node_base* parent;
                _node* new_node;
                const key_type* new_key;

                new_key = &( _key_of_value ( value ) );
                current = _root ( );
                parent = &_end;

                while ( current != NULL ) {
                    parent = current;

                    if ( _key_equal ( *new_key, _node_key ( current ) ) == true )

                        return ( ft::make_pair ( iterator ( current ), false ) );
                    if ( _comp ( *new_key, _node_key ( current ) ) == true )
                        current = current->_left;
                    else
                        current = current->_right;
                }

                new_node = _create_node ( value );
                _set_red ( new_node );
                _attach_new_node ( parent, new_node );
                ++_size;

                _insert_fixup ( new_node );
                _refresh_end ( );
                return ( ft::make_pair ( iterator ( new_node ), true ) );
            }

            iterator insert_unique ( iterator position, const value_type& value ) {
                const key_type& key = _key_of_value ( value );
                iterator previous;
                _node_base* hint;
                _node_base* previous_node;

                if ( _size == 0 )
                    return ( insert_unique ( value ).first );

                if ( position == end ( ) ) {
                    hint = _end._right;
                    if ( _key_equal ( key, _node_key ( hint ) ) == true )
                        return ( iterator ( hint ) );
                    if ( _comp ( _node_key ( hint ), key ) == true && hint->_right == NULL )
                        return ( _insert_right ( hint, value ) );
                    return ( insert_unique ( value ).first );
                }
                hint = position._ptr;
                if ( _key_equal ( key, _node_key ( hint ) ) == true )
                    return ( position );

                if ( position == begin ( ) ) {
                    if ( _comp ( key, _node_key ( hint ) ) == true && hint->_left == NULL )
                        return ( _insert_left ( hint, value ) );
                    return ( insert_unique ( value ).first );
                }
                previous = position;
                --previous;
                previous_node = previous._ptr;
                if ( _key_equal ( key, _node_key ( previous_node ) ) == true )
                    return ( previous );

                if ( _comp ( _node_key ( previous_node ), key ) == true && _comp ( key, _node_key ( hint ) ) == true ) {
                    if ( hint->_left == NULL )
                        return ( _insert_left ( hint, value ) );
                    if ( previous_node->_right == NULL )
                        return ( _insert_right ( previous_node, value ) );
                }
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
                _node_base* current;
                _node_base* parent;
                _node* new_node;
                const key_type* new_key;

                new_key = &( _key_of_value ( value ) );
                current = _root ( );
                parent = &_end;

                while ( current != NULL ) {
                    parent = current;

                    if ( _comp ( *new_key, _node_key ( current ) ) == true )
                        current = current->_left;
                    else
                        current = current->_right;
                }

                new_node = _create_node ( value );
                _set_red ( new_node );
                _attach_new_node ( parent, new_node );
                ++_size;
                _insert_fixup ( new_node );
                _refresh_end ( );
                return ( iterator ( new_node ) );
            }

            iterator insert_equal ( iterator position, const value_type& value ) {
                const key_type& key = _key_of_value ( value );
                iterator previous;
                _node_base* hint;
                _node_base* previous_node;

                if ( _size == 0 )
                    return ( insert_equal ( value ) );

                if ( position == end ( ) ) {
                    hint = _end._right;
                    if ( _comp ( key, _node_key ( hint ) ) == false && hint->_right == NULL )
                        return ( _insert_right ( hint, value ) );
                    return ( insert_equal ( value ) );
                }
                hint = position._ptr;

                if ( position == begin ( ) ) {
                    if ( _comp ( _node_key ( hint ), key ) == false && hint->_left == NULL )
                        return ( _insert_left ( hint, value ) );
                    return ( insert_equal ( value ) );
                }
                previous = position;
                --previous;
                previous_node = previous._ptr;

                if ( _comp ( key, _node_key ( previous_node ) ) == false && _comp ( _node_key ( hint ), key ) == false ) {
                    if ( previous_node->_right == NULL )
                        return ( _insert_right ( previous_node, value ) );
                    if ( hint->_left == NULL )
                        return ( _insert_left ( hint, value ) );
                }
                return ( insert_equal ( value ) );
            }

            template <typename InputIterator>
            void insert_equal ( InputIterator first, InputIterator last ) {
                while ( first != last ) {
                    insert_equal ( *first );
                    ++first;
                }
            }

            void erase ( iterator position ) {
                if ( position == end ( ) )
                    return ;
                _erase_node ( position._ptr );
            }

            size_type erase_unique ( const key_type& key ) {
                _node_base* node;

                node = _find_node ( key );
                if ( node == NULL )
                    return ( 0 );
                _erase_node ( node );
                return ( 1 );
            }

            size_type erase_equal ( const key_type& key ) {
                iterator first;
                iterator last;
                iterator current;
                size_type removed_count;

                first = lower_bound ( key );
                last = upper_bound ( key );
                removed_count = 0;
                while ( first != last ) {
                    current = first;
                    ++first;
                    erase ( current );
                    ++removed_count;
                }
                return ( removed_count );
            }

            void erase ( iterator first, iterator last ) {
                iterator current;

                while ( first != last ) {
                    current = first;
                    ++first;
                    erase ( current );
                }
            }

            void swap ( rb_tree& other ) {
                if ( this == &other )
                    return ;

                _swap_value ( _end._parent, other._end._parent );
                _swap_value ( _end._left, other._end._left );
                _swap_value ( _end._right, other._end._right );
                _swap_value ( _size, other._size );
                _swap_value ( _comp, other._comp );
                _swap_value ( _alloc, other._alloc );
                _swap_value ( _node_alloc, other._node_alloc );
                _swap_value ( _key_of_value, other._key_of_value );
                _fix_end_after_swap ( );
                other._fix_end_after_swap ( );
            }

            void clear ( ) {
                _destroy_tree ( _root ( ) );
                _size = 0;
                _init_end ( );
            }

            iterator find ( const key_type& key ) {
                _node_base* node;

                node = _find_node ( key );
                if ( node == NULL )
                    return ( end ( ) );
                return ( iterator ( node ) );
            }

            const_iterator find ( const key_type& key ) const {
                _node_base* node;

                node = _find_node ( key );
                if ( node == NULL )
                    return ( end ( ) );
                return ( const_iterator ( node ) );
            }

            size_type count_unique ( const key_type& key ) const {
                if ( _find_node ( key ) == NULL )
                    return ( 0 );
                return ( 1 );
            }

            size_type count_equal ( const key_type& key ) const {
                const_iterator first;
                const_iterator last;
                size_type result;

                first = lower_bound ( key );
                last = upper_bound ( key );
                result = 0;
                while ( first != last ) {
                    ++result;
                    ++first;
                }
                return ( result );
            }

            iterator lower_bound ( const key_type& key ) {
                return ( iterator ( _lower_bound_node ( key ) ) );
            }

            const_iterator lower_bound ( const key_type& key ) const {
                return ( const_iterator ( _lower_bound_node ( key ) ) );
            }

            iterator upper_bound ( const key_type& key ) {
                return ( iterator ( _upper_bound_node ( key ) ) );
            }

            const_iterator upper_bound ( const key_type& key ) const {
                return ( const_iterator ( _upper_bound_node ( key ) ) );
            }

            ft::pair<iterator, iterator> equal_range ( const key_type& key ) {
                return ( ft::make_pair ( lower_bound ( key ), upper_bound ( key ) ) );
            }

            ft::pair<const_iterator, const_iterator> equal_range ( const key_type& key ) const {
                return ( ft::make_pair ( lower_bound ( key ), upper_bound ( key ) ) );
            }
    };
}

#endif
