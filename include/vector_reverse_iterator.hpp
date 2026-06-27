#ifndef VECTOR_REVERSE_ITERATOR_HPP
#define VECTOR_REVERSE_ITERATOR_HPP

# include <cstddef>
# include <iterator>

namespace ft {

    template <typename T>
    class vector_reverse_iterator {
        public:

            typedef T value_type;

            typedef std::random_access_iterator_tag iterator_category;

            typedef ::ptrdiff_t difference_type;

            typedef T* pointer;

            typedef T& reference;

        private:

            pointer _current;

        public:

            vector_reverse_iterator ( ) : _current(NULL) {
            }

            explicit vector_reverse_iterator ( pointer current ) : _current(current) {
            }

            template <typename U>
            vector_reverse_iterator ( const vector_reverse_iterator<U>& other ) : _current(other.base ( )) {
            }

            pointer base ( ) const {
                return (_current);
            }

            reference operator* ( ) const {
                pointer tmp;

                tmp = _current;
                --tmp;
                return (*tmp);
            }

            pointer operator-> ( ) const {
                return (&(operator* ( )));
            }

            vector_reverse_iterator& operator++ ( ) {
                --_current;
                return (*this);
            }

            vector_reverse_iterator operator++ ( int ) {
                vector_reverse_iterator tmp ( *this );

                --_current;
                return (tmp);
            }

            vector_reverse_iterator& operator-- ( ) {
                ++_current;
                return (*this);
            }

            vector_reverse_iterator operator-- ( int ) {
                vector_reverse_iterator tmp ( *this );

                ++_current;
                return (tmp);
            }

            vector_reverse_iterator operator+ ( difference_type n ) const {
                return (vector_reverse_iterator ( _current - n ));
            }

            vector_reverse_iterator& operator+= ( difference_type n ) {
                _current -= n;
                return (*this);
            }

            vector_reverse_iterator operator- ( difference_type n ) const {
                return (vector_reverse_iterator ( _current + n ));
            }

            vector_reverse_iterator& operator-= ( difference_type n ) {
                _current += n;
                return (*this);
            }

            reference operator[] ( difference_type n ) const {
                return (*(*this + n));
            }
    };

    template <typename T>
    vector_reverse_iterator<T> operator+ ( typename vector_reverse_iterator<T>::difference_type n, const vector_reverse_iterator<T>& it ) {
        return (it + n);
    }

    template <typename T, typename U>
    bool operator== ( const vector_reverse_iterator<T>& lhs, const vector_reverse_iterator<U>& rhs ) {
        return (lhs.base ( ) == rhs.base ( ));
    }

    template <typename T, typename U>
    bool operator!= ( const vector_reverse_iterator<T>& lhs, const vector_reverse_iterator<U>& rhs ) {
        return (lhs.base ( ) != rhs.base ( ));
    }

    template <typename T, typename U>
    bool operator< ( const vector_reverse_iterator<T>& lhs, const vector_reverse_iterator<U>& rhs ) {
        return (lhs.base ( ) > rhs.base ( ));
    }

    template <typename T, typename U>
    bool operator<= ( const vector_reverse_iterator<T>& lhs, const vector_reverse_iterator<U>& rhs ) {
        return (lhs.base ( ) >= rhs.base ( ));
    }

    template <typename T, typename U>
    bool operator> ( const vector_reverse_iterator<T>& lhs, const vector_reverse_iterator<U>& rhs ) {
        return (lhs.base ( ) < rhs.base ( ));
    }

    template <typename T, typename U>
    bool operator>= ( const vector_reverse_iterator<T>& lhs, const vector_reverse_iterator<U>& rhs ) {
        return (lhs.base ( ) <= rhs.base ( ));
    }

    template <typename T, typename U>
    typename vector_reverse_iterator<T>::difference_type operator- ( const vector_reverse_iterator<T>& lhs, const vector_reverse_iterator<U>& rhs ) {
        return (rhs.base ( ) - lhs.base ( ));
    }
}

#endif
