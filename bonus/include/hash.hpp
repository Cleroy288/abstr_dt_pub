#ifndef HASH_HPP
# define HASH_HPP

# include <cstddef>
# include <string>

namespace ft {

    template <typename T>
    struct equal_to {
        bool operator() ( const T& lhs, const T& rhs ) const {
            return ( lhs == rhs );
        }
    };

    template <typename T>
    struct hash {
        size_t operator() ( const T& value ) const {
            const unsigned char* bytes;
            size_t result;
            size_t i;

            bytes = reinterpret_cast<const unsigned char*>( &value );

            result = 1469598103934665603UL;
            i = 0;
            while ( i < sizeof( T ) ) {

                result = result ^ bytes[i];
                result = result * 1099511628211UL;
                ++i;
            }
            return ( result );
        }
    };

    template <>
    struct hash<std::string> {
        size_t operator() ( const std::string& value ) const {
            size_t result;
            size_t i;

            result = 1469598103934665603UL;
            i = 0;
            while ( i < value.size ( ) ) {

                result = result ^ static_cast<unsigned char>( value[i] );
                result = result * 1099511628211UL;
                ++i;
            }
            return ( result );
        }
    };
}

#endif
