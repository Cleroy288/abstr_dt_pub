#ifndef TYPE_TRAITS_HPP
#define TYPE_TRAITS_HPP

namespace ft {

    struct true_type {
    };

    struct false_type {
    };

    template <typename T>
    struct is_integral {
        typedef false_type type;
    };

    template <>
    struct is_integral<bool> {
        typedef true_type type;
    };

    template <>
    struct is_integral<char> {
        typedef true_type type;
    };

    template <>
    struct is_integral<signed char> {
        typedef true_type type;
    };

    template <>
    struct is_integral<unsigned char> {
        typedef true_type type;
    };

    template <>
    struct is_integral<wchar_t> {
        typedef true_type type;
    };

    template <>
    struct is_integral<short> {
        typedef true_type type;
    };

    template <>
    struct is_integral<unsigned short> {
        typedef true_type type;
    };

    template <>
    struct is_integral<int> {
        typedef true_type type;
    };

    template <>
    struct is_integral<unsigned int> {
        typedef true_type type;
    };

    template <>
    struct is_integral<long> {
        typedef true_type type;
    };

    template <>
    struct is_integral<unsigned long> {
        typedef true_type type;
    };
}

#endif
