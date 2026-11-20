// This file is part of comma, a generic and flexible library
// Copyright (c) 2011 The University of Sydney
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
// 1. Redistributions of source code must retain the above copyright
//    notice, this list of conditions and the following disclaimer.
// 2. Redistributions in binary form must reproduce the above copyright
//    notice, this list of conditions and the following disclaimer in the
//    documentation and/or other materials provided with the distribution.
// 3. Neither the name of the University of Sydney nor the
//    names of its contributors may be used to endorse or promote products
//    derived from this software without specific prior written permission.
//
// NO EXPRESS OR IMPLIED LICENSES TO ANY PARTY'S PATENT RIGHTS ARE
// GRANTED BY THIS LICENSE.  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT
// HOLDERS AND CONTRIBUTORS \"AS IS\" AND ANY EXPRESS OR IMPLIED
// WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
// MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
// BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
// WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
// OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
// IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

#include <gtest/gtest.h>
#include <boost/date_time/posix_time/posix_time.hpp>
#if ( BOOST_VERSION >= 107400 ) // quick and dirty; fixing trivial compilation error
#include <boost/optional/optional_io.hpp>
#endif
#include "../../csv/ascii.h"
#include "../../string/string.h"

namespace comma { namespace csv { namespace ascii_test {

struct nested
{
    int x{0};
    int y{0};
};

struct simple_struct
{
    int a{0};
    double b{0};
    char c{0};
    std::string s;
    boost::posix_time::ptime t;
    ascii_test::nested nested;
};

struct test_struct
{
    int a{0};
    boost::optional< int > z;
    boost::optional< ascii_test::nested > nested;
};

struct containers
{
    boost::array< int, 4 > array;
};

struct vector_container
{
    std::vector< int > vector;
};

struct times
{
    boost::posix_time::ptime t;
    std::chrono::system_clock::time_point p;
};


struct two_optionals
{
    boost::optional< int > a;
    boost::optional< int > b;
};

struct optional_first
{
    boost::optional< ascii_test::nested > nested;
    int a{0};
};

struct inner
{
    boost::optional< int > p;
    int q{0};
};

struct nested_optionals
{
    boost::optional< ascii_test::inner > o;
    boost::optional< int > z;
};

} } } // namespace comma { namespace csv { namespace ascii_test {

namespace comma { namespace visiting {

template <> struct traits< comma::csv::ascii_test::nested >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::nested& p, Visitor& v )
    {
        v.apply( "x", p.x );
        v.apply( "y", p.y );
    }

    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::nested& p, Visitor& v )
    {
        v.apply( "x", p.x );
        v.apply( "y", p.y );
    }
};

template <> struct traits< comma::csv::ascii_test::simple_struct >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::simple_struct& p, Visitor& v )
    {
        v.apply( "a", p.a );
        v.apply( "b", p.b );
        v.apply( "c", p.c );
        v.apply( "s", p.s );
        v.apply( "t", p.t );
        v.apply( "nested", p.nested );
    }

    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::simple_struct& p, Visitor& v )
    {
        v.apply( "a", p.a );
        v.apply( "b", p.b );
        v.apply( "c", p.c );
        v.apply( "s", p.s );
        v.apply( "t", p.t );
        v.apply( "nested", p.nested );
    }
};

template <> struct traits< comma::csv::ascii_test::test_struct >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::test_struct& p, Visitor& v )
    {
        v.apply( "a", p.a );
        v.apply( "z", p.z );
        v.apply( "nested", p.nested );
    }

    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::test_struct& p, Visitor& v )
    {
        v.apply( "a", p.a );
        v.apply( "z", p.z );
        v.apply( "nested", p.nested );
    }
};

template <> struct traits< comma::csv::ascii_test::containers >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::containers& p, Visitor& v )
    {
        v.apply( "array", p.array );
    }

    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::containers& p, Visitor& v )
    {
        v.apply( "array", p.array );
    }
};

template <> struct traits< comma::csv::ascii_test::vector_container >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::vector_container& p, Visitor& v )
    {
        v.apply( "vector", p.vector );
    }

    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::vector_container& p, Visitor& v )
    {
        v.apply( "vector", p.vector );
    }
};

template <> struct traits< comma::csv::ascii_test::times >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::times& p, Visitor& v )
    {
        v.apply( "t", p.t );
        v.apply( "p", p.p );
    }

    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::times& p, Visitor& v )
    {
        v.apply( "t", p.t );
        v.apply( "p", p.p );
    }
};


template <> struct traits< comma::csv::ascii_test::two_optionals >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::two_optionals& p, Visitor& v ) { v.apply( "a", p.a ); v.apply( "b", p.b ); }
    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::two_optionals& p, Visitor& v ) { v.apply( "a", p.a ); v.apply( "b", p.b ); }
};

template <> struct traits< comma::csv::ascii_test::optional_first >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::optional_first& p, Visitor& v ) { v.apply( "nested", p.nested ); v.apply( "a", p.a ); }
    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::optional_first& p, Visitor& v ) { v.apply( "nested", p.nested ); v.apply( "a", p.a ); }
};

template <> struct traits< comma::csv::ascii_test::inner >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::inner& p, Visitor& v ) { v.apply( "p", p.p ); v.apply( "q", p.q ); }
    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::inner& p, Visitor& v ) { v.apply( "p", p.p ); v.apply( "q", p.q ); }
};

template <> struct traits< comma::csv::ascii_test::nested_optionals >
{
    template < typename Key, class Visitor > static void visit( const Key&, const comma::csv::ascii_test::nested_optionals& p, Visitor& v ) { v.apply( "o", p.o ); v.apply( "z", p.z ); }
    template < typename Key, class Visitor > static void visit( const Key&, comma::csv::ascii_test::nested_optionals& p, Visitor& v ) { v.apply( "o", p.o ); v.apply( "z", p.z ); }
};

} } // namespace comma { namespace visiting {

TEST( csv, ascii_constructor )
{
    //EXPECT_THROW( comma::csv::ascii< comma::csv::ascii_test::simple_struct >( "blah" ), comma::exception );
    //EXPECT_NO_THROW( comma::csv::ascii< comma::csv::ascii_test::simple_struct >( "a" ) );
    //EXPECT_NO_THROW( comma::csv::ascii< comma::csv::ascii_test::simple_struct >() );
    EXPECT_EQ( comma::join( comma::csv::names< comma::csv::ascii_test::simple_struct >( ",,,," ), ',' ), ",,,," );
}

TEST( csv, ascii_get )
{
    {
        comma::csv::ascii_test::simple_struct s;
        EXPECT_EQ( comma::join( comma::csv::names( s ), ',' ), "a,b,c,s,t,nested/x,nested/y" );
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii;
        ascii.get( s, "1,2,'c',hello,20110304T111111.1234,5,6" );
        EXPECT_EQ( s.a, 1 );
        EXPECT_EQ( s.b, 2 );
        EXPECT_EQ( s.c, 'c' );
        EXPECT_EQ( s.s, "hello" );
        EXPECT_EQ( s.t, boost::posix_time::from_iso_string( "20110304T111111.1234" ) );
        EXPECT_EQ( s.nested.x, 5 );
        EXPECT_EQ( s.nested.y, 6 );
    }
    {
        comma::csv::ascii_test::simple_struct s;
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii( ",,,," );
        ascii.get( s, "1,2,'c',\"hello\",20110304T111111.1234,5,6" );
        EXPECT_EQ( s.a, 0 );
        EXPECT_EQ( s.b, 0 );
        EXPECT_EQ( s.c, 0 );
        EXPECT_EQ( s.s, "" );
        EXPECT_EQ( s.t, boost::posix_time::not_a_date_time );
        EXPECT_EQ( s.nested.x, 0 );
        EXPECT_EQ( s.nested.y, 0 );
    }
    {
        comma::csv::ascii_test::simple_struct s;
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii( ",,,,t,," );
        ascii.get( s, "1,2,'c',\"hello\",20110304T111111.1234,5,6" );
        EXPECT_EQ( s.a, 0 );
        EXPECT_EQ( s.b, 0 );
        EXPECT_EQ( s.c, 0 );
        EXPECT_EQ( s.s, "" );
        EXPECT_EQ( s.t, boost::posix_time::from_iso_string( "20110304T111111.1234" ) );
        EXPECT_EQ( s.nested.x, 0 );
        EXPECT_EQ( s.nested.y, 0 );
    }
    {
        comma::csv::ascii_test::times s;
        comma::csv::ascii< comma::csv::ascii_test::times > ascii;
        ascii.get( s, "20110304T111111.1234,20110304T111111.5678" );
        EXPECT_EQ( s.t, boost::posix_time::from_iso_string( "20110304T111111.1234" ) );
        EXPECT_EQ( s.p, comma::timing::as_time_point( boost::posix_time::from_iso_string( "20110304T111111.5678" ) ) );
    }
    // todo: more testing
}

TEST( csv, ascii_get_permissive )
{
    {
        comma::csv::ascii_test::simple_struct s;
        EXPECT_EQ( comma::join( comma::csv::names( s ), ',' ), "a,b,c,s,t,nested/x,nested/y" );
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii;
        ascii.get( s, "1,2,'c',hello,20110304T111111.1234,5,6", true );
        EXPECT_EQ( s.a, 1 );
        EXPECT_EQ( s.b, 2 );
        EXPECT_EQ( s.c, 'c' );
        EXPECT_EQ( s.s, "hello" );
        EXPECT_EQ( s.t, boost::posix_time::from_iso_string( "20110304T111111.1234" ) );
        EXPECT_EQ( s.nested.x, 5 );
        EXPECT_EQ( s.nested.y, 6 );
    }
    {
        comma::csv::ascii_test::simple_struct s;
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii;
        ascii.get( s, "1,2,'c',hello,20110304T111111.1234,5", true );
        EXPECT_EQ( s.a, 1 );
        EXPECT_EQ( s.b, 2 );
        EXPECT_EQ( s.c, 'c' );
        EXPECT_EQ( s.s, "hello" );
        EXPECT_EQ( s.t, boost::posix_time::from_iso_string( "20110304T111111.1234" ) );
        EXPECT_EQ( s.nested.x, 5 );
        EXPECT_EQ( s.nested.y, 0 );
    }
    {
        comma::csv::ascii_test::simple_struct s;
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii;
        ascii.get( s, "1,2,'c',hello,20110304T111111.1234", true );
        EXPECT_EQ( s.a, 1 );
        EXPECT_EQ( s.b, 2 );
        EXPECT_EQ( s.c, 'c' );
        EXPECT_EQ( s.s, "hello" );
        EXPECT_EQ( s.t, boost::posix_time::from_iso_string( "20110304T111111.1234" ) );
        EXPECT_EQ( s.nested.x, 0 );
        EXPECT_EQ( s.nested.y, 0 );
    }
    {
        comma::csv::ascii_test::simple_struct s;
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii;
        ascii.get( s, "1,2,'c',hello", true );
        EXPECT_EQ( s.a, 1 );
        EXPECT_EQ( s.b, 2 );
        EXPECT_EQ( s.c, 'c' );
        EXPECT_EQ( s.s, "hello" );
        EXPECT_EQ( s.t, boost::posix_time::not_a_date_time );
        EXPECT_EQ( s.nested.x, 0 );
        EXPECT_EQ( s.nested.y, 0 );
    }
    {
        comma::csv::ascii_test::simple_struct s;
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii;
        ascii.get( s, "1,2,'c'", true );
        EXPECT_EQ( s.a, 1 );
        EXPECT_EQ( s.b, 2 );
        EXPECT_EQ( s.c, 'c' );
        EXPECT_EQ( s.s, "" );
        EXPECT_EQ( s.t, boost::posix_time::not_a_date_time );
        EXPECT_EQ( s.nested.x, 0 );
        EXPECT_EQ( s.nested.y, 0 );
    }
    {
        comma::csv::ascii_test::simple_struct s;
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii;
        ascii.get( s, "1,2", true );
        EXPECT_EQ( s.a, 1 );
        EXPECT_EQ( s.b, 2 );
        EXPECT_EQ( s.c, 0 );
        EXPECT_EQ( s.s, "" );
        EXPECT_EQ( s.t, boost::posix_time::not_a_date_time );
        EXPECT_EQ( s.nested.x, 0 );
        EXPECT_EQ( s.nested.y, 0 );
    }
    {
        comma::csv::ascii_test::simple_struct s;
        comma::csv::ascii< comma::csv::ascii_test::simple_struct > ascii;
        ascii.get( s, "1", true );
        EXPECT_EQ( s.a, 1 );
        EXPECT_EQ( s.b, 0 );
        EXPECT_EQ( s.c, 0 );
        EXPECT_EQ( s.s, "" );
        EXPECT_EQ( s.t, boost::posix_time::not_a_date_time );
        EXPECT_EQ( s.nested.x, 0 );
        EXPECT_EQ( s.nested.y, 0 );
    }
}

TEST( csv, ascii_put )
{
    // todo
}

TEST( csv, ascii_put_string )
{
    typedef comma::csv::ascii_test::simple_struct value_t;
    typedef comma::csv::ascii< value_t > ascii_t;
    EXPECT_EQ( ascii_t().put( value_t{} ), "0,0,0,\"\",not-a-date-time,0,0" );
    EXPECT_EQ( ascii_t().put( value_t{1,2,3,"XXX"} ), "1,2,3,\"XXX\",not-a-date-time,0,0" );
    {
        comma::csv::options csv;
        csv.quote.reset();
        EXPECT_EQ( ascii_t( csv ).put( value_t{} ), "0,0,0,,not-a-date-time,0,0" );
        EXPECT_EQ( ascii_t( csv ).put( value_t{1,2,3,"XXX"} ), "1,2,3,XXX,not-a-date-time,0,0" );
    }
    {
        comma::csv::options csv;
        csv.quote = '#';
        EXPECT_EQ( ascii_t( csv ).put( value_t{} ), "0,0,0,##,not-a-date-time,0,0" );
        EXPECT_EQ( ascii_t( csv ).put( value_t{1,2,3,"XXX"} ), "1,2,3,#XXX#,not-a-date-time,0,0" );
    }
    // todo
}

TEST( csv, ascii_optional_element )
{
    {
        comma::csv::ascii_test::test_struct s;
        EXPECT_EQ( comma::join( comma::csv::names( s ), ',' ), "a,z,nested/x,nested/y" );
        comma::csv::ascii< comma::csv::ascii_test::test_struct > ascii;
        ascii.get( s, "1,2,3,4" ); // TODO fails on windows
        EXPECT_TRUE( bool( s.z ) );
        EXPECT_TRUE( bool( s.nested ) );
        EXPECT_EQ( s.a, 1 );
        EXPECT_EQ( *s.z, 2 );
        EXPECT_EQ( s.nested->x, 3 );
        EXPECT_EQ( s.nested->y, 4 );
    }
    {
        comma::csv::ascii_test::test_struct s;
        comma::csv::ascii< comma::csv::ascii_test::test_struct > ascii( ",,z" );
        ascii.get( s, "1,2,3" );
        EXPECT_TRUE( bool( s.z ) );
        EXPECT_FALSE( s.nested );
        EXPECT_EQ( *s.z, 3 );
    }
    {
        comma::csv::ascii_test::test_struct s;
        comma::csv::ascii< comma::csv::ascii_test::test_struct > ascii( "nested,z" );
        ascii.get( s, "1,2,3" );
        EXPECT_TRUE( bool( s.z ) );
        EXPECT_TRUE( bool( s.nested ) );
        EXPECT_EQ( *s.z, 3 );
        EXPECT_EQ( s.nested->x, 1 );
        EXPECT_EQ( s.nested->y, 2 );
    }
    {
        comma::csv::ascii_test::test_struct s;
        comma::csv::ascii< comma::csv::ascii_test::test_struct > ascii( ",nested" );
        ascii.get( s, "1,2,3" );
        EXPECT_FALSE( bool( s.z ) );
        EXPECT_TRUE( bool( s.nested ) );
        EXPECT_EQ( s.nested->x, 2 );
        EXPECT_EQ( s.nested->y, 3 );
    }
    {
        comma::csv::ascii_test::test_struct s;
        comma::csv::ascii< comma::csv::ascii_test::test_struct > ascii( "nested,,a" );
        ascii.get( s, "1,2,3,4" );
        EXPECT_FALSE( bool( s.z ) );
        EXPECT_TRUE( bool( s.nested ) );
        EXPECT_EQ( s.nested->x, 1 );
        EXPECT_EQ( s.nested->y, 2 );
        EXPECT_EQ( s.a, 4 );
    }
    {
        comma::csv::ascii_test::test_struct s;
        comma::csv::ascii< comma::csv::ascii_test::test_struct > ascii( ",x,y,a", ',', false );
        ascii.get( s, "1,2,3,4" );
        EXPECT_FALSE( bool( s.z ) );
        EXPECT_TRUE( bool( s.nested ) );
        EXPECT_EQ( s.nested->x, 2 );
        EXPECT_EQ( s.nested->y, 3 );
        EXPECT_EQ( s.a, 4 );
    }
    {
        comma::csv::ascii< comma::csv::ascii_test::test_struct > ascii;
        {
            comma::csv::ascii_test::test_struct s;
            ascii.get( s, "1,2,3,4" );
            EXPECT_TRUE( bool( s.z ) );
            EXPECT_TRUE( bool( s.nested ) );
            EXPECT_EQ( s.z, 2 );
            EXPECT_EQ( s.nested->x, 3 );
            EXPECT_EQ( s.nested->y, 4 );
        }
//         {
//             comma::csv::ascii_test::test_struct s;
//             ascii.get( s, "1,,3,4" );
//             EXPECT_FALSE( s.z );
//             EXPECT_TRUE( s.nested );
//             EXPECT_EQ( s.nested->x, 3 );
//             EXPECT_EQ( s.nested->y, 4 );
//         }
    }
    // todo: more testing
}

TEST( csv, ascii_optional_element_flags )
{
    using namespace comma::csv::ascii_test;
    {
        two_optionals sample; // first optional set in sample, only second given in input: second must be read
        sample.a = 5;
        comma::csv::ascii< two_optionals > ascii( "b", ',', true, sample );
        two_optionals s = ascii.get( std::string( "9" ) );
        ASSERT_TRUE( bool( s.a ) );
        EXPECT_EQ( *s.a, 5 );
        ASSERT_TRUE( bool( s.b ) );
        EXPECT_EQ( *s.b, 9 );
    }
    {
        two_optionals sample; // first optional set in sample, only first given in input: second must stay unset
        sample.a = 5;
        comma::csv::ascii< two_optionals > ascii( "a", ',', true, sample );
        two_optionals s = ascii.get( std::string( "7" ) );
        ASSERT_TRUE( bool( s.a ) );
        EXPECT_EQ( *s.a, 7 );
        EXPECT_FALSE( bool( s.b ) );
    }
    {
        comma::csv::ascii< optional_first > ascii( "a" ); // absent optional with several fields followed by a field
        optional_first s = ascii.get( std::string( "3" ) );
        EXPECT_FALSE( bool( s.nested ) );
        EXPECT_EQ( s.a, 3 );
    }
    {
        comma::csv::ascii< nested_optionals > ascii( "o/q,z" ); // optional inside optional
        nested_optionals s = ascii.get( std::string( "1,2" ) );
        ASSERT_TRUE( bool( s.o ) );
        EXPECT_FALSE( bool( s.o->p ) );
        EXPECT_EQ( s.o->q, 1 );
        ASSERT_TRUE( bool( s.z ) );
        EXPECT_EQ( *s.z, 2 );
    }
    {
        comma::csv::ascii< nested_optionals > ascii( "z,o/p" );
        nested_optionals s = ascii.get( std::string( "1,2" ) );
        ASSERT_TRUE( bool( s.o ) );
        ASSERT_TRUE( bool( s.o->p ) );
        EXPECT_EQ( *s.o->p, 2 );
        ASSERT_TRUE( bool( s.z ) );
        EXPECT_EQ( *s.z, 1 );
    }
}

TEST( csv, ascii_containers )
{
    {
        comma::csv::ascii_test::containers c;
        for( unsigned int i = 0; i < c.array.size(); ++i ) { c.array[i] = i; }
        comma::csv::ascii< comma::csv::ascii_test::containers > ascii;
        {
            std::string s;
            ascii.put( c, s );
            EXPECT_EQ( s, "0,1,2,3" );
        }
        {
            std::string s = "6,7,8,9";
            ascii.get( c, s );
            EXPECT_EQ( c.array[0], 6 );
            EXPECT_EQ( c.array[1], 7 );
            EXPECT_EQ( c.array[2], 8 );
            EXPECT_EQ( c.array[3], 9 );
        }
    }
    {
        comma::csv::ascii_test::vector_container v;
        v.vector.resize( 3 );
        for( unsigned int i = 0; i < v.vector.size(); ++i ) { v.vector[i] = i; }
        comma::csv::ascii< comma::csv::ascii_test::vector_container > ascii( "", ',', false, v );
        {
            std::string s;
            ascii.put( v, s );
            EXPECT_EQ( s, "0,1,2" );
        }
        {
            std::string s = "5,6,7";
            ascii.get( v, s );
            EXPECT_EQ( v.vector[0], 5 );
            EXPECT_EQ( v.vector[1], 6 );
            EXPECT_EQ( v.vector[2], 7 );
        }
    }
    {
        comma::csv::ascii_test::vector_container v;
        v.vector.resize( 3 );
        for( unsigned int i = 0; i < v.vector.size(); ++i ) { v.vector[i] = i; }
        comma::csv::ascii< comma::csv::ascii_test::vector_container > ascii( "vector[0],vector[1],vector[2]", ',', false, v );
        {
            std::string s;
            ascii.put( v, s );
            EXPECT_EQ( s, "0,1,2" );
        }
        {
            std::string s = "5,6,7";
            ascii.get( v, s );
            EXPECT_EQ( v.vector[0], 5 );
            EXPECT_EQ( v.vector[1], 6 );
            EXPECT_EQ( v.vector[2], 7 );
        }
    }
    {
        comma::csv::ascii_test::vector_container v;
        v.vector.resize( 3 );
        for( unsigned int i = 0; i < v.vector.size(); ++i ) { v.vector[i] = i; }
        comma::csv::ascii< comma::csv::ascii_test::vector_container > ascii( "vector[0],vector[2]", ',', false, v );
        {
            std::string s;
            ascii.put( v, s );
            EXPECT_EQ( s, "0,2" );
        }
        {
            std::string s = "5,6";
            ascii.get( v, s );
            EXPECT_EQ( v.vector[0], 5 );
            EXPECT_EQ( v.vector[1], 1 );
            EXPECT_EQ( v.vector[2], 6 );
        }
    }
    // todo: more tests
}

int main( int argc, char* argv[] )
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
