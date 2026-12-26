// Copyright © 2026 CCP ehf.

// A host program that replaces the global operator new and delete with the tracked allocation
// functions, as exefile does on macOS and Linux (CCP_MEMORY_REPLACE_OPERATOR_NEW). There the
// replacement also serves CcpCore's own allocations, so a tracked allocation function that uses
// operator new to set itself up calls itself.

#include "CcpCore.h"

#include <cstdio>
#include <new>
#include <string>
#include <vector>

const char* g_moduleName = "CcpMemoryOperatorNewTest";

namespace
{

size_t s_allocations = 0;

void* Allocate( size_t size )
{
	++s_allocations;
	return CCPMallocWithTracking( size, "OperatorNew", __FILE__, __LINE__ );
}

}

void* operator new( size_t size )
{
	void* p = Allocate( size );
	if( !p )
	{
		throw std::bad_alloc();
	}
	return p;
}

void* operator new[]( size_t size )
{
	return operator new( size );
}

void* operator new( size_t size, const std::nothrow_t& ) noexcept
{
	return Allocate( size );
}

void* operator new[]( size_t size, const std::nothrow_t& ) noexcept
{
	return Allocate( size );
}

void operator delete( void* p ) noexcept
{
	CCPFreeWithTracking( p );
}

void operator delete[]( void* p ) noexcept
{
	CCPFreeWithTracking( p );
}

void operator delete( void* p, size_t ) noexcept
{
	CCPFreeWithTracking( p );
}

void operator delete[]( void* p, size_t ) noexcept
{
	CCPFreeWithTracking( p );
}

namespace
{

// Allocates before main() and frees after it.
std::vector<std::string> s_names( 4, std::string( 100, 'x' ) );

}

int main()
{
	const size_t before = s_allocations;
	s_names.emplace_back( 200, 'y' );
	if( before == 0 || s_allocations == before )
	{
		std::puts( "the replaced operator new was not used" );
		return 1;
	}
	std::printf( "%zu allocations through the replaced operator new\n", s_allocations );
	return 0;
}
