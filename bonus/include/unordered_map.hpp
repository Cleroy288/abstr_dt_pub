#ifndef UNORDERED_MAP_HPP
# define UNORDERED_MAP_HPP

# include <memory>
# include "../../include/exception.hpp"
# include "hash.hpp"
# include "hash_table.hpp"
# include "../../include/pair.hpp"

namespace ft {

    template <
        typename Key,
        typename T,
        typename Hash = ft::hash<Key>,
        typename Pred = ft::equal_to<Key>,
        typename Alloc = std::allocator<ft::pair<const Key, T> >
    >
    class unordered_map {
        public:
            typedef Key key_type;
            typedef T mapped_type;
            typedef ft::pair<const Key, T> value_type;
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

            typedef ft::hash_table<
                key_type,
                value_type,
                ft::hash_select1st<value_type>,
                hasher,
                key_equal,
                allocator_type
            > table_type;

            table_type _table;

        public:
            typedef typename table_type::iterator iterator;
            typedef typename table_type::const_iterator const_iterator;
            typedef typename table_type::local_iterator local_iterator;
            typedef typename table_type::const_local_iterator const_local_iterator;

            explicit unordered_map (
                size_type bucket_count = 11,
                const hasher& hash = hasher ( ),
                const key_equal& equal = key_equal ( ),
                const allocator_type& alloc = allocator_type ( )
            ) : _table ( bucket_count, hash, equal, alloc ) {
            }

            template <typename InputIterator>
            unordered_map (
                InputIterator first,
                InputIterator last,
                size_type bucket_count = 11,
                const hasher& hash = hasher ( ),
                const key_equal& equal = key_equal ( ),
                const allocator_type& alloc = allocator_type ( )
            ) : _table ( bucket_count, hash, equal, alloc ) {
                insert ( first, last );
            }

            unordered_map ( const unordered_map& other ) : _table ( other._table ) {
            }

            ~unordered_map ( ) {
            }

            unordered_map& operator= ( const unordered_map& other ) {
                if ( this == &other )
                    return ( *this );
                _table = other._table;
                return ( *this );
            }

            iterator begin ( ) {
                return ( _table.begin ( ) );
            }

            const_iterator begin ( ) const {
                return ( _table.begin ( ) );
            }

            const_iterator cbegin ( ) const {
                return ( _table.cbegin ( ) );
            }

            iterator end ( ) {
                return ( _table.end ( ) );
            }

            const_iterator end ( ) const {
                return ( _table.end ( ) );
            }

            const_iterator cend ( ) const {
                return ( _table.cend ( ) );
            }

            bool empty ( ) const {
                return ( _table.empty ( ) );
            }

            size_type size ( ) const {
                return ( _table.size ( ) );
            }

            size_type max_size ( ) const {
                return ( _table.max_size ( ) );
            }

            allocator_type get_allocator ( ) const {
                return ( _table.get_allocator ( ) );
            }

            mapped_type& at ( const key_type& key ) {
                iterator found;

                found = find ( key );
                if ( found == end ( ) )
                    throw ft::out_of_range ( "unordered_map::at" );
                return ( found->second );
            }

            const mapped_type& at ( const key_type& key ) const {
                const_iterator found;

                found = find ( key );
                if ( found == end ( ) )
                    throw ft::out_of_range ( "unordered_map::at" );
                return ( found->second );
            }

            mapped_type& operator[] ( const key_type& key ) {
                ft::pair<iterator, bool> result;

                result = insert ( value_type ( key, mapped_type ( ) ) );
                return ( result.first->second );
            }

            ft::pair<iterator, bool> insert ( const value_type& value ) {
                return ( _table.insert_unique ( value ) );
            }

            iterator insert ( iterator position, const value_type& value ) {
                return ( _table.insert_unique ( position, value ) );
            }

            template <typename InputIterator>
            void insert ( InputIterator first, InputIterator last ) {
                _table.insert_unique ( first, last );
            }

            iterator erase ( iterator position ) {
                return ( _table.erase ( position ) );
            }

            size_type erase ( const key_type& key ) {
                return ( _table.erase_unique ( key ) );
            }

            iterator erase ( iterator first, iterator last ) {
                return ( _table.erase ( first, last ) );
            }

            void clear ( ) {
                _table.clear ( );
            }

            void swap ( unordered_map& other ) {
                _table.swap ( other._table );
            }

            iterator find ( const key_type& key ) {
                return ( _table.find ( key ) );
            }

            const_iterator find ( const key_type& key ) const {
                return ( _table.find ( key ) );
            }

            size_type count ( const key_type& key ) const {
                return ( _table.count_unique ( key ) );
            }

            ft::pair<iterator, iterator> equal_range ( const key_type& key ) {
                return ( _table.equal_range ( key ) );
            }

            ft::pair<const_iterator, const_iterator> equal_range ( const key_type& key ) const {
                return ( _table.equal_range ( key ) );
            }

            local_iterator begin ( size_type bucket_index ) {
                return ( _table.begin ( bucket_index ) );
            }

            const_local_iterator begin ( size_type bucket_index ) const {
                return ( _table.begin ( bucket_index ) );
            }

            const_local_iterator cbegin ( size_type bucket_index ) const {
                return ( _table.cbegin ( bucket_index ) );
            }

            local_iterator end ( size_type bucket_index ) {
                return ( _table.end ( bucket_index ) );
            }

            const_local_iterator end ( size_type bucket_index ) const {
                return ( _table.end ( bucket_index ) );
            }

            const_local_iterator cend ( size_type bucket_index ) const {
                return ( _table.cend ( bucket_index ) );
            }

            size_type bucket_count ( ) const {
                return ( _table.bucket_count ( ) );
            }

            size_type max_bucket_count ( ) const {
                return ( _table.max_bucket_count ( ) );
            }

            size_type bucket_size ( size_type bucket_index ) const {
                return ( _table.bucket_size ( bucket_index ) );
            }

            size_type bucket ( const key_type& key ) const {
                return ( _table.bucket ( key ) );
            }

            float load_factor ( ) const {
                return ( _table.load_factor ( ) );
            }

            float max_load_factor ( ) const {
                return ( _table.max_load_factor ( ) );
            }

            void max_load_factor ( float factor ) {
                _table.max_load_factor ( factor );
            }

            void rehash ( size_type count ) {
                _table.rehash ( count );
            }

            void reserve ( size_type count ) {
                _table.reserve ( count );
            }

            hasher hash_function ( ) const {
                return ( _table.hash_function ( ) );
            }

            key_equal key_eq ( ) const {
                return ( _table.key_eq ( ) );
            }
    };

    template <typename Key, typename T, typename Hash, typename Pred, typename Alloc>
    bool operator== ( const ft::unordered_map<Key, T, Hash, Pred, Alloc>& lhs, const ft::unordered_map<Key, T, Hash, Pred, Alloc>& rhs ) {
        typename ft::unordered_map<Key, T, Hash, Pred, Alloc>::const_iterator it;
        typename ft::unordered_map<Key, T, Hash, Pred, Alloc>::const_iterator found;

        if ( lhs.size ( ) != rhs.size ( ) )
            return ( false );
        it = lhs.begin ( );
        while ( it != lhs.end ( ) ) {
            found = rhs.find ( it->first );
            if ( found == rhs.end ( ) || !( found->second == it->second ) )
                return ( false );
            ++it;
        }
        return ( true );
    }

    template <typename Key, typename T, typename Hash, typename Pred, typename Alloc>
    bool operator!= ( const ft::unordered_map<Key, T, Hash, Pred, Alloc>& lhs, const ft::unordered_map<Key, T, Hash, Pred, Alloc>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename Key, typename T, typename Hash, typename Pred, typename Alloc>
    void swap ( ft::unordered_map<Key, T, Hash, Pred, Alloc>& lhs, ft::unordered_map<Key, T, Hash, Pred, Alloc>& rhs ) {
        lhs.swap ( rhs );
    }
}

# include "unordered_multimap.hpp"

#endif
