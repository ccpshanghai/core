// Copyright © 2026 CCP ehf.

// A static object frees tracked memory while the process exits.
//
// Static objects are destroyed in the reverse order of their construction. s_owner is constructed
// before main() makes a tracked allocation, so if that allocation is the one that constructs the
// tracking mutex, the mutex's destructor runs first and s_owner's destructor then locks it. bionic
// aborts when a destroyed mutex is locked; ThreadSanitizer reports it on the other platforms.

#include "CcpCore.h"

#include <cstdio>

const char* g_moduleName = "CcpMemoryFreeAtExitTest";

namespace
{

struct Owner
{
	void* tracked = nullptr;
	void* alignedTracked = nullptr;

	~Owner()
	{
		CCPFreeWithTracking( tracked );
		CCPAlignedFreeWithTracking( alignedTracked );
		std::puts( "freed at exit" );
	}
};

Owner s_owner;

}

int main()
{
	s_owner.tracked = CCPMallocWithTracking( 64, "FreeAtExit", __FILE__, __LINE__ );
	s_owner.alignedTracked = CCPAlignedMallocWithTracking( 64, 32, "FreeAtExit", __FILE__, __LINE__ );
	return s_owner.tracked && s_owner.alignedTracked ? 0 : 1;
}
