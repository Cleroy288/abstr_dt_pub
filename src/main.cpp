#ifdef TEST_VECTOR
# include "../tests/vector_test.hpp"
#endif
#ifdef TEST_VECTOR_BOOL
# include "../tests/vector_bool_test.hpp"
#endif
#ifdef TEST_DEQUE
# include "../tests/deque_test.hpp"
#endif
#ifdef TEST_EXCEPTION
# include "../tests/exception_test.hpp"
#endif
#ifdef TEST_PRIORITY_QUEUE
# include "../tests/priority_queue_test.hpp"
#endif
#ifdef TEST_QUEUE
# include "../tests/queue_test.hpp"
#endif
#ifdef TEST_LIST
# include "../tests/list_test.hpp"
#endif
#ifdef TEST_STACK
# include "../tests/stack_test.hpp"
#endif
#ifdef TEST_PAIR
# include "../tests/pair_test.hpp"
#endif
#ifdef TEST_MAP
# include "../tests/map_test.hpp"
#endif
#ifdef TEST_SET
# include "../tests/set_test.hpp"
#endif
#ifdef TEST_MULTIMAP
# include "../tests/multimap_test.hpp"
#endif
#ifdef TEST_MULTISET
# include "../tests/multiset_test.hpp"
#endif
#ifdef TEST_UNORDERED_MAP
# include "../bonus/tests/unordered_map_test.hpp"
#endif
#ifdef TEST_UNORDERED_SET
# include "../bonus/tests/unordered_set_test.hpp"
#endif
#ifdef TEST_UNORDERED_MULTIMAP
# include "../bonus/tests/unordered_multimap_test.hpp"
#endif
#ifdef TEST_UNORDERED_MULTISET
# include "../bonus/tests/unordered_multiset_test.hpp"
#endif
#ifdef TEST_BTREE_MAP
# include "../bonus/tests/btree_map_test.hpp"
#endif

int main ( ) {
#ifdef TEST_VECTOR
    test_vector ( );
#endif
#ifdef TEST_VECTOR_BOOL
    test_vector_bool ( );
#endif
#ifdef TEST_DEQUE
    test_deque ( );
#endif
#ifdef TEST_EXCEPTION
    test_exception ( );
#endif
#ifdef TEST_PRIORITY_QUEUE
    test_priority_queue ( );
#endif
#ifdef TEST_QUEUE
    test_queue ( );
#endif
#ifdef TEST_LIST
    test_list ( );
#endif
#ifdef TEST_STACK
    test_stack ( );
#endif
#ifdef TEST_PAIR
    test_pair ( );
#endif
#ifdef TEST_MAP
    test_map ( );
#endif
#ifdef TEST_SET
    test_set ( );
#endif
#ifdef TEST_MULTIMAP
    test_multimap ( );
#endif
#ifdef TEST_MULTISET
    test_multiset ( );
#endif
#ifdef TEST_UNORDERED_MAP
    test_unordered_map ( );
#endif
#ifdef TEST_UNORDERED_SET
    test_unordered_set ( );
#endif
#ifdef TEST_UNORDERED_MULTIMAP
    test_unordered_multimap ( );
#endif
#ifdef TEST_UNORDERED_MULTISET
    test_unordered_multiset ( );
#endif
#ifdef TEST_BTREE_MAP
    test_btree_map ( );
#endif
    return (0);
}
