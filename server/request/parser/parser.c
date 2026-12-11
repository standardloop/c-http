#include "../../../http.h"
#include "standardloop/util.h"
#include <assert.h>
#include <standardloop/dynstring.h>
#include <standardloop/logger.h>
#include <stdio.h>

[[maybe_unused]] static void printchar(unsigned char c)
{
    switch (c)
    {
    case SPACE_CHAR:
        printf("␣");
        break;
    case '\n':
        printf("\\n");
        break;
    case '\r':
        printf("\\r");
        break;
    case '\t':
        printf("\\t");
        break;
    default:
        if ((c < 0x20) || (c > 0x7f))
        {
            printf("\\%03o", (unsigned char)c);
        }
        else
        {
            printf("%c", c);
        }
        break;
    }
}

[[maybe_unused]] static void printBuffer(char *buffer, size_t buffer_len)
{
    for (size_t i = 0; i < buffer_len; i++)
    {
        printchar(buffer[i]);
    }
}

extern char *HTTPMethodToStr(enum HTTPMethod method)
{
    switch (method)
    {
    case HTTPGET:
        return "GET";
    case HTTPHEAD:
        return "HEAD";
    case HTTPPOST:
        return "POST";
    case HTTPPUT:
        return "PUT";
    case HTTPDELETE:
        return "DELETE";
    case HTTPCONNECT:
        return "CONNECT";
    case HTTPOPTIONS:
        return "OPTIONS";
    case HTTPTRACE:
        return "TRACE";
    case HTTPPATCH:
        return "PATCH";
    case HTTPFAKE:
    default:
        return NULL;
    }
}

enum HTTPMethod HTTPStrToMethod(char *method)
{
    if (strcmp(method, "GET") == 0)
    {
        return HTTPGET;
    }
    else if (strcmp(method, "HEAD") == 0)
    {
        return HTTPHEAD;
    }
    else if (strcmp(method, "POST") == 0)
    {
        return HTTPPOST;
    }
    else if (strcmp(method, "PUT") == 0)
    {
        return HTTPPUT;
    }
    else if (strcmp(method, "DELETE") == 0)
    {
        return HTTPDELETE;
    }
    else if (strcmp(method, "CONNECT") == 0)
    {
        return HTTPCONNECT;
    }
    else if (strcmp(method, "OPTIONS") == 0)
    {
        return HTTPOPTIONS;
    }
    else if (strcmp(method, "TRACE") == 0)
    {
        return HTTPTRACE;
    }
    else if (strcmp(method, "PATCH") == 0)
    {
        return HTTPPATCH;
    }
    return HTTPFAKE;
}

HTTPRequestParser *HTTPRequestParserInit()
{
    HTTPRequestParser *parser = malloc(sizeof(HTTPRequestParser));
    if (parser == NULL)
    {
        Log(FATAL, "no memory for creating HTTPRequestParser");
        return NULL;
    }
    parser->state = HTTPRequestParserStateStartStream;
    parser->hold = NULL; // will allocate if need
    parser->buffer_cursor = 0;
    parser->hold_cursor = 0;
    return parser;
}

// this function is useless but serves as documenation
static void maintainHTTPRequestParserState(HTTPRequestParser *parser,
                                           enum HTTPRequestParserState state)
{
    parser->state = state;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStatePath(HTTPRequestParser *parser,
                                 HTTPRequest *request, char *buffer,
                                 size_t buffer_len)
{
    assert(parser->state == HTTPRequestParserStatePath);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    DynString *path = DynStringDefaultInit();
    if (path == NULL)
    {
        return HTTPRequestParserReturnError;
    }

    size_t i = parser->buffer_cursor;
    Log(DEBUG, "i: %d", (int)i);
    assert(buffer[i] == SPACE_CHAR);
    i++;
    while (ALWAYS)
    {
        if (buffer[i] == NULL_CHAR)
        {
            Log(FATAL, "TODO");
        }
        else if (i == buffer_len - 1)
        {
            maintainHTTPRequestParserState(parser, HTTPRequestParserStatePath);
            parser->hold = path;
            // save dynstring
            // Log(FATAL, "TODO");
            return HTTPRequestParserReturnHungry;
        }
        else if (buffer[i] == SPACE_CHAR)
        {
            Log(TRACE, "found space character after suspected path");
            request->path = DynStringToCString(path);
            free(path); // only free the dynstring not the string inside it
            parser->buffer_cursor = i;
            // Log(FATAL, "TODO");
            parser->state = HTTPRequestParserStateVersion;
            // return handleHTTPRequestParserStatePath(parser, request, buffer,
            //                                         buffer_len);
            return HTTPRequestParserReturnError;
        }
        DynStringAddCharAt(path, i, buffer[i]);
        i++;
    }

    return HTTPRequestParserReturnError;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateMethod(HTTPRequestParser *parser,
                                   HTTPRequest *request, char *buffer,
                                   size_t buffer_len)
{
    assert(parser->state == HTTPRequestParserStateMethod);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    DynString *method = DynStringDefaultInit();
    if (method == NULL)
    {
        return HTTPRequestParserReturnError;
    }

    size_t i = 0;
    while (ALWAYS)
    {
        if (buffer[i] == NULL_CHAR)
        {
            Log(FATAL, "TODO");
        }
        else if (i == buffer_len - 1)
        {
            maintainHTTPRequestParserState(parser,
                                           HTTPRequestParserStateMethod);
            // save dynstring
            return HTTPRequestParserReturnHungry;
        }
        else if (buffer[i] == SPACE_CHAR)
        {
            Log(TRACE, "found space character after suspected method");
            request->method = HTTPStrToMethod(DynStringToCString(method));
            if (request->method == HTTPFAKE)
            {
                Log(FATAL, "TODO");
            }
            // DynStringPrint(method);
            parser->buffer_cursor = i;
            // fflush(stdout);
            DynStringFree(method);
            // Log(FATAL, "TODO");
            parser->state = HTTPRequestParserStatePath;
            return handleHTTPRequestParserStatePath(parser, request, buffer,
                                                    buffer_len);
        }
        DynStringAddCharAt(method, i, buffer[i]);
        i++;
    }

    return HTTPRequestParserReturnError;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateStartStream(HTTPRequestParser *parser,
                                        HTTPRequest *request, char *buffer,
                                        size_t buffer_len)
{
    assert(parser->state == HTTPRequestParserStateStartStream);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len <= 0)
    {
        return HTTPRequestParserReturnError;
    }
    printBuffer(buffer, buffer_len);
    fflush(stdout);
    // return HTTPRequestParserReturnError;

    parser->state = HTTPRequestParserStateMethod;
    return handleHTTPRequestParserStateMethod(parser, request, buffer,
                                              buffer_len);
}

extern enum HTTPRequestParserReturn
HTTPRequestParserParse(HTTPRequestParser *parser, HTTPRequest *request,
                       char *buffer, size_t buffer_len)
{
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    parser->buffer_cursor = 0;
    if (parser->state == HTTPRequestParserStateStartStream)
    {
        return handleHTTPRequestParserStateStartStream(parser, request, buffer,
                                                       buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateMethod)
    {
        return handleHTTPRequestParserStateMethod(parser, request, buffer,
                                                  buffer_len);
    }
    else if (parser->state == HTTPRequestParserStatePath)
    {
        return handleHTTPRequestParserStatePath(parser, request, buffer,
                                                buffer_len);
    }
    // else if (parser->state == HTTPRequestParserStatePath)
    // {
    //     return handleHTTPRequestParserStateStartStream(parser, request,
    //     buffer,
    //                                                    buffer_len);
    // }

    return HTTPRequestParserReturnError;
}
