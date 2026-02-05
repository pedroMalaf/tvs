////////////////////////////////////////////
//
// ISEL - System Virtualization Techniques
// Autumn/Winter 2025/26
//
// Coursework Assignment #1
//

#include "ftests.h"
#include <stdio.h>

#include "chuta.h"
#include "somecode.h"

void test_add() {
	
	int res = add(2, 2);
	
	CH_ASSERT(res == 4);
}

void test_sub() {
	
	int res = sub(5, 2);
	
	CH_ASSERT(res == 3);
}

void test_strsize() {
	
	size_t size = strsize("ISEL");
	
	CH_ASSERT(size == 4);
}

void test_add_msg() {
	
	int res = add(2, 2);
	
	CH_ASSERT_MSG(res == 4,"A");
}

void test_sub_msg() {
	
	int res = sub(5, 2);
	
	CH_ASSERT_MSG(res == 3,"B");
}

void test_strsize_msg() {
	
	size_t size = strsize("ISEL");
	
	CH_ASSERT_MSG(size == 4,"C");
}
