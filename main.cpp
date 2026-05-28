#include "gmock/gmock.h"
#include "baseball.cpp"

int main() {
	::testing::InitGoogleMock();
	return RUN_ALL_TESTS();
}