// This file is part of comma, a generic and flexible library
// Copyright (c) 2026 Vsevolod Vlaskine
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
// 4. Additionally, source code from this repository produced after 2022
//    must not be used in training or test datasets for training language
//    models and/or automated code generation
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

/// @author vsevolod vlaskine

#include <atomic>
#include <memory>
#include <thread>
#include <boost/asio.hpp>
#include "../../application/command_line_options.h"
#include "../../application/signal_flag.h"
#include "../../base/exception.h"
#include "../../io/select.h"
#include "../../io/serial.h"

void usage( bool verbose = false )
{
    std::cerr << R"(
read data on stdin, write to a serial port; asynchronously read
data from the serial port, output to stdout

usage: io-serial <port> [<options>]
       e.g: io-serial /dev/ttyUSB0

options
    --baudrate=<rate>; default=115200
    --no-stdin; don't read stdin, only read from the serial port
    --no-stdout; only read stdin and write to the serial port
    --size,--input-size,-s=<bytes>; default=0; if non-zero, input on stdin is
                                    binary records of given size, otherwise
                                    input is line-based
    --skip-empty-lines; do not forward empty lines to serial
    --verbose,-v: more output

examples
    send lines from stdin, output whatever the device responds
        echo hello | io-serial /dev/ttyUSB0
    only listen to the device
        io-serial /dev/ttyUSB0 --no-stdin
    send 16-byte binary records
        cat records.bin | io-serial /dev/ttyUSB0 --size=16 --no-stdout
)" << std::endl;
    exit( 0 );
}

std::atomic< bool > done{false};
static bool verbose{false};

static void read_and_output( comma::io::serial::port& port, const comma::signal_flag& is_shutdown )
{
    comma::io::select select;
    select.read().add( port.fd() );
    std::vector< char > buf( 65536 );
    const boost::posix_time::time_duration timeout = boost::posix_time::milliseconds( 100 ); // to check done and is_shutdown
    while( !done && !is_shutdown && std::cout.good() )
    {
        if( select.wait( timeout ) == 0 || !select.read().ready( port.fd() ) ) { continue; }
        std::size_t count = port.read_some( &buf[0], buf.size() );
        if( count == 0 ) { if( verbose ) { comma::say() << "serial port closed" << std::endl; } break; }
        std::cout.write( &buf[0], count );
        std::cout.flush();
    }
}

static int read_and_output_safely( comma::io::serial::port& port, const comma::signal_flag& is_shutdown )
{
    try { read_and_output( port, is_shutdown ); return 0; }
    catch( std::exception& ex ) { comma::say() << "reading from serial port: " << ex.what() << std::endl; }
    catch( ... ) { comma::say() << "reading from serial port: unknown exception" << std::endl; }
    done = true;
    return 1;
}

int main( int argc, char** argv )
{
    try
    {
        comma::command_line_options options( argc, argv, usage );
        comma::signal_flag is_shutdown;
        bool no_stdin = options.exists( "--no-stdin" );
        bool no_stdout = options.exists( "--no-stdout" );
        COMMA_ASSERT_BRIEF( !no_stdin || !no_stdout, "--no-stdin and --no-stdout are mutually exclusive; got both" );
        verbose = options.exists( "--verbose,-v" );
        const std::vector< std::string >& unnamed = options.unnamed( "--no-stdin,--no-stdout,--skip-empty-lines,--verbose,-v", "-.+" );
        unsigned int baudrate = options.value( "--baudrate", 115200 );
        COMMA_ASSERT_BRIEF( !unnamed.empty(), "please specify <port>; e.g: io-serial /dev/ttyUSB0" );
        comma::io::serial::port port( unnamed[0], baudrate );
        if( verbose ) { comma::say() << "opened " << unnamed[0] << " at baud rate " << baudrate << std::endl; }
        if( no_stdin ) { return read_and_output_safely( port, is_shutdown ); }
        std::unique_ptr< std::thread > reading;
        if( !no_stdout ) { reading = std::make_unique< std::thread >( [&]() { read_and_output_safely( port, is_shutdown ); } ); }
        std::vector< char > buf( options.value( "--input-size,--size,-s", 0 ) );
        bool is_binary = !buf.empty();
        bool skip_empty_lines = options.exists( "--skip-empty-lines" );
        while( !is_shutdown && !done && std::cin.good() )
        {
            if( is_binary )
            {
                std::cin.read( &buf[0], buf.size() );
                if( std::cin.gcount() <= 0 ) { break; }
                COMMA_ASSERT_BRIEF( std::cin.gcount() == int( buf.size() ), "expected " << buf.size() << " bytes; got only " << std::cin.gcount() );
                port.write( &buf[0], buf.size() );
            }
            else
            {
                std::string s;
                static const char* eol = "\n";
                if( !std::getline( std::cin, s ) ) { break; }
                port.write( &s[0], s.size() );
                if( s.size() > 0 || !skip_empty_lines ) { port.write( eol, 1 ); }
            }
        }
        bool ok = !done; // done already set means reading thread failed
        done = true;
        if( reading && reading->joinable() ) { reading->join(); }
        return ok ? 0 : 1;
    }
    catch( std::exception& ex ) { comma::say() << ex.what() << std::endl; }
    catch( ... ) { comma::say() << "unknown exception" << std::endl; }
    return 1;
}
