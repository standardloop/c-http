#include "../../../http.h"
#include <standardloop/collections.h>
#include <standardloop/testing.h>
#include <stdbool.h>
#include <string.h>

#include <stdio.h>
#include <string.h>

#define DEFAULT_PARSER_CONFIG                                 \
    (struct HttpRequestParserConfig)                          \
    {                                                         \
        .request_buffer_size = 1024, .max_path_length = 2000, \
    }

// test helper functions to mimic the read
#define CHUNK_SIZE 1023

typedef struct
{
    const char *data;
    size_t total_len;
    size_t offset;
    char buf[CHUNK_SIZE + 1];
} ChunkIter;

static void chunkIterInit(ChunkIter *it, const char *data)
{
    it->data = data;
    it->total_len = strlen(data);
    it->offset = 0;
}

static const char *chunkIterNext(ChunkIter *it)
{
    if (it->offset >= it->total_len)
    {
        return NULL;
    }

    size_t remaining = it->total_len - it->offset;
    size_t len = remaining < CHUNK_SIZE ? remaining : CHUNK_SIZE;

    memcpy(it->buf, it->data + it->offset, len);
    it->buf[len] = '\0';
    it->offset += len;

    return it->buf;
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

static void testPathIsTooLong()
{
    char *buffer = StringInit(
        "GET "
        "/aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa HTTP/1.1\r\nHost: "
        "localhost:8080\r\nUser-Agent: curl/"
        "8.7.1\r\nAccept: */*\r\n\r\n");
    TestCaseVerify(true, "Ensure long buffer is not NULL", buffer != NULL);

    HTTPRequest *request_obj = HTTPRequestInit();
    TestCaseVerify(true, "Ensure HTTPRequestInit returns non NULL",
                   request_obj != NULL);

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
    chunkIterInit(&it, buffer);

    const char *chunk;
    // int i = 0;
    while ((chunk = chunkIterNext(&it)) != NULL)
    {
        parser_return = HTTPRequestParserParse(parser, request_obj,
                                               (char *)chunk, strlen(chunk));
        if (parser_return != HTTPRequestParserReturnError)
        {
            exit(1);
        }
        TestCaseVerify(true, "ensure parser returns an error",
                       parser_return == HTTPRequestParserReturnError);
        TestCaseVerify(true,
                       "ensure http request has a correct bail status code",
                       request_obj->bail_resp_code == HTTPCodeURITooLong);
        break;
        // i++;
    }
    free(buffer);
    HTTPRequestParserFree(parser);
    HTTPRequestFree(request_obj);
}

static void testLongPath()
{
    // char *buffer = StringInit(
    //     "GET "
    //     "/aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    //     "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa HTTP/1.1\r\nHost: "
    //     "localhost:8080\r\nUser-Agent: curl/"
    //     "8.7.1\r\nAccept: */*\r\n\r\n");
}

static void testErrors()
{
    // 414
    testPathIsTooLong();
}

static void testParserShouldBeHappy()
{
    testSimpleGETRequest();
    testLongPath();
}

extern void TestHTTPRequestParser()
{
    testErrors();
    testParserShouldBeHappy();
}
