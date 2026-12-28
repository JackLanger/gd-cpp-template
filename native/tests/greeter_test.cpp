#include "don/greeter.h"
#include <gtest/gtest.h>

TEST(Greeter, IncludesTheProvidedName)
{
	EXPECT_EQ(don::greet("Ada"), "Hello, Ada! Greetings from C++.");
}

TEST(Greeter, PreservesUtf8)
{
	EXPECT_EQ(don::greet("Zoë 世界"), "Hello, Zoë 世界! Greetings from C++.");
}
