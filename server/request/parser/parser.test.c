#include "../../../http.h"
#include <standardloop/collections.h>
#include <standardloop/testing.h>
#include <stdbool.h>
#include <string.h>

#include <stdio.h>
#include <string.h>

#define ASSERT_HEADER(key, expected_val)                                \
    TestCaseVerify(true, "ensure header " key " is correct",            \
                   request->headers != NULL &&                          \
                       strcmp(HashMapGet(request->headers, key)->value, \
                              expected_val) == 0);

typedef struct
{
    const char *data;
    size_t total_len;
    size_t offset;
    size_t chunk_size;
    char *buf; // chunk_size + 1 bytes
} ChunkIter;

// Returns 0 on success, -1 on bad argument or allocation failure.
static int chunkIterInit(ChunkIter *it, const char *data, size_t chunk_size)
{
    if (chunk_size == 0)
        return -1;

    it->buf = malloc(chunk_size + 1);
    if (!it->buf)
        return -1;

    it->data = data;
    it->total_len = strlen(data);
    it->offset = 0;
    it->chunk_size = chunk_size;
    return 0;
}

static void chunkIterFree(ChunkIter *it)
{
    free(it->buf);
    it->buf = NULL;
}

// Returns the next NUL-terminated chunk, or NULL when finished.
// The returned pointer is only valid until the next call.
static const char *chunkIterNext(ChunkIter *it)
{
    if (it->offset >= it->total_len)
        return NULL;

    size_t remaining = it->total_len - it->offset;
    size_t len = remaining < it->chunk_size ? remaining : it->chunk_size;

    memcpy(it->buf, it->data + it->offset, len);
    it->buf[len] = '\0';
    it->offset += len;

    return it->buf;
}

#define CLEANUP_CHUNKED_TEST       \
    chunkIterFree(&it);            \
    free(buffer);                  \
    HTTPRequestParserFree(parser); \
    HTTPRequestFree(request);

#define CLEANUP_NON_CHUNKED_TEST   \
    free(buffer);                  \
    HTTPRequestParserFree(parser); \
    HTTPRequestFree(request);

static void testSimpleGETRequest()
{
    char *buffer =
        StringInit("GET / HTTP/1.1\r\nHost: localhost:8080\r\nUser-Agent: curl/"
                   "8.7.1\r\nAccept: */*\r\n\r\n");
    TestCaseVerify(true, "Ensure simple_request is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer) + 1;

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    HTTPRequestParser *parser =
        HTTPRequestParserInit(HTTP_REQUEST_PARSER_DEFAULT_CONFIG);
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is done",
                   parser_return == HTTPRequestParserReturnDone);

    TestCaseVerify(true, "ensure http request method is GET",
                   request->method == HTTPMethodGET);
    TestCaseVerify(false, "ensure http request port is 8080",
                   request->port == 8080);
    TestCaseVerify(true, "ensure http request full_path is /",
                   request->full_path != NULL &&
                       strcmp(request->full_path, "/") == 0);
    TestCaseVerify(true, "ensure http request version is 1.1",
                   request->version &&
                       strcmp(request->version, "HTTP/1.1") == 0);

    ASSERT_HEADER("Host", "localhost:8080");
    ASSERT_HEADER("User-Agent", "curl/8.7.1");

    CLEANUP_NON_CHUNKED_TEST
}

static void testPathIsTooLong()
{
    char *buffer = StringInit(
        "GET "
        "/aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa HTTP/1.1\r\nHost: "
        "localhost:8080\r\nUser-Agent: curl/"
        "8.7.1\r\nAccept: */*\r\n\r\n");
    TestCaseVerify(true, "Ensure long buffer is not NULL", buffer != NULL);

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    // set max_path to be 20 to test if parser will return an error and set bail
    // to 414
    HTTPRequestParser *parser =
        HTTPRequestParserInit((struct HttpRequestParserConfig){
            .request_buffer_size = 1024,
            .max_path_length = 20,
        });
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return;
    ChunkIter it;
    chunkIterInit(&it, buffer, parser->config.request_buffer_size - 1);

    const char *chunk;
    // int i = 0;
    while ((chunk = chunkIterNext(&it)) != NULL)
    {
        parser_return = HTTPRequestParserParse(parser, request, (char *)chunk,
                                               strlen(chunk));
        if (parser_return != HTTPRequestParserReturnError)
        {
            exit(1);
        }
        TestCaseVerify(true, "ensure parser returns an error",
                       parser_return == HTTPRequestParserReturnError);
        TestCaseVerify(true,
                       "ensure http request has a correct bail status code",
                       request->bail_resp_code == HTTPCodeURITooLong);
        break;
        // i++;
    }
    CLEANUP_CHUNKED_TEST
}

static void testLongPath()
{
    // 2048 a chars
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
        "aaaaaaaaaaaaaaaaaaa HTTP/1.1\r\nHost: "
        "localhost:8080\r\nUser-Agent: curl/"
        "8.7.1\r\nAccept: */*\r\n\r\n");

    TestCaseVerify(true, "Ensure long buffer is not NULL", buffer != NULL);

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    HTTPRequestParser *parser = HTTPRequestParserInit(
        (struct HttpRequestParserConfig){.request_buffer_size = 1024,
                                         .max_path_length = 34464,
                                         .max_header_key_length = 256,
                                         .max_header_value_length = 8192,
                                         .max_headers_total_length = 65536,
                                         .max_header_count = 100});
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return;
    ChunkIter it;
    chunkIterInit(&it, buffer, parser->config.request_buffer_size - 1);

    const char *chunk;
    int i = 0;
    // 2126 bytes total
    while ((chunk = chunkIterNext(&it)) != NULL)
    {
        parser_return = HTTPRequestParserParse(parser, request, (char *)chunk,
                                               strlen(chunk));
        if (i == 0)
        {
            TestCaseVerify(true, "ensure after chunk 0, parser returns hungry",
                           parser_return == HTTPRequestParserReturnHungry);
        }
        else if (i == 1)
        {
            TestCaseVerify(true, "ensure after chunk 1, parser returns hungry",
                           parser_return == HTTPRequestParserReturnHungry);
        }
        else if (i == 2)
        {
            TestCaseVerify(true, "ensure after chunk 2, parser returns done",
                           parser_return == HTTPRequestParserReturnDone);
        }
        i++;
    }
    TestCaseVerify(true, "ensure http request method is GET",
                   request->method == HTTPMethodGET);
    TestCaseVerify(false, "ensure http request port is 8080",
                   request->port == 8080);
    TestCaseVerify(
        true, "ensure http request full_path is /'a' * 2048",
        request->full_path != NULL &&
            strcmp(
                request->full_path,
                "/aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                "aaa") == 0);
    TestCaseVerify(true, "ensure http request version is 1.1",
                   request->version &&
                       strcmp(request->version, "HTTP/1.1") == 0);
    ASSERT_HEADER("Host", "localhost:8080");
    ASSERT_HEADER("User-Agent", "curl/8.7.1");

    CLEANUP_CHUNKED_TEST
}

static void testInValidVersionLowercase()
{
    // invalid version, http is lowercase instead of UPPERCASE
    char *buffer =
        StringInit("GET / http/1.1\r\nHost: localhost:8080\r\nUser-Agent: curl/"
                   "8.7.1\r\nAccept: */*\r\n\r\n");
    TestCaseVerify(true, "Ensure simple_request is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer) + 1;

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    HTTPRequestParser *parser =
        HTTPRequestParserInit(HTTP_REQUEST_PARSER_DEFAULT_CONFIG);
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is error",
                   parser_return == HTTPRequestParserReturnError);
    TestCaseVerify(true, "ensure http request is 404",
                   request->bail_resp_code == HTTPCodeBadRequest);

    CLEANUP_NON_CHUNKED_TEST
}

static void testInValidVersionTooLong()
{
    // invalid version, version is too long
    char *buffer = StringInit("GET / httttpppppp/////1111.1111\r\nHost: "
                              "localhost:8080\r\nUser-Agent: curl/"
                              "8.7.1\r\nAccept: */*\r\n\r\n");
    TestCaseVerify(true, "Ensure simple_request is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer) + 1;

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    HTTPRequestParser *parser =
        HTTPRequestParserInit(HTTP_REQUEST_PARSER_DEFAULT_CONFIG);
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is error",
                   parser_return == HTTPRequestParserReturnError);
    TestCaseVerify(true, "ensure http request is 400",
                   request->bail_resp_code == HTTPCodeBadRequest);

    CLEANUP_NON_CHUNKED_TEST
}

static void testInvalidVersion()
{
    testInValidVersionLowercase();
    testInValidVersionTooLong();
}

static void testTooManyHeaders()
{
    char *buffer = StringInit(
        "GET / HTTP/1.1\r\nHost: "
        "localhost:8080\r\nUser-Agent: curl/"
        "8.7.1\r\nAccept: */*\r\nfoo1: bar\r\nfoo2: bar\r\nfoo2: bar\r\n\r\n");
    TestCaseVerify(true, "Ensure simple_request is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer) + 1;

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    HTTPRequestParser *parser = HTTPRequestParserInit(
        (struct HttpRequestParserConfig){.request_buffer_size = 1024,
                                         .max_path_length = 2000,
                                         .max_header_key_length = 256,
                                         .max_header_value_length = 8192,
                                         .max_headers_total_length = 65536,
                                         .max_header_count = 3});
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is error",
                   parser_return == HTTPRequestParserReturnError);
    TestCaseVerify(true, "ensure http request is 431",
                   request->bail_resp_code ==
                       HTTPCodeRequestHeaderFieldsTooLarge);

    CLEANUP_NON_CHUNKED_TEST
}

static void testHeaderKeyTooLong()
{
    char *buffer = StringInit(
        "GET / HTTP/1.1\r\nHost: "
        "localhost:8080\r\nUser-Agent: curl/"
        "8.7.1\r\nAccept: */*\r\nthisheaderistoolongthisheaderistoolong: "
        "bar\r\n\r\n");
    TestCaseVerify(true, "Ensure simple_request is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer) + 1;

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    HTTPRequestParser *parser = HTTPRequestParserInit(
        (struct HttpRequestParserConfig){.request_buffer_size = 1024,
                                         .max_path_length = 2000,
                                         .max_header_key_length = 10,
                                         .max_header_value_length = 8192,
                                         .max_headers_total_length = 65536,
                                         .max_header_count = 100});
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is error",
                   parser_return == HTTPRequestParserReturnError);
    TestCaseVerify(true, "ensure http request is 431",
                   request->bail_resp_code ==
                       HTTPCodeRequestHeaderFieldsTooLarge);

    CLEANUP_NON_CHUNKED_TEST
}

static void testHeaderValueTooLong()
{
    char *buffer = StringInit("GET / HTTP/1.1\r\nHost: "
                              "localhost:8080\r\nUser-Agent: curl/"
                              "8.7.1\r\nAccept: */*\r\nkey: "
                              "thisvalueistoolongthisvalueistoolong\r\n\r\n");
    TestCaseVerify(true, "Ensure simple_request is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer) + 1;

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    HTTPRequestParser *parser = HTTPRequestParserInit(
        (struct HttpRequestParserConfig){.request_buffer_size = 1024,
                                         .max_path_length = 2000,
                                         .max_header_key_length = 256,
                                         .max_header_value_length = 20,
                                         .max_headers_total_length = 65536,
                                         .max_header_count = 100});
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is error",
                   parser_return == HTTPRequestParserReturnError);
    TestCaseVerify(true, "ensure http request is 431",
                   request->bail_resp_code ==
                       HTTPCodeRequestHeaderFieldsTooLarge);

    CLEANUP_NON_CHUNKED_TEST
}

static void testAnotherGETRequest()
{
    char *buffer = StringInit(
        "GET /api/v2/users/42/orders?status=shipped&sort=date_desc&limit=25 "
        "HTTP/1.1\r\n"
        "Host: localhost:8080\r\n"
        "User-Agent: curl/8.7.1\r\n"
        "Accept: application/json\r\n"
        "Accept-Language: en-US,en;q=0.9\r\n"
        "Accept-Encoding: gzip, deflate\r\n"
        "Authorization: Bearer "
        "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.e30.abc123\r\n"
        "Cache-Control: no-cache\r\n"
        "Connection: keep-alive\r\n"
        "X-Request-ID: 7f3c2a9e-5b1d-4e8a-9c6f-0d2b4a8e1f37\r\n"
        "\r\n");
    TestCaseVerify(true, "Ensure buffer is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer) + 1;

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    HTTPRequestParser *parser =
        HTTPRequestParserInit(HTTP_REQUEST_PARSER_DEFAULT_CONFIG);
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is done",
                   parser_return == HTTPRequestParserReturnDone);

    TestCaseVerify(true, "ensure http request method is GET",
                   request->method == HTTPMethodGET);
    TestCaseVerify(false, "ensure http request port is 8080",
                   request->port == 8080);
    TestCaseVerify(
        true, "ensure http request full_path is correct",
        request->full_path != NULL &&
            strcmp(request->full_path,
                   "/api/v2/users/42/"
                   "orders?status=shipped&sort=date_desc&limit=25") == 0);
    TestCaseVerify(true, "ensure http request version is 1.1",
                   request->version &&
                       strcmp(request->version, "HTTP/1.1") == 0);

    ASSERT_HEADER("Host", "localhost:8080");
    ASSERT_HEADER("User-Agent", "curl/8.7.1");
    ASSERT_HEADER("Accept", "application/json");
    ASSERT_HEADER("Accept-Language", "en-US,en;q=0.9");
    ASSERT_HEADER("Accept-Encoding", "gzip, deflate");
    ASSERT_HEADER("Authorization",
                  "Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.e30.abc123");
    ASSERT_HEADER("Cache-Control", "no-cache");
    ASSERT_HEADER("Connection", "keep-alive");
    ASSERT_HEADER("X-Request-ID", "7f3c2a9e-5b1d-4e8a-9c6f-0d2b4a8e1f37");

    CLEANUP_NON_CHUNKED_TEST
}

static void testSimplePOSTRequest()
{
    char *buffer =
        StringInit("POST /api/v2/users/42/orders HTTP/1.1\r\n"
                   "Host: localhost:8080\r\n"
                   "Content-Type: application/json\r\n"
                   "Content-Length: 49\r\n\r\n"
                   "{\"product_id\":1001,\"quantity\":3,\"currency\":\"USD\"}");
    TestCaseVerify(true, "Ensure buffer is not NULL", buffer != NULL);

    size_t buffer_len = strlen(buffer) + 1;

    HTTPRequest *request = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request != NULL);

    HTTPRequestParser *parser =
        HTTPRequestParserInit(HTTP_REQUEST_PARSER_DEFAULT_CONFIG);
    TestCaseVerify(true, "Ensure HTTPRequestParserInit returns non NULL",
                   parser != NULL);

    enum HTTPRequestParserReturn parser_return =
        HTTPRequestParserParse(parser, request, buffer, buffer_len);

    TestCaseVerify(true, "ensure parser_return is done",
                   parser_return == HTTPRequestParserReturnDone);

    TestCaseVerify(true, "ensure http request method is POST",
                   request->method == HTTPMethodPOST);
    TestCaseVerify(false, "ensure http request port is 8080",
                   request->port == 8080);
    TestCaseVerify(true, "ensure http request full_path is correct",
                   request->full_path != NULL &&
                       strcmp(request->full_path, "/api/v2/users/42/orders") ==
                           0);
    TestCaseVerify(true, "ensure http request version is 1.1",
                   request->version &&
                       strcmp(request->version, "HTTP/1.1") == 0);

    ASSERT_HEADER("Host", "localhost:8080");
    ASSERT_HEADER("Content-Type", "application/json");
    ASSERT_HEADER("Content-Length", "49");

    TestCaseVerify(true, "ensure body is not NULL",
                   request->body.value != NULL);

    CLEANUP_NON_CHUNKED_TEST
}

static void testHeadersErrors()
{
    testHeaderKeyTooLong();
    testHeaderValueTooLong();
    testTooManyHeaders();
}

static void testErrors()
{
    // 414 URI too long
    testPathIsTooLong();

    // 400 Bad Request
    testInvalidVersion();

    // 431 Request Header Fields Too Large
    testHeadersErrors();
}

static void testParserShouldBeHappy()
{
    testSimpleGETRequest();
    testLongPath();
    testAnotherGETRequest();
    testSimplePOSTRequest();
}

extern void TestHTTPRequestParser()
{
    testErrors();
    testParserShouldBeHappy();
}
