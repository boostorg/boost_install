// Copyright 2026 Boost contributors
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/lockfree/queue.hpp>

// Inline variables require C++17: this fails to compile if the consumer
// does not receive the C++17 requirement from Boost::lockfree.
inline constexpr int cxx17_marker = 17;

int main()
{
    boost::lockfree::queue<int> q( 8 );
    if( !q.push( 1 ) )
        return 1;

    int v = 0;
    if( !q.pop( v ) || v != 1 )
        return 1;

    return cxx17_marker == 17 ? 0 : 1;
}
