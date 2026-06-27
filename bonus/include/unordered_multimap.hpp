#ifndef UNORDERED_MULTIMAP_HPP
# define UNORDERED_MULTIMAP_HPP

# include <memory>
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
    class unordered_multimap {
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

            explicit unordered_multimap (
                size_type bucket_count = 11,
                const hasher& hash = hasher ( ),
                const key_equal& equal = key_equal ( ),
                const allocator_type& alloc = allocator_type ( )
            ) : _table ( bucket_count, hash, equal, alloc ) {
            }

            template <typename InputIterator>
            unordered_multimap (
                InputIterator first,
                InputIterator last,
                size_type bucket_count = 11,
                const hasher& hash = hasher ( ),
                const key_equal& equal = key_equal ( ),
                const allocator_type& alloc = allocator_type ( )
            ) : _table ( bucket_count, hash, equal, alloc ) {
                insert ( first, last );
            }

            unordered_multimap ( const unordered_multimap& other ) : _table ( other._table ) {
            }

            ~unordered_multimap ( ) {
            }

            unordered_multimap& operator= ( const unordered_multimap& other ) {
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

            iterator insert ( const value_type& value ) {
                return ( _table.insert_equal ( value ) );
            }

            iterator insert ( iterator position, const value_type& value ) {
                return ( _table.insert_equal ( position, value ) );
            }

            template <typename InputIterator>
            void insert ( InputIterator first, InputIterator last ) {
                _table.insert_equal ( first, last );
            }

            iterator erase ( iterator position ) {
                return ( _table.erase ( position ) );
            }

            size_type erase ( const key_type& key ) {
                return ( _table.erase_equal ( key ) );
            }

            iterator erase ( iterator first, iterator last ) {
                return ( _table.erase ( first, last ) );
            }

            void clear ( ) {
                _table.clear ( );
            }

            void swap ( unordered_multimap& other ) {
                _table.swap ( other._table );
            }

            iterator find ( const key_type& key ) {
                return ( _table.find ( key ) );
            }

            const_iterator find ( const key_type& key ) const {
                return ( _table.find ( key ) );
            }

            size_type count ( const key_type& key ) const {
                return ( _table.count_equal ( key ) );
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

    template <typename ConstIterator, typename ValueType>
    size_t _multimap_count_in_range ( ConstIterator first, ConstIterator last, const ValueType& target ) {
        size_t occurrences;

        occurrences = 0;
        while ( first != last ) {
            if ( first->second == target.second )
                ++occurrences;
            ++first;
        }
        return ( occurrences );
    }

    template <typename Key, typename T, typename Hash, typename Pred, typename Alloc>
    bool operator== ( const ft::unordered_multimap<Key, T, Hash, Pred, Alloc>& lhs, const ft::unordered_multimap<Key, T, Hash, Pred, Alloc>& rhs ) {
        typedef typename ft::unordered_multimap<Key, T, Hash, Pred, Alloc>::const_iterator const_iterator;
        ft::pair<const_iterator, const_iterator> lhs_range;
        ft::pair<const_iterator, const_iterator> rhs_range;
        const_iterator it;

        if ( lhs.size ( ) != rhs.size ( ) )
            return ( false );
        it = lhs.begin ( );
        while ( it != lhs.end ( ) ) {

            lhs_range = lhs.equal_range ( it->first );
            rhs_range = rhs.equal_range ( it->first );
            if ( _multimap_count_in_range ( lhs_range.first, lhs_range.second, *it )
                != _multimap_count_in_range ( rhs_range.first, rhs_range.second, *it ) )
                return ( false );
            ++it;
        }
        return ( true );
    }

    template <typename Key, typename T, typename Hash, typename Pred, typename Alloc>
    bool operator!= ( const ft::unordered_multimap<Key, T, Hash, Pred, Alloc>& lhs, const ft::unordered_multimap<Key, T, Hash, Pred, Alloc>& rhs ) {
        return ( !( lhs == rhs ) );
    }

    template <typename Key, typename T, typename Hash, typename Pred, typename Alloc>
    void swap ( ft::unordered_multimap<Key, T, Hash, Pred, Alloc>& lhs, ft::unordered_multimap<Key, T, Hash, Pred, Alloc>& rhs ) {
        lhs.swap ( rhs );
    }
}

#endif
