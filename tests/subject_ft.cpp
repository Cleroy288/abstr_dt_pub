#include "../include/vector.hpp"
#include "../include/deque.hpp"
#include "../include/list.hpp"
#include "../include/map.hpp"
#include "../include/set.hpp"
#include "../include/stack.hpp"
#include "../include/queue.hpp"
#include "../include/utility.hpp"
#include <cstdlib>
#include <iostream>
#include <string>

namespace subject = ft;

static void check ( bool condition, const char* message ) {
    if ( condition == false ) {
        std::cout << "ERROR: " << message << std::endl;
        std::exit ( 1 );
    }
}

int main ( ) {

    {
        subject::vector<int> data;
        subject::vector<int>::iterator it;
        int sum;

        data.push_back ( 3 );
        data.push_back ( 1 );
        data.push_back ( 2 );
        data.insert ( data.begin ( ) + 1, 9 );
        data.erase ( data.begin ( ) + 2 );
        data.resize ( 5, 7 );
        data.pop_back ( );
        check ( data.size ( ) == 4, "vector size" );
        check ( data[0] == 3 && data[1] == 9 && data[2] == 2 && data[3] == 7, "vector values" );
        check ( data.front ( ) == 3 && data.back ( ) == 7, "vector front back" );
        sum = 0;
        it = data.begin ( );
        while ( it != data.end ( ) ) {
            sum += *it;
            ++it;
        }
        check ( sum == 21, "vector iterator" );
        std::cout << "OK vector" << std::endl;
    }

    {
        subject::deque<int> data;
        subject::deque<int>::reverse_iterator rit;

        data.push_back ( 2 );
        data.push_front ( 1 );
        data.push_back ( 3 );
        data.insert ( data.begin ( ) + 2, 9 );
        data.erase ( data.begin ( ) + 1 );
        check ( data.size ( ) == 3, "deque size" );
        check ( data[0] == 1 && data[1] == 9 && data[2] == 3, "deque values" );
        check ( data.front ( ) == 1 && data.back ( ) == 3, "deque front back" );
        rit = data.rbegin ( );
        check ( *rit == 3, "deque reverse begin" );
        data.pop_front ( );
        data.pop_back ( );
        check ( data.size ( ) == 1 && data.front ( ) == 9, "deque pop" );
        std::cout << "OK deque" << std::endl;
    }

    {
        subject::list<int> data;
        subject::list<int> other;
        subject::list<int>::iterator it;

        data.push_back ( 3 );
        data.push_back ( 1 );
        data.push_back ( 2 );
        data.sort ( );
        data.unique ( );
        other.push_back ( 0 );
        other.push_back ( 4 );
        data.merge ( other );
        data.remove ( 2 );
        check ( data.size ( ) == 4, "list size" );
        it = data.begin ( );
        check ( *it == 0, "list value 0" );
        ++it;
        check ( *it == 1, "list value 1" );
        ++it;
        check ( *it == 3, "list value 3" );
        ++it;
        check ( *it == 4, "list value 4" );
        data.reverse ( );
        check ( data.front ( ) == 4 && data.back ( ) == 0, "list reverse" );
        std::cout << "OK list" << std::endl;
    }

    {
        subject::map<int, std::string> data;
        subject::map<int, std::string>::iterator it;
        subject::pair<subject::map<int, std::string>::iterator, bool> inserted;

        data[2] = "two";
        data[1] = "one";
        data[3] = "three";
        inserted = data.insert ( subject::make_pair ( 2, std::string ( "deux" ) ) );
        check ( inserted.second == false, "map duplicate insert" );
        check ( data.size ( ) == 3, "map size" );
        check ( data.find ( 1 )->second == "one", "map find" );
        check ( data.lower_bound ( 2 )->first == 2, "map lower_bound" );
        it = data.begin ( );
        check ( it->first == 1, "map begin" );
        data.erase ( 2 );
        check ( data.count ( 2 ) == 0 && data.size ( ) == 2, "map erase" );
        std::cout << "OK map" << std::endl;
    }

    {
        subject::set<int> data;
        subject::pair<subject::set<int>::iterator, bool> inserted;

        data.insert ( 3 );
        data.insert ( 1 );
        data.insert ( 2 );
        inserted = data.insert ( 2 );
        check ( inserted.second == false, "set duplicate insert" );
        check ( *data.begin ( ) == 1, "set begin" );
        check ( *data.lower_bound ( 2 ) == 2, "set lower_bound" );
        data.erase ( 1 );
        check ( data.count ( 1 ) == 0 && data.size ( ) == 2, "set erase" );
        std::cout << "OK set" << std::endl;
    }

    {
        subject::multimap<int, std::string> data;
        subject::pair<subject::multimap<int, std::string>::iterator, subject::multimap<int, std::string>::iterator> range;
        int count;

        data.insert ( subject::make_pair ( 1, std::string ( "one" ) ) );
        data.insert ( subject::make_pair ( 1, std::string ( "uno" ) ) );
        data.insert ( subject::make_pair ( 2, std::string ( "two" ) ) );
        check ( data.count ( 1 ) == 2, "multimap count" );
        range = data.equal_range ( 1 );
        count = 0;
        while ( range.first != range.second ) {
            ++count;
            ++range.first;
        }
        check ( count == 2, "multimap equal_range" );
        data.erase ( 1 );
        check ( data.count ( 1 ) == 0 && data.size ( ) == 1, "multimap erase" );
        std::cout << "OK multimap" << std::endl;
    }

    {
        subject::multiset<int> data;
        subject::pair<subject::multiset<int>::iterator, subject::multiset<int>::iterator> range;
        int count;

        data.insert ( 2 );
        data.insert ( 1 );
        data.insert ( 2 );
        data.insert ( 3 );
        check ( data.count ( 2 ) == 2, "multiset count" );
        range = data.equal_range ( 2 );
        count = 0;
        while ( range.first != range.second ) {
            ++count;
            ++range.first;
        }
        check ( count == 2, "multiset equal_range" );
        data.erase ( 2 );
        check ( data.count ( 2 ) == 0 && data.size ( ) == 2, "multiset erase" );
        std::cout << "OK multiset" << std::endl;
    }

    {
        subject::stack<int> data;

        data.push ( 1 );
        data.push ( 2 );
        data.push ( 3 );
        check ( data.top ( ) == 3 && data.size ( ) == 3, "stack top size" );
        data.pop ( );
        check ( data.top ( ) == 2 && data.size ( ) == 2, "stack pop" );
        std::cout << "OK stack" << std::endl;
    }

    {
        subject::queue<int> data;

        data.push ( 1 );
        data.push ( 2 );
        data.push ( 3 );
        check ( data.front ( ) == 1 && data.back ( ) == 3, "queue front back" );
        data.pop ( );
        check ( data.front ( ) == 2 && data.size ( ) == 2, "queue pop" );
        std::cout << "OK queue" << std::endl;
    }

    {
        subject::priority_queue<int> data;

        data.push ( 4 );
        data.push ( 1 );
        data.push ( 9 );
        data.push ( 3 );
        check ( data.top ( ) == 9, "priority_queue top" );
        data.pop ( );
        check ( data.top ( ) == 4 && data.size ( ) == 3, "priority_queue pop" );
        std::cout << "OK priority_queue" << std::endl;
    }

    std::cout << "OK subject tests success" << std::endl;
    return ( 0 );
}
