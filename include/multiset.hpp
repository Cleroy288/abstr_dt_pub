#ifndef MULTISET_HPP
# define MULTISET_HPP

# include <memory>
# include "less.hpp"
# include "pair.hpp"
# include "rb_tree.hpp"

namespace ft {

    template <
        typename Key,
        typename Compare = ft::less<Key>,
        typename Alloc = std::allocator<Key>
    >
    class multiset {
        public:

            typedef Key key_type;
            typedef Key value_type;
            typedef Compare key_compare;
            typedef Compare value_compare;
            typedef Alloc allocator_type;
            typedef typename allocator_type::reference reference;
            typedef typename allocator_type::const_reference const_reference;
            typedef typename allocator_type::pointer pointer;
            typedef typename allocator_type::const_pointer const_pointer;
            typedef typename allocator_type::difference_type difference_type;
            typedef typename allocator_type::size_type size_type;

        private:

            typedef ft::rb_tree<key_type, value_type, ft::identity<value_type>, key_compare, allocator_type> tree_type;

            tree_type _tree;

        public:

            typedef typename tree_type::iterator iterator;
            typedef typename tree_type::const_iterator const_iterator;
            typedef typename tree_type::reverse_iterator reverse_iterator;
            typedef typename tree_type::const_reverse_iterator const_reverse_iterator;

            explicit multiset ( const key_compare& comp = key_compare ( ), const allocator_type& alloc = allocator_type ( ) ) : _tree ( comp, alloc ) {
            }

            template <typename InputIterator>
            multiset ( InputIterator first, InputIterator last, const key_compare& comp = key_compare ( ), const allocator_type& alloc = allocator_type ( ) ) : _tree ( comp, alloc ) {
                insert ( first, last );
            }

            multiset ( const multiset& other ) : _tree ( other._tree ) {
            }

            ~multiset ( ) {
            }

            multiset& operator= ( const multiset& other ) {
                if ( this == &other )
                    return ( *this );
                _tree = other._tree;
                return ( *this );
            }

            iterator begin ( ) {
                return ( _tree.begin ( ) );
            }

            const_iterator begin ( ) const {
                return ( _tree.begin ( ) );
            }

            iterator end ( ) {
                return ( _tree.end ( ) );
            }

            const_iterator end ( ) const {
                return ( _tree.end ( ) );
            }

            reverse_iterator rbegin ( ) {
                return ( _tree.rbegin ( ) );
            }

            const_reverse_iterator rbegin ( ) const {
                return ( _tree.rbegin ( ) );
            }

            reverse_iterator rend ( ) {
                return ( _tree.rend ( ) );
            }

            const_reverse_iterator rend ( ) const {
                return ( _tree.rend ( ) );
            }

            bool empty ( ) const {
                return ( _tree.empty ( ) );
            }

            size_type size ( ) const {
                return ( _tree.size ( ) );
            }

            size_type max_size ( ) const {
                return ( _tree.max_size ( ) );
            }

            iterator insert ( const value_type& value ) {
                return ( _tree.insert_equal ( value ) );
            }

            iterator insert ( iterator position, const value_type& value ) {
                return ( _tree.insert_equal ( position, value ) );
            }

            template <typename InputIterator>
            void insert ( InputIterator first, InputIterator last ) {
                _tree.insert_equal ( first, last );
            }

            void erase ( iterator position ) {
                _tree.erase ( position );
            }

            size_type erase ( const key_type& key ) {
                return ( _tree.erase_equal ( key ) );
            }

            void erase ( iterator first, iterator last ) {
                _tree.erase ( first, last );
            }

            void swap ( multiset& other ) {
                _tree.swap ( other._tree );
            }

            void clear ( ) {
                _tree.clear ( );
            }

            key_compare key_comp ( ) const {
                return ( _tree.key_comp ( ) );
            }

            value_compare value_comp ( ) const {
                return ( _tree.key_comp ( ) );
            }

            iterator find ( const key_type& key ) {
                return ( _tree.find ( key ) );
            }

            const_iterator find ( const key_type& key ) const {
                return ( _tree.find ( key ) );
            }

            size_type count ( const key_type& key ) const {
                return ( _tree.count_equal ( key ) );
            }

            iterator lower_bound ( const key_type& key ) {
                return ( _tree.lower_bound ( key ) );
            }

            const_iterator lower_bound ( const key_type& key ) const {
                return ( _tree.lower_bound ( key ) );
            }

            iterator upper_bound ( const key_type& key ) {
                return ( _tree.upper_bound ( key ) );
            }

            const_iterator upper_bound ( const key_type& key ) const {
                return ( _tree.upper_bound ( key ) );
            }

            ft::pair<iterator, iterator> equal_range ( const key_type& key ) {
                return ( _tree.equal_range ( key ) );
            }

            ft::pair<const_iterator, const_iterator> equal_range ( const key_type& key ) const {
                return ( _tree.equal_range ( key ) );
            }

            allocator_type get_allocator ( ) const {
                return ( _tree.get_allocator ( ) );
            }
    };

    template <typename Key, typename Compare, typename Alloc>
    bool operator== ( const ft::multiset<Key, Compare, Alloc>& lhs, const ft::multiset<Key, Compare, Alloc>& rhs ) {
        typename ft::multiset<Key, Compare, Alloc>::const_iterator lhs_it;
        typename ft::multiset<Key, Compare, Alloc>::const_iterator rhs_it;

        if ( lhs.size ( ) != rhs.size ( ) )
            return ( false );
        lhs_it = lhs.begin ( );
        rhs_it = rhs.begin ( );
        while ( lhs_it != lhs.end ( ) ) {
            if ( *lhs_it != *rhs_it )
                return ( false );
            ++lhs_it;
            ++rhs_it;
        }
        return ( true );
    }

    template <typename Key, typename Compare, typename Alloc>
    bool operator!= ( const ft::multiset<Key, Compare, Alloc>& lhs, const ft::multiset<Key, Compare, Alloc>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename Key, typename Compare, typename Alloc>
    bool operator< ( const ft::multiset<Key, Compare, Alloc>& lhs, const ft::multiset<Key, Compare, Alloc>& rhs ) {
        typename ft::multiset<Key, Compare, Alloc>::const_iterator lhs_it;
        typename ft::multiset<Key, Compare, Alloc>::const_iterator rhs_it;

        lhs_it = lhs.begin ( );
        rhs_it = rhs.begin ( );
        while ( lhs_it != lhs.end ( ) && rhs_it != rhs.end ( ) ) {
            if ( *lhs_it < *rhs_it )
                return ( true );
            if ( *rhs_it < *lhs_it )
                return ( false );
            ++lhs_it;
            ++rhs_it;
        }
        return ( lhs_it == lhs.end ( ) && rhs_it != rhs.end ( ) );
    }

    template <typename Key, typename Compare, typename Alloc>
    bool operator<= ( const ft::multiset<Key, Compare, Alloc>& lhs, const ft::multiset<Key, Compare, Alloc>& rhs ) {
        return ( !( rhs < lhs ) );
    }

    template <typename Key, typename Compare, typename Alloc>
    bool operator> ( const ft::multiset<Key, Compare, Alloc>& lhs, const ft::multiset<Key, Compare, Alloc>& rhs ) {
        return ( rhs < lhs );
    }

    template <typename Key, typename Compare, typename Alloc>
    bool operator>= ( const ft::multiset<Key, Compare, Alloc>& lhs, const ft::multiset<Key, Compare, Alloc>& rhs ) {
        return ( !( lhs < rhs ) );
    }

    template <typename Key, typename Compare, typename Alloc>
    void swap ( ft::multiset<Key, Compare, Alloc>& lhs, ft::multiset<Key, Compare, Alloc>& rhs ) {
        lhs.swap ( rhs );
    }
}

#endif
