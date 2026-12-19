#include <assert.h>
#include <standardloop/testing.h>
#include <stdio.h>
#include <stdlib.h>

#include <standardloop/logger.h>
#include <standardloop/util.h>

#include "./http.h"

int main(void)
{
    TestingInit();
    TestHTTPRequestParser();
    TestHTTPRequestParseQueryParamsFromFullPath();
    TestIsHTTPVersionValid();
    TestHTTPContentTypes();
    TestHTTPCodes();
    TestingTearDown();

    return EXIT_SUCCESS;
}
