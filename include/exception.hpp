#ifndef EXCEPTION_HPP
# define EXCEPTION_HPP

namespace ft {

    class exception {
        public:

            exception ( ) {
            }

            exception ( const exception& other ) {
                (void)other;
            }

            virtual ~exception ( ) throw() {
            }

            exception& operator= ( const exception& other ) {
                (void)other;
                return (*this);
            }

            virtual const char* what ( ) const throw() {
                return ("ft::exception");
            }
    };

    class length_error : public exception {
        private:

            const char* _message;

        public:

            explicit length_error ( const char* message ) : _message(message) {
            }

            virtual const char* what ( ) const throw() {
                return (_message);
            }
    };

    class out_of_range : public exception {
        private:

            const char* _message;

        public:

            explicit out_of_range ( const char* message ) : _message(message) {
            }

            virtual const char* what ( ) const throw() {
                return (_message);
            }
    };
}

#endif
