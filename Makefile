NAME := abstract_data
VECTOR_NAME := tests/vector_test
VECTOR_BOOL_NAME := tests/vector_bool_test
DEQUE_NAME := tests/deque_test
EXCEPTION_NAME := tests/exception_test
PRIORITY_QUEUE_NAME := tests/priority_queue_test
QUEUE_NAME := tests/queue_test
LIST_NAME := tests/list_test
STACK_NAME := tests/stack_test
PAIR_NAME := tests/pair_test
MAP_NAME := tests/map_test
SET_NAME := tests/set_test
MULTIMAP_NAME := tests/multimap_test
MULTISET_NAME := tests/multiset_test
SUBJECT_FT_NAME := tests/subject_ft
SUBJECT_STD_NAME := tests/subject_std
UNORDERED_MAP_NAME := bonus/tests/unordered_map_test
UNORDERED_SET_NAME := bonus/tests/unordered_set_test
UNORDERED_MULTIMAP_NAME := bonus/tests/unordered_multimap_test
UNORDERED_MULTISET_NAME := bonus/tests/unordered_multiset_test
BTREE_MAP_NAME := bonus/tests/btree_map_test
VECTOR_BENCHMARK_NAME := benchmark/vector_benchmark
DEQUE_BENCHMARK_NAME := benchmark/deque_benchmark
LIST_BENCHMARK_NAME := benchmark/list_benchmark
STACK_BENCHMARK_NAME := benchmark/stack_benchmark
QUEUE_BENCHMARK_NAME := benchmark/queue_benchmark
PRIORITY_QUEUE_BENCHMARK_NAME := benchmark/priority_queue_benchmark
MAP_BENCHMARK_NAME := benchmark/map_benchmark
SET_BENCHMARK_NAME := benchmark/set_benchmark
MULTIMAP_BENCHMARK_NAME := benchmark/multimap_benchmark
MULTISET_BENCHMARK_NAME := benchmark/multiset_benchmark

CXX := c++
CXXFLAGS := -Wall -Wextra -Werror -std=c++98 -O2
CXX11FLAGS := -Wall -Wextra -Werror -std=c++11 -O2
INCLUDES := -I include -I tests
BONUS_INCLUDES := -I include -I tests -I bonus/include -I bonus/tests

VECTOR_SRCS := src/main.cpp tests/vector_test.cpp
VECTOR_BOOL_SRCS := src/main.cpp tests/vector_bool_test.cpp
DEQUE_SRCS := src/main.cpp tests/deque_test.cpp
EXCEPTION_SRCS := src/main.cpp tests/exception_test.cpp
PRIORITY_QUEUE_SRCS := src/main.cpp tests/priority_queue_test.cpp
QUEUE_SRCS := src/main.cpp tests/queue_test.cpp
LIST_SRCS := src/main.cpp tests/list_test.cpp
STACK_SRCS := src/main.cpp tests/stack_test.cpp
PAIR_SRCS := src/main.cpp tests/pair_test.cpp
MAP_SRCS := src/main.cpp tests/map_test.cpp
SET_SRCS := src/main.cpp tests/set_test.cpp
MULTIMAP_SRCS := src/main.cpp tests/multimap_test.cpp
MULTISET_SRCS := src/main.cpp tests/multiset_test.cpp
SUBJECT_FT_SRCS := tests/subject_ft.cpp
SUBJECT_STD_SRCS := tests/subject_std.cpp
UNORDERED_MAP_SRCS := src/main.cpp bonus/tests/unordered_map_test.cpp
UNORDERED_SET_SRCS := src/main.cpp bonus/tests/unordered_set_test.cpp
UNORDERED_MULTIMAP_SRCS := src/main.cpp bonus/tests/unordered_multimap_test.cpp
UNORDERED_MULTISET_SRCS := src/main.cpp bonus/tests/unordered_multiset_test.cpp
BTREE_MAP_SRCS := src/main.cpp bonus/tests/btree_map_test.cpp
VECTOR_BENCHMARK_SRCS := benchmark/vector_benchmark.cpp
DEQUE_BENCHMARK_SRCS := benchmark/deque_benchmark.cpp
LIST_BENCHMARK_SRCS := benchmark/list_benchmark.cpp
STACK_BENCHMARK_SRCS := benchmark/stack_benchmark.cpp
QUEUE_BENCHMARK_SRCS := benchmark/queue_benchmark.cpp
PRIORITY_QUEUE_BENCHMARK_SRCS := benchmark/priority_queue_benchmark.cpp
MAP_BENCHMARK_SRCS := benchmark/map_benchmark.cpp
SET_BENCHMARK_SRCS := benchmark/set_benchmark.cpp
MULTIMAP_BENCHMARK_SRCS := benchmark/multimap_benchmark.cpp
MULTISET_BENCHMARK_SRCS := benchmark/multiset_benchmark.cpp

# Mandatory rules
all: $(NAME) $(VECTOR_NAME) $(VECTOR_BOOL_NAME) $(DEQUE_NAME) $(EXCEPTION_NAME) $(PRIORITY_QUEUE_NAME) $(QUEUE_NAME) $(LIST_NAME) $(STACK_NAME) $(PAIR_NAME) $(MAP_NAME) $(SET_NAME) $(MULTIMAP_NAME) $(MULTISET_NAME) $(SUBJECT_FT_NAME) $(SUBJECT_STD_NAME)

$(NAME): src/main.cpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) src/main.cpp -o $(NAME)

# Bonus rules
bonus: $(UNORDERED_MAP_NAME) $(UNORDERED_SET_NAME) $(UNORDERED_MULTIMAP_NAME) $(UNORDERED_MULTISET_NAME) $(BTREE_MAP_NAME)

$(VECTOR_NAME): $(VECTOR_SRCS) Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_VECTOR $(VECTOR_SRCS) -o $(VECTOR_NAME)

$(VECTOR_BOOL_NAME): $(VECTOR_BOOL_SRCS) include/vector_bool.hpp include/vector.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_VECTOR_BOOL $(VECTOR_BOOL_SRCS) -o $(VECTOR_BOOL_NAME)

$(DEQUE_NAME): $(DEQUE_SRCS) Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_DEQUE $(DEQUE_SRCS) -o $(DEQUE_NAME)

$(EXCEPTION_NAME): $(EXCEPTION_SRCS) Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_EXCEPTION $(EXCEPTION_SRCS) -o $(EXCEPTION_NAME)

$(PRIORITY_QUEUE_NAME): $(PRIORITY_QUEUE_SRCS) Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_PRIORITY_QUEUE $(PRIORITY_QUEUE_SRCS) -o $(PRIORITY_QUEUE_NAME)

$(QUEUE_NAME): $(QUEUE_SRCS) Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_QUEUE $(QUEUE_SRCS) -o $(QUEUE_NAME)

$(LIST_NAME): $(LIST_SRCS) Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_LIST $(LIST_SRCS) -o $(LIST_NAME)

$(STACK_NAME): $(STACK_SRCS) Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_STACK $(STACK_SRCS) -o $(STACK_NAME)

$(PAIR_NAME): $(PAIR_SRCS) Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_PAIR $(PAIR_SRCS) -o $(PAIR_NAME)

$(MAP_NAME): $(MAP_SRCS) include/map.hpp include/multimap.hpp include/rb_tree.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_MAP $(MAP_SRCS) -o $(MAP_NAME)

$(SET_NAME): $(SET_SRCS) include/set.hpp include/multiset.hpp include/rb_tree.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_SET $(SET_SRCS) -o $(SET_NAME)

$(MULTIMAP_NAME): $(MULTIMAP_SRCS) include/map.hpp include/multimap.hpp include/rb_tree.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_MULTIMAP $(MULTIMAP_SRCS) -o $(MULTIMAP_NAME)

$(MULTISET_NAME): $(MULTISET_SRCS) include/set.hpp include/multiset.hpp include/rb_tree.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -D TEST_MULTISET $(MULTISET_SRCS) -o $(MULTISET_NAME)

$(SUBJECT_FT_NAME): $(SUBJECT_FT_SRCS) include/vector.hpp include/deque.hpp include/list.hpp include/map.hpp include/set.hpp include/stack.hpp include/queue.hpp include/priority_queue.hpp include/utility.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(SUBJECT_FT_SRCS) -o $(SUBJECT_FT_NAME)

$(SUBJECT_STD_NAME): $(SUBJECT_STD_SRCS) Makefile
	@$(CXX) $(CXXFLAGS) $(SUBJECT_STD_SRCS) -o $(SUBJECT_STD_NAME)

$(UNORDERED_MAP_NAME): $(UNORDERED_MAP_SRCS) bonus/include/unordered_map.hpp bonus/include/hash_table.hpp bonus/include/hash.hpp Makefile
	@$(CXX) $(CXX11FLAGS) $(BONUS_INCLUDES) -D TEST_UNORDERED_MAP $(UNORDERED_MAP_SRCS) -o $(UNORDERED_MAP_NAME)

$(UNORDERED_SET_NAME): $(UNORDERED_SET_SRCS) bonus/include/unordered_set.hpp bonus/include/unordered_multiset.hpp bonus/include/hash_table.hpp bonus/include/hash.hpp Makefile
	@$(CXX) $(CXX11FLAGS) $(BONUS_INCLUDES) -D TEST_UNORDERED_SET $(UNORDERED_SET_SRCS) -o $(UNORDERED_SET_NAME)

$(UNORDERED_MULTIMAP_NAME): $(UNORDERED_MULTIMAP_SRCS) bonus/include/unordered_map.hpp bonus/include/unordered_multimap.hpp bonus/include/hash_table.hpp bonus/include/hash.hpp Makefile
	@$(CXX) $(CXX11FLAGS) $(BONUS_INCLUDES) -D TEST_UNORDERED_MULTIMAP $(UNORDERED_MULTIMAP_SRCS) -o $(UNORDERED_MULTIMAP_NAME)

$(UNORDERED_MULTISET_NAME): $(UNORDERED_MULTISET_SRCS) bonus/include/unordered_set.hpp bonus/include/unordered_multiset.hpp bonus/include/hash_table.hpp bonus/include/hash.hpp Makefile
	@$(CXX) $(CXX11FLAGS) $(BONUS_INCLUDES) -D TEST_UNORDERED_MULTISET $(UNORDERED_MULTISET_SRCS) -o $(UNORDERED_MULTISET_NAME)

$(BTREE_MAP_NAME): $(BTREE_MAP_SRCS) bonus/include/btree_map.hpp include/pair.hpp include/less.hpp include/exception.hpp Makefile
	@$(CXX) $(CXX11FLAGS) $(BONUS_INCLUDES) -D TEST_BTREE_MAP $(BTREE_MAP_SRCS) -o $(BTREE_MAP_NAME)

$(VECTOR_BENCHMARK_NAME): $(VECTOR_BENCHMARK_SRCS) include/vector.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(VECTOR_BENCHMARK_SRCS) -o $(VECTOR_BENCHMARK_NAME)

$(DEQUE_BENCHMARK_NAME): $(DEQUE_BENCHMARK_SRCS) include/deque.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(DEQUE_BENCHMARK_SRCS) -o $(DEQUE_BENCHMARK_NAME)

$(LIST_BENCHMARK_NAME): $(LIST_BENCHMARK_SRCS) include/list.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(LIST_BENCHMARK_SRCS) -o $(LIST_BENCHMARK_NAME)

$(STACK_BENCHMARK_NAME): $(STACK_BENCHMARK_SRCS) include/stack.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(STACK_BENCHMARK_SRCS) -o $(STACK_BENCHMARK_NAME)

$(QUEUE_BENCHMARK_NAME): $(QUEUE_BENCHMARK_SRCS) include/queue.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(QUEUE_BENCHMARK_SRCS) -o $(QUEUE_BENCHMARK_NAME)

$(PRIORITY_QUEUE_BENCHMARK_NAME): $(PRIORITY_QUEUE_BENCHMARK_SRCS) include/priority_queue.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(PRIORITY_QUEUE_BENCHMARK_SRCS) -o $(PRIORITY_QUEUE_BENCHMARK_NAME)

$(MAP_BENCHMARK_NAME): $(MAP_BENCHMARK_SRCS) include/map.hpp include/multimap.hpp include/rb_tree.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(MAP_BENCHMARK_SRCS) -o $(MAP_BENCHMARK_NAME)

$(SET_BENCHMARK_NAME): $(SET_BENCHMARK_SRCS) include/set.hpp include/multiset.hpp include/rb_tree.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(SET_BENCHMARK_SRCS) -o $(SET_BENCHMARK_NAME)

$(MULTIMAP_BENCHMARK_NAME): $(MULTIMAP_BENCHMARK_SRCS) include/map.hpp include/multimap.hpp include/rb_tree.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(MULTIMAP_BENCHMARK_SRCS) -o $(MULTIMAP_BENCHMARK_NAME)

$(MULTISET_BENCHMARK_NAME): $(MULTISET_BENCHMARK_SRCS) include/set.hpp include/multiset.hpp include/rb_tree.hpp Makefile
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(MULTISET_BENCHMARK_SRCS) -o $(MULTISET_BENCHMARK_NAME)

clean:
	rm -f $(VECTOR_NAME)
	rm -f $(VECTOR_BOOL_NAME)
	rm -f $(DEQUE_NAME)
	rm -f $(EXCEPTION_NAME)
	rm -f $(PRIORITY_QUEUE_NAME)
	rm -f $(QUEUE_NAME)
	rm -f $(LIST_NAME)
	rm -f $(STACK_NAME)
	rm -f $(PAIR_NAME)
	rm -f $(MAP_NAME)
	rm -f $(SET_NAME)
	rm -f $(MULTIMAP_NAME)
	rm -f $(MULTISET_NAME)
	rm -f $(SUBJECT_FT_NAME)
	rm -f $(SUBJECT_STD_NAME)
	rm -f $(UNORDERED_MAP_NAME)
	rm -f $(UNORDERED_SET_NAME)
	rm -f $(UNORDERED_MULTIMAP_NAME)
	rm -f $(UNORDERED_MULTISET_NAME)
	rm -f $(BTREE_MAP_NAME)
	rm -f $(VECTOR_BENCHMARK_NAME)
	rm -f $(DEQUE_BENCHMARK_NAME)
	rm -f $(LIST_BENCHMARK_NAME)
	rm -f $(STACK_BENCHMARK_NAME)
	rm -f $(QUEUE_BENCHMARK_NAME)
	rm -f $(PRIORITY_QUEUE_BENCHMARK_NAME)
	rm -f $(MAP_BENCHMARK_NAME)
	rm -f $(SET_BENCHMARK_NAME)
	rm -f $(MULTIMAP_BENCHMARK_NAME)
	rm -f $(MULTISET_BENCHMARK_NAME)
	rm -f abstract_data
	$(MAKE) -C monkey_tester fclean
	rm -f monkey_tester/fifodiff/fifodiff
	rm -rf monkey_tester/*.dSYM

fclean: clean

re: fclean all

TEST_GOALS := vector vector_bool deque exception priority_queue queue list stack pair map set multimap multiset unordered_map unordered_set unordered_multimap unordered_multiset btree_map

# Tests
ifneq ($(filter bonus,$(MAKECMDGOALS)),)
test: test_bonus
else ifneq ($(filter $(TEST_GOALS),$(MAKECMDGOALS)),)
test:
	@:
else
test: vector vector_bool deque exception priority_queue queue list stack pair map set multimap multiset subject_test
endif

test_bonus: unordered_map unordered_set unordered_multimap unordered_multiset btree_map

subject_test: $(SUBJECT_FT_NAME) $(SUBJECT_STD_NAME)
	@echo "**** test (subject ft) ****"
	@./$(SUBJECT_FT_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (subject ft) ****"
	@echo "**** test (subject std) ****"
	@./$(SUBJECT_STD_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (subject std) ****"

ifeq ($(filter benchmark,$(MAKECMDGOALS)),)
vector: $(VECTOR_NAME)
	@echo "**** test (local vector) ****"
	@./$(VECTOR_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local vector) ****"
	@echo "**** test (static_tester vector) ****"
	@$(MAKE) -s -C static_tester vector
	@echo "- res ... [ok]"
	@echo "**** test (static_tester vector) ****"
	@echo "**** test (monkey_tester vector) ****"
	@$(MAKE) -s -C monkey_tester fclean
	@rm -f monkey_tester/fifodiff/fifodiff
	@cd monkey_tester && ./monkey.sh vector 0 100
	@echo "- res ... [ok]"
	@echo "**** test (monkey_tester vector) ****"

deque: $(DEQUE_NAME)
	@echo "**** test (local deque) ****"
	@./$(DEQUE_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local deque) ****"
	@echo "**** test (static_tester deque) ****"
	@$(MAKE) -s -C static_tester deque
	@echo "- res ... [ok]"
	@echo "**** test (static_tester deque) ****"
	@echo "**** test (monkey_tester deque) ****"
	@$(MAKE) -s -C monkey_tester fclean
	@rm -f monkey_tester/fifodiff/fifodiff
	@cd monkey_tester && ./monkey.sh deque 0 100
	@echo "- res ... [ok]"
	@echo "**** test (monkey_tester deque) ****"

exception: $(EXCEPTION_NAME)
	@echo "**** test (local exception) ****"
	@./$(EXCEPTION_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local exception) ****"

priority_queue: $(PRIORITY_QUEUE_NAME)
	@echo "**** test (local priority_queue) ****"
	@./$(PRIORITY_QUEUE_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local priority_queue) ****"
	@echo "**** test (static_tester priority_queue) ****"
	@$(MAKE) -s -C static_tester priority_queue
	@echo "- res ... [ok]"
	@echo "**** test (static_tester priority_queue) ****"
	@echo "**** test (monkey_tester priority_queue) ****"
	@$(MAKE) -s -C monkey_tester fclean
	@rm -f monkey_tester/fifodiff/fifodiff
	@cd monkey_tester && ./monkey.sh priority_queue 0 100
	@echo "- res ... [ok]"
	@echo "**** test (monkey_tester priority_queue) ****"

queue: $(QUEUE_NAME)
	@echo "**** test (local queue) ****"
	@./$(QUEUE_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local queue) ****"
	@echo "**** test (static_tester queue) ****"
	@$(MAKE) -s -C static_tester queue
	@echo "- res ... [ok]"
	@echo "**** test (static_tester queue) ****"

list: $(LIST_NAME)
	@echo "**** test (local list) ****"
	@./$(LIST_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local list) ****"
	@echo "**** test (static_tester list) ****"
	@$(MAKE) -s -C static_tester list
	@echo "- res ... [ok]"
	@echo "**** test (static_tester list) ****"
	@echo "**** test (monkey_tester list) ****"
	@$(MAKE) -s -C monkey_tester fclean
	@rm -f monkey_tester/fifodiff/fifodiff
	@cd monkey_tester && sh monkey.sh list 0 100
	@echo "- res ... [ok]"
	@echo "**** test (monkey_tester list) ****"

stack: $(STACK_NAME)
	@echo "**** test (local stack) ****"
	@./$(STACK_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local stack) ****"
	@echo "**** test (static_tester stack) ****"
	@$(MAKE) -s -C static_tester stack
	@echo "- res ... [ok]"
	@echo "**** test (static_tester stack) ****"
	@echo "**** test (monkey_tester stack) ****"
	@$(MAKE) -s -C monkey_tester fclean
	@rm -f monkey_tester/fifodiff/fifodiff
	@cd monkey_tester && sh monkey.sh stack 0 100
	@echo "- res ... [ok]"
	@echo "**** test (monkey_tester stack) ****"

pair: $(PAIR_NAME)
	@echo "**** test (local pair) ****"
	@./$(PAIR_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local pair) ****"

vector_bool: $(VECTOR_BOOL_NAME)
	@echo "**** test (local vector_bool) ****"
	@./$(VECTOR_BOOL_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local vector_bool) ****"

unordered_map: $(UNORDERED_MAP_NAME)
	@echo "**** test (local unordered_map) ****"
	@./$(UNORDERED_MAP_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local unordered_map) ****"

unordered_set: $(UNORDERED_SET_NAME)
	@echo "**** test (local unordered_set) ****"
	@./$(UNORDERED_SET_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local unordered_set) ****"

unordered_multimap: $(UNORDERED_MULTIMAP_NAME)
	@echo "**** test (local unordered_multimap) ****"
	@./$(UNORDERED_MULTIMAP_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local unordered_multimap) ****"

unordered_multiset: $(UNORDERED_MULTISET_NAME)
	@echo "**** test (local unordered_multiset) ****"
	@./$(UNORDERED_MULTISET_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local unordered_multiset) ****"

btree_map: $(BTREE_MAP_NAME)
	@echo "**** test (local btree_map) ****"
	@./$(BTREE_MAP_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local btree_map) ****"
endif

BENCHMARK_GOALS := vector deque list stack queue priority_queue map set multimap multiset
REQUESTED_BENCHMARKS := $(filter $(BENCHMARK_GOALS),$(MAKECMDGOALS))

ifneq ($(filter benchmark,$(MAKECMDGOALS)),)
ifneq ($(REQUESTED_BENCHMARKS),)
benchmark: $(addprefix benchmark_,$(REQUESTED_BENCHMARKS))
else
benchmark: benchmark_vector benchmark_deque benchmark_list benchmark_stack benchmark_queue benchmark_priority_queue benchmark_map benchmark_set benchmark_multimap benchmark_multiset
endif
else
benchmark: benchmark_vector benchmark_deque benchmark_list benchmark_stack benchmark_queue benchmark_priority_queue benchmark_map benchmark_set benchmark_multimap benchmark_multiset
endif

benchmark_vector: $(VECTOR_BENCHMARK_NAME)
	@echo "**** benchmark (local vector) ****"
	@./$(VECTOR_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local vector) ****"

benchmark_deque: $(DEQUE_BENCHMARK_NAME)
	@echo "**** benchmark (local deque) ****"
	@./$(DEQUE_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local deque) ****"

benchmark_list: $(LIST_BENCHMARK_NAME)
	@echo "**** benchmark (local list) ****"
	@./$(LIST_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local list) ****"

benchmark_stack: $(STACK_BENCHMARK_NAME)
	@echo "**** benchmark (local stack) ****"
	@./$(STACK_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local stack) ****"

benchmark_queue: $(QUEUE_BENCHMARK_NAME)
	@echo "**** benchmark (local queue) ****"
	@./$(QUEUE_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local queue) ****"

benchmark_priority_queue: $(PRIORITY_QUEUE_BENCHMARK_NAME)
	@echo "**** benchmark (local priority_queue) ****"
	@./$(PRIORITY_QUEUE_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local priority_queue) ****"

benchmark_map: $(MAP_BENCHMARK_NAME)
	@echo "**** benchmark (local map) ****"
	@./$(MAP_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local map) ****"

benchmark_set: $(SET_BENCHMARK_NAME)
	@echo "**** benchmark (local set) ****"
	@./$(SET_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local set) ****"

benchmark_multimap: $(MULTIMAP_BENCHMARK_NAME)
	@echo "**** benchmark (local multimap) ****"
	@./$(MULTIMAP_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local multimap) ****"

benchmark_multiset: $(MULTISET_BENCHMARK_NAME)
	@echo "**** benchmark (local multiset) ****"
	@./$(MULTISET_BENCHMARK_NAME)
	@echo "- res ... [ok]"
	@echo "**** benchmark (local multiset) ****"

ifneq ($(filter benchmark,$(MAKECMDGOALS)),)
vector deque list stack queue priority_queue map set multimap multiset:
	@:
else
map: $(MAP_NAME)
	@echo "**** test (local map) ****"
	@./$(MAP_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local map) ****"
	@echo "**** test (static_tester map) ****"
	@$(MAKE) -s -C static_tester map
	@echo "- res ... [ok]"
	@echo "**** test (static_tester map) ****"
	@echo "**** test (monkey_tester map) ****"
	@$(MAKE) -s -C monkey_tester fclean
	@rm -f monkey_tester/fifodiff/fifodiff
	@cd monkey_tester && sh monkey.sh map 0 100
	@echo "- res ... [ok]"
	@echo "**** test (monkey_tester map) ****"

set: $(SET_NAME)
	@echo "**** test (local set) ****"
	@./$(SET_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local set) ****"
	@echo "**** test (static_tester set) ****"
	@$(MAKE) -s -C static_tester set
	@echo "- res ... [ok]"
	@echo "**** test (static_tester set) ****"
	@echo "**** test (monkey_tester set) ****"
	@$(MAKE) -s -C monkey_tester fclean
	@rm -f monkey_tester/fifodiff/fifodiff
	@cd monkey_tester && sh monkey.sh set 0 100
	@echo "- res ... [ok]"
	@echo "**** test (monkey_tester set) ****"

multimap: $(MULTIMAP_NAME)
	@echo "**** test (local multimap) ****"
	@./$(MULTIMAP_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local multimap) ****"
	@echo "**** test (static_tester multimap) ****"
	@$(MAKE) -s -C static_tester multimap
	@echo "- res ... [ok]"
	@echo "**** test (static_tester multimap) ****"
	@echo "**** test (monkey_tester multimap) ****"
	@$(MAKE) -s -C monkey_tester fclean
	@rm -f monkey_tester/fifodiff/fifodiff
	@cd monkey_tester && sh monkey.sh multimap 0 100
	@echo "- res ... [ok]"
	@echo "**** test (monkey_tester multimap) ****"

multiset: $(MULTISET_NAME)
	@echo "**** test (local multiset) ****"
	@./$(MULTISET_NAME)
	@echo "- res ... [ok]"
	@echo "**** test (local multiset) ****"
	@echo "**** test (static_tester multiset) ****"
	@$(MAKE) -s -C static_tester multiset
	@echo "- res ... [ok]"
	@echo "**** test (static_tester multiset) ****"
	@echo "**** test (monkey_tester multiset) ****"
	@$(MAKE) -s -C monkey_tester fclean
	@rm -f monkey_tester/fifodiff/fifodiff
	@cd monkey_tester && sh monkey.sh multiset 0 100
	@echo "- res ... [ok]"
	@echo "**** test (monkey_tester multiset) ****"
endif

.PHONY: all bonus clean fclean re test test_bonus subject_test vector vector_bool deque exception priority_queue queue list stack pair map set multimap multiset unordered_map unordered_set unordered_multimap unordered_multiset btree_map benchmark benchmark_vector benchmark_deque benchmark_list benchmark_stack benchmark_queue benchmark_priority_queue benchmark_map benchmark_set benchmark_multimap benchmark_multiset
