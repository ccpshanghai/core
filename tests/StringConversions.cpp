// Copyright © 2025 CCP ehf.

#include "gtest/gtest.h"
#include "CcpMemory.h"
#include "StringConversions.h"
#include "blns.h"

class StringConversionTest : public testing::TestWithParam<std::string_view>{};

TEST_P(StringConversionTest, ConvertingStringsTwiceLeavesThemUnchanged)
{
	const auto input = GetParam();
	auto expected = input;
#if __APPLE__
	// macOS conversion routines do not preserve byte order marks, so adjust our expectations
	if (input.size() >= 3 && input[0] == '\xef' && input[1] == '\xbb' && input[2] == '\xbf')
	{
		expected.remove_prefix(3);
	}
#endif

	const auto wideConverted = UTF8ToWide(input.data());
	const auto utf8Converted = WideToUTF8(wideConverted);

	EXPECT_EQ(expected.data(), utf8Converted);
}

INSTANTIATE_TEST_SUITE_P(StringConversions, StringConversionTest, testing::ValuesIn(s_BigListOfNaughtyStrings));

namespace
{
// Returns by how many bytes the process's resident memory grows over many calls of `convert`.
template <typename Convert>
int64_t ResidentGrowth( Convert convert )
{
	const auto run = [&convert]( int count ) {
		size_t converted = 0;
		for( int i = 0; i < count; ++i )
		{
			converted += convert().size();
		}
		return converted;
	};

	// Let the allocator reach its steady state first
	EXPECT_GT( run( 32 ), 0u );
	CcpProcessMemoryInfo before;
	EXPECT_TRUE( CcpGetProcessMemoryInfo( before ) );
	EXPECT_GT( run( 1024 ), 0u );
	CcpProcessMemoryInfo after;
	EXPECT_TRUE( CcpGetProcessMemoryInfo( after ) );
	return static_cast<int64_t>( after.workingSetSize ) - static_cast<int64_t>( before.workingSetSize );
}

// 1024 leaked copies of this many characters are at least 64 MB
constexpr size_t LEAK_TEST_LENGTH = 64 * 1024;
constexpr int64_t LEAK_TEST_LIMIT = 16 * 1024 * 1024;
}

TEST( StringConversions, UTF8ToWideDoesNotLeak )
{
	const std::string input( LEAK_TEST_LENGTH, 'a' );
	EXPECT_LT( ResidentGrowth( [&input] { return UTF8ToWide( input ); } ), LEAK_TEST_LIMIT );
}

TEST( StringConversions, WideToUTF8DoesNotLeak )
{
	const std::wstring input( LEAK_TEST_LENGTH, L'a' );
	EXPECT_LT( ResidentGrowth( [&input] { return WideToUTF8( input ); } ), LEAK_TEST_LIMIT );
}
