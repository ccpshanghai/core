// Copyright © 2025 CCP ehf.

#include "StringConversions.h"
#import <Foundation/Foundation.h>

// Built without ARC. Each conversion has its own pool, because the file functions call these on
// threads that have none, where autoreleased objects are never freed.

std::wstring UTF8ToWide( const char* utf8String )
{
	@autoreleasepool
	{
		NSString* str = [[[NSString alloc] initWithBytes:utf8String length:strlen( utf8String ) encoding:NSUTF8StringEncoding] autorelease];
		NSData* data = [str dataUsingEncoding: CFStringConvertEncodingToNSStringEncoding( kCFStringEncodingUTF32LE )];
		return std::wstring( static_cast<const wchar_t*>( [data bytes] ), [data length] / sizeof(wchar_t) );
	}
}

std::string WideToUTF8( const wchar_t* wideString )
{
	@autoreleasepool
	{
		NSString* str = [[[NSString alloc] initWithBytes:wideString length:wcslen( wideString ) * sizeof(wchar_t) encoding:NSUTF32LittleEndianStringEncoding] autorelease];
		NSData* data = [str dataUsingEncoding: CFStringConvertEncodingToNSStringEncoding( kCFStringEncodingUTF8 )];
		return std::string( static_cast<const char*>( [data bytes] ), [data length] );
	}
}
