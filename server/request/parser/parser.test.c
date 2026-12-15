#include "../../../http.h"
#include <standardloop/collections.h>
#include <standardloop/testing.h>
#include <stdbool.h>
#include <string.h>

#define DEFAULT_PARSER_CONFIG                                 \
    (struct HttpRequestParserConfig)                          \
    {                                                         \
        .request_buffer_size = 1024, .max_path_length = 2000, \
    }

static void testSimpleGETRequest()
{
    char *buffer =
        StringInit("GET / HTTP/1.1\r\nHost: localhost:8080\r\nUser-Agent: curl/"
                   "8.7.1\r\nAccept: */*\r\n\r\n");
    TestCaseVerify(true, "Ensure simple_request is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer);

    HTTPRequest *request_obj = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request_obj != NULL);

    HTTPRequestParser *parser = HTTPRequestParserInit(DEFAULT_PARSER_CONFIG);
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request_obj, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is done",
                   parser_return == HTTPRequestParserReturnDone);

    TestCaseVerify(true, "ensure http request method is GET",
                   request_obj->method == HTTPMethodGET);
    TestCaseVerify(false, "ensure http request port is 8080",
                   request_obj->port == 8080);
    TestCaseVerify(true, "ensure http request full_path is /",
                   request_obj->full_path != NULL &&
                       strcmp(request_obj->full_path, "/") == 0);
    TestCaseVerify(true, "ensure http request version is 1.1",
                   request_obj->version &&
                       strcmp(request_obj->version, "HTTP/1.1") == 0);
    TestCaseVerify(
        true, "Ensure host header is correct",
        request_obj->headers != NULL &&
            strcmp("localhost:8080",
                   HashMapGet(request_obj->headers, "Host")->value) == 0);
    TestCaseVerify(
        true, "Ensure user agent header is correct",
        request_obj->headers != NULL &&
            strcmp("curl/8.7.1",
                   HashMapGet(request_obj->headers, "User-Agent")->value) == 0);
    HTTPRequestParserFree(parser);
    HTTPRequestFree(request_obj);
}

// since the buffer is usually only 1024 set by BUFFER_SIZE
// we need to do a reload
[[maybe_unused]] static void testLongPath()
{
    char *buffer = StringInit(
        "GET "
        "/aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa HTTP/1.1\r\nHost: "
        "localhost:8080\r\nUser-Agent: curl/"
        "8.7.1\r\nAccept: */*\r\n\r\n");
    TestCaseVerify(true, "Ensure simple_request is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer);
    printf("%d\n\n", (int)buffer_len);

    HTTPRequest *request_obj = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request_obj != NULL);

    HTTPRequestParser *parser = HTTPRequestParserInit(DEFAULT_PARSER_CONFIG);
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request_obj, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is done",
                   parser_return == HTTPRequestParserReturnDone);

    TestCaseVerify(true, "ensure http request method is GET",
                   request_obj->method == HTTPMethodGET);
    TestCaseVerify(false, "ensure http request port is 8080",
                   request_obj->port == 8080);
    TestCaseVerify(true, "ensure http request full_path is /",
                   request_obj->full_path != NULL &&
                       strcmp(request_obj->path, "/") == 0);
    TestCaseVerify(true, "ensure http request version is 1.1",
                   request_obj->version &&
                       strcmp(request_obj->version, "HTTP/1.1") == 0);
    TestCaseVerify(
        true, "Ensure host header is correct",
        request_obj->headers != NULL &&
            strcmp("localhost:8080",
                   HashMapGet(request_obj->headers, "Host")->value) == 0);
    TestCaseVerify(
        true, "Ensure user agent header is correct",
        request_obj->headers != NULL &&
            strcmp("curl/8.7.1",
                   HashMapGet(request_obj->headers, "User-Agent")->value) == 0);
    HTTPRequestParserFree(parser);
    HTTPRequestFree(request_obj);
}

extern void TestHTTPRequestParser()
{
    testSimpleGETRequest();
    // testLongPath();
}
