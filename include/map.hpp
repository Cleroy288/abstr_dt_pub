#ifndef MAP_HPP
# define MAP_HPP

# include <memory>
# include "less.hpp"
# include "pair.hpp"
# include "rb_tree.hpp"

namespace ft {

    template <
        typename Key,
        typename T,
        typename Compare = ft::less<Key>,
        typename Alloc = std::allocator<ft::pair<const Key, T> >
    >
    class map {
        public:

            typedef Key key_type;
            typedef T mapped_type;
            typedef ft::pair<const Key, T> value_type;
            typedef Compare key_compare;

            class value_compare {
                friend class map;

                protected:
                    key_compare comp;
                    value_compare ( key_compare compare ) : comp ( compare ) {
                    }

                public:
                    typedef value_type first_argument_type;
                    typedef value_type second_argument_type;
                    typedef bool result_type;

                    bool operator() ( const value_type& lhs, const value_type& rhs ) const {
                        return ( comp ( lhs.first, rhs.first ) );
                    }
            };

            typedef Alloc allocator_type;
            typedef typename allocator_type::reference reference;
            typedef typename allocator_type::const_reference const_reference;
            typedef typename allocator_type::pointer pointer;
            typedef typename allocator_type::const_pointer const_pointer;
            typedef typename allocator_type::difference_type difference_type;
            typedef typename allocator_type::size_type size_type;

        private:

            typedef ft::rb_tree<key_type, value_type, ft::select1st<value_type>, key_compare, allocator_type> tree_type;

            tree_type _tree;

        public:

            typedef typename tree_type::iterator iterator;
            typedef typename tree_type::const_iterator const_iterator;
            typedef typename tree_type::reverse_iterator reverse_iterator;
            typedef typename tree_type::const_reverse_iterator const_reverse_iterator;

            explicit map ( const key_compare& comp = key_compare ( ), const allocator_type& alloc = allocator_type ( ) ) : _tree ( comp, alloc ) {
            }

            template <typename InputIterator>
            map ( InputIterator first, InputIterator last, const key_compare& comp = key_compare ( ), const allocator_type& alloc = allocator_type ( ) ) : _tree ( comp, alloc ) {
                insert ( first, last );
            }

            map ( const map& other ) : _tree ( other._tree ) {
            }

            ~map ( ) {
            }

            map& operator= ( const map& other ) {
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

            mapped_type& operator[] ( const key_type& key ) {
                ft::pair<iterator, bool> insert_result;

                insert_result = insert ( value_type ( key, mapped_type ( ) ) );
                return ( insert_result.first->second );
            }

            ft::pair<iterator, bool> insert ( const value_type& value ) {
                return ( _tree.insert_unique ( value ) );
            }

            iterator insert ( iterator position, const value_type& value ) {
                return ( _tree.insert_unique ( position, value ) );
            }

            template <typename InputIterator>
            void insert ( InputIterator first, InputIterator last ) {
                _tree.insert_unique ( first, last );
            }

            void erase ( iterator position ) {
                _tree.erase ( position );
            }

            size_type erase ( const key_type& key ) {
                return ( _tree.erase_unique ( key ) );
            }

            void erase ( iterator first, iterator last ) {
                _tree.erase ( first, last );
            }

            void swap ( map& other ) {
                _tree.swap ( other._tree );
            }

            void clear ( ) {
                _tree.clear ( );
            }

            key_compare key_comp ( ) const {
                return ( _tree.key_comp ( ) );
            }

            value_compare value_comp ( ) const {
                return ( value_compare ( _tree.key_comp ( ) ) );
            }

            iterator find ( const key_type& key ) {
                return ( _tree.find ( key ) );
            }

            const_iterator find ( const key_type& key ) const {
                return ( _tree.find ( key ) );
            }

            size_type count ( const key_type& key ) const {
                return ( _tree.count_unique ( key ) );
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

    template <typename Key, typename T, typename Compare, typename Alloc>
    bool operator== ( const ft::map<Key, T, Compare, Alloc>& lhs, const ft::map<Key, T, Compare, Alloc>& rhs ) {
        typename ft::map<Key, T, Compare, Alloc>::const_iterator lhs_it;
        typename ft::map<Key, T, Compare, Alloc>::const_iterator rhs_it;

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

    template <typename Key, typename T, typename Compare, typename Alloc>
    bool operator!= ( const ft::map<Key, T, Compare, Alloc>& lhs, const ft::map<Key, T, Compare, Alloc>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename Key, typename T, typename Compare, typename Alloc>
    bool operator< ( const ft::map<Key, T, Compare, Alloc>& lhs, const ft::map<Key, T, Compare, Alloc>& rhs ) {
        typename ft::map<Key, T, Compare, Alloc>::const_iterator lhs_it;
        typename ft::map<Key, T, Compare, Alloc>::const_iterator rhs_it;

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

    template <typename Key, typename T, typename Compare, typename Alloc>
    bool operator<= ( const ft::map<Key, T, Compare, Alloc>& lhs, const ft::map<Key, T, Compare, Alloc>& rhs ) {
        return ( !( rhs < lhs ) );
    }

    template <typename Key, typename T, typename Compare, typename Alloc>
    bool operator> ( const ft::map<Key, T, Compare, Alloc>& lhs, const ft::map<Key, T, Compare, Alloc>& rhs ) {
        return ( rhs < lhs );
    }

    template <typename Key, typename T, typename Compare, typename Alloc>
    bool operator>= ( const ft::map<Key, T, Compare, Alloc>& lhs, const ft::map<Key, T, Compare, Alloc>& rhs ) {
        return ( !( lhs < rhs ) );
    }

    template <typename Key, typename T, typename Compare, typename Alloc>
    void swap ( ft::map<Key, T, Compare, Alloc>& lhs, ft::map<Key, T, Compare, Alloc>& rhs ) {
        lhs.swap ( rhs );
    }
}

# include "multimap.hpp"

#endif
