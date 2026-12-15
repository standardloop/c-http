#include "../../../http.h"
#include <_time.h>
#include <assert.h>
#include <standardloop/collections.h>
#include <standardloop/dynstring.h>
#include <standardloop/logger.h>
#include <standardloop/testing.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

static void simpleTest()
{
    HTTPRequest *request_obj = HTTPRequestInit();
    TestCaseVerify(true, "ensure request_obj is not NULL", request_obj != NULL);
    char *full_path = StringInit("/users/42/orders?status=open&page=2");
    TestCaseVerify(true, "ensure full_path is not NULL", full_path != NULL);
    request_obj->full_path = full_path;
    HTTPRequestParseQueryParamsFromFullPath(request_obj);
    TestCaseVerify(true, "ensure query_params are not NULL",
                   request_obj->query_params != NULL);
    TestCaseVerify(
        true, "ensure query_params status has a value of open",
        HashMapGet(request_obj->query_params, "status") != NULL &&
            strcmp(HashMapGet(request_obj->query_params, "status")->value,
                   "open") == 0);
    TestCaseVerify(
        true, "ensure query_params page has a value of 2",
        HashMapGet(request_obj->query_params, "page") != NULL &&
            strcmp(HashMapGet(request_obj->query_params, "page")->value, "2") ==
                0);

    HTTPRequestFree(request_obj);
}

static void noQueryParams()
{
    HTTPRequest *request_obj = HTTPRequestInit();
    TestCaseVerify(true, "ensure request_obj is not NULL", request_obj != NULL);
    char *full_path = StringInit("/users/42/orders/");
    TestCaseVerify(true, "ensure full_path is not NULL", full_path != NULL);
    request_obj->full_path = full_path;
    HTTPRequestParseQueryParamsFromFullPath(request_obj);
    TestCaseVerify(
        true, "ensure query_params are NULL because there are non in the path",
        request_obj->query_params == NULL);

    HTTPRequestFree(request_obj);
}

extern void TestHTTPRequestParseQueryParamsFromFullPath()
{
    simpleTest();
    noQueryParams();
}
