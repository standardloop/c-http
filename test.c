#include <assert.h>
#include <standardloop/testing.h>
#include <stdio.h>
#include <stdlib.h>

#include "./http.h"

int main(void)
{
    TestingInit();
    TestCaseVerify(true, "Test", 1);
    TestingTearDown();
    return EXIT_SUCCESS;
}
