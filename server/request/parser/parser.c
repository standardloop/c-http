#include "../../../http.h"
#include <assert.h>
#include <errno.h>
#include <limits.h>
#include <standardloop/collections.h>
#include <standardloop/dynstring.h>
#include <standardloop/json.h>
#include <standardloop/logger.h>
#include <standardloop/util.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define ENTER_FUNC // Log(TRACE, "entering %s", __FUNCTION__);

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateStartStream(HTTPRequestParser *parser,
                                        HTTPRequest *request, char *buffer,
                                        size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateMethod(HTTPRequestParser *parser,
                                   HTTPRequest *request, char *buffer,
                                   size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStatePath(HTTPRequestParser *parser,
                                 HTTPRequest *request, char *buffer,
                                 size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateVersion(HTTPRequestParser *parser,
                                    HTTPRequest *request, char *buffer,
                                    size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateLineFeed(HTTPRequestParser *parser,
                                     HTTPRequest *request, char *buffer,
                                     size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateNewLine(HTTPRequestParser *parser,
                                    HTTPRequest *request, char *buffer,
                                    size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateHeaderKey(HTTPRequestParser *parser,
                                      HTTPRequest *request, char *buffer,
                                      size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateHeaderValue(HTTPRequestParser *parser,
                                        HTTPRequest *request, char *buffer,
                                        size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateLineFeedEnd(HTTPRequestParser *parser,
                                        HTTPRequest *request, char *buffer,
                                        size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateNewLineEnd(HTTPRequestParser *parser,
                                       HTTPRequest *request, char *buffer,
                                       size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateBodyFixed(HTTPRequestParser *parser,
                                      HTTPRequest *request, char *buffer,
                                      size_t buffer_len);

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateBodyChunked(HTTPRequestParser *parser,
                                        HTTPRequest *request, char *buffer,
                                        size_t buffer_len);
static enum HTTPRequestParserReturn
handleHTTPRequestParserStateEndStream(HTTPRequestParser *parser,
                                      HTTPRequest *request, char *buffer,
                                      size_t buffer_len);
// static enum HTTPRequestParserReturn
// handleHTTPRequestParserStateError(HTTPRequestParser *parser,
//                                   HTTPRequest *request, char *buffer,
//                                   size_t buffer_len);

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateHeaderKey(HTTPRequestParser *parser,
                                      HTTPRequest *request, char *buffer,
                                      size_t buffer_len);

static void httpRequestParserResetHolder(HTTPRequestParser *parser)
{
    parser->hold = 0;
    parser->hold_cursor = 0;
}

static void maintainHTTPRequestParserState(HTTPRequestParser *parser,
                                           enum HTTPRequestParserState state)
{
    assert(parser->state == state);
    // if we are maintaining state it means that we need to fill the buffer from
    // the beginning so we need to reset the cursor to 0
    parser->buffer_cursor = 0;
    parser->state = state;
}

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

#define HTTP_METHOD_MAX_LENGTH 7

extern char *HTTPMethodToStr(enum HTTPMethod method)
{
    switch (method)
    {
    case HTTPMethodGET:
        return "GET";
    case HTTPMethodHEAD:
        return "HEAD";
    case HTTPMethodPOST:
        return "POST";
    case HTTPMethodPUT:
        return "PUT";
    case HTTPMethodDELETE:
        return "DELETE";
    case HTTPMethodCONNECT:
        return "CONNECT";
    case HTTPMethodOPTIONS:
        return "OPTIONS";
    case HTTPMethodTRACE:
        return "TRACE";
    case HTTPMethodPATCH:
        return "PATCH";
    case HTTPMethodInit:
    default:
        return NULL;
    }
}

enum HTTPMethod HTTPStrToMethod(char *method)
{
    if (strcmp(method, "GET") == 0)
    {
        return HTTPMethodGET;
    }
    else if (strcmp(method, "HEAD") == 0)
    {
        return HTTPMethodHEAD;
    }
    else if (strcmp(method, "POST") == 0)
    {
        return HTTPMethodPOST;
    }
    else if (strcmp(method, "PUT") == 0)
    {
        return HTTPMethodPUT;
    }
    else if (strcmp(method, "DELETE") == 0)
    {
        return HTTPMethodDELETE;
    }
    else if (strcmp(method, "CONNECT") == 0)
    {
        return HTTPMethodCONNECT;
    }
    else if (strcmp(method, "OPTIONS") == 0)
    {
        return HTTPMethodOPTIONS;
    }
    else if (strcmp(method, "TRACE") == 0)
    {
        return HTTPMethodTRACE;
    }
    else if (strcmp(method, "PATCH") == 0)
    {
        return HTTPMethodPATCH;
    }
    return HTTPMethodInit;
}

extern HTTPRequestParser *
HTTPRequestParserInit(struct HttpRequestParserConfig config)
{
    HTTPRequestParser *parser = malloc(sizeof(HTTPRequestParser));
    if (parser == NULL)
    {
        Log(FATAL, "no memory for creating HTTPRequestParser");
        return NULL;
    }
    parser->config = config;

    parser->hold_linefeed_newline = NULL_CHAR;
    parser->state = HTTPRequestParserStateStartStream;
    parser->hold = NULL; // will allocate if need
    parser->buffer_cursor = 0;
    parser->hold_cursor = 0;

    parser->body.content_length_cursor = 0;
    parser->body.content_length = 0;
    parser->body.value = NULL;

    // holds a header key until the value is found.
    parser->header_key = NULL;
    return parser;
}

extern void HTTPRequestParserFree(HTTPRequestParser *parser)
{
    if (parser != NULL)
    {
        if (parser->hold != NULL)
        {
            DynStringFree(parser->hold);
        }
        if (parser->body.value != NULL)
        {
            free(parser->body.value);
        }
        if (parser->header_key != NULL)
        {
            free(parser->header_key);
        }
        free(parser);
    }
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateEndStream(HTTPRequestParser *parser,
                                      HTTPRequest *request, char *buffer,
                                      size_t buffer_len)
{
    // ENTER_FUNC
    assert(parser->state == HTTPRequestParserStateEndStream);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    // maybe can do request validation here?
    // or just final sanity checks
    return HTTPRequestParserReturnDone;
}

static void convertBodyToSpecificType(HTTPRequestParser *parser,
                                      HTTPRequest *request)
{
    if (parser == NULL || request == NULL)
    {
        return;
    }
    // fix me hardcode

    enum HTTPContentType type = StringToHTTPContentType(
        HashMapGetValueDirect(request->headers, "Content-Type"));
    if (type == CT_JSON)
    {
        request->body.value = StringToJSON((char *)parser->body.value,
                                           parser->body.content_length);
        request->body.type = CT_JSON;
        request->body.length = 0; // TODO

        // printf("------------------------\n");
        // JSONPrint(request->body.value);
        // printf("\n------------------------\n");
    }
    else
    {
        request->bail_resp_code = HTTPCodeUnsupportedMediaType;
    }
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateBodyFixed(HTTPRequestParser *parser,
                                      HTTPRequest *request, char *buffer,
                                      size_t buffer_len)
{
    assert(parser->state == HTTPRequestParserStateBodyFixed);
    assert(parser->body.value != NULL);
    assert(buffer[parser->buffer_cursor == NEWLINE_CHAR]);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }

    if (parser->buffer_cursor == buffer_len - 1)
    {
        parser->buffer_cursor = 0;
        maintainHTTPRequestParserState(parser, HTTPRequestParserStateBodyFixed);
        return HTTPRequestParserReturnHungry;
    }
    else
    {
        parser->buffer_cursor++;
    }

    while (parser->body.content_length > parser->body.content_length_cursor)
    {
        if (parser->buffer_cursor == buffer_len - 1)
        {
            parser->buffer_cursor = 0;
            maintainHTTPRequestParserState(parser,
                                           HTTPRequestParserStateBodyFixed);
            return HTTPRequestParserReturnHungry;
        }
        parser->body.value[parser->body.content_length_cursor] =
            buffer[parser->buffer_cursor];
        parser->buffer_cursor++;
        parser->body.content_length_cursor++;
    }

    // fill in request body now
    // TODO
    parser->body.value[parser->body.content_length] = NULL_CHAR;
    convertBodyToSpecificType(parser, request);

    // printf("------------------------\n");
    // printf("JOSH: %s\n", (char *)parser->body.value);
    // printf("------------------------\n");

    parser->state = HTTPRequestParserStateEndStream;
    return handleHTTPRequestParserStateEndStream(parser, request, buffer,
                                                 buffer_len);
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateBodyChunked(HTTPRequestParser *parser,
                                        HTTPRequest *request, char *buffer,
                                        size_t buffer_len)
{
    assert(parser->state == HTTPRequestParserStateBodyChunked);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    return 0;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateNewLineEnd(HTTPRequestParser *parser,
                                       HTTPRequest *request, char *buffer,
                                       size_t buffer_len)
{
    assert(parser->state == HTTPRequestParserStateNewLineEnd);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    if (parser->hold_linefeed_newline == NULL_CHAR)
    {
        if (buffer[parser->buffer_cursor] != NEWLINE_CHAR)
        {
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
    }
    else
    {
        if (parser->hold_linefeed_newline != NEWLINE_CHAR)
        {
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
    }

    bool found_chunked = false;
    bool found_content_length = false;
    Item *chunked_check = HashMapGet(request->headers, "Transfer-Encoding");
    Item *content_length = HashMapGet(request->headers, "Content-Length");
    if (chunked_check != NULL && chunked_check->value != NULL &&
        strcmp(chunked_check->value, "Chunked") == 0)
    {
        found_chunked = true;
    }
    // need one more && to check if the content_length is valid
    if (content_length != NULL && content_length->value != NULL)
    {
        found_content_length = true;
    }

    if (found_chunked && found_content_length)
    {
        request->bail_resp_code = HTTPCodeBadRequest;
        return HTTPRequestParserReturnError;
    }
    else if (found_chunked)
    {
        parser->state = HTTPRequestParserStateBodyChunked;
        return handleHTTPRequestParserStateBodyChunked(parser, request, buffer,
                                                       buffer_len);
    }
    else if (found_content_length)
    {
        char *endptr;
        errno = 0;

        long content_length_long =
            strtol(content_length->value, &endptr, 10); // Base 10

        if (endptr == content_length->value || *endptr != '\0')
        {
            Log(ERROR, "conten length is not a value number input");
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
        else if ((content_length_long == LONG_MAX ||
                  content_length_long == LONG_MIN) &&
                 errno == ERANGE)
        {
            Log(ERROR, "content length out of long range");
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
        else if (content_length_long > INT_MAX - 1 ||
                 content_length_long < INT_MIN)
        {
            Log(ERROR, "content length out of int range");
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
        else if (content_length_long < 0)
        {
            Log(ERROR, "content length must be greater than or equal to 0");
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }

        size_t content_length_final = (size_t)content_length_long;
        parser->body.content_length_cursor = 0;
        parser->body.content_length = content_length_final;
        parser->body.value =
            malloc(sizeof(uint8_t) * (parser->body.content_length + 1));
        if (parser->body.value == NULL)
        {
            Log(ERROR, "can't allocate enough memory for body");
            request->bail_resp_code = HTTPCodeServiceUnavailable;
            return HTTPRequestParserReturnError;
        }

        parser->state = HTTPRequestParserStateBodyFixed;
        return handleHTTPRequestParserStateBodyFixed(parser, request, buffer,
                                                     buffer_len);
    }
    else
    {
        parser->state = HTTPRequestParserStateEndStream;
        parser->hold_linefeed_newline = NULL_CHAR;
        return handleHTTPRequestParserStateEndStream(parser, request, buffer,
                                                     buffer_len);
    }
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateLineFeedEnd(HTTPRequestParser *parser,
                                        HTTPRequest *request, char *buffer,
                                        size_t buffer_len)
{
    assert(parser->state == HTTPRequestParserStateLineFeedEnd);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    if (parser->hold_linefeed_newline == NULL_CHAR)
    {
        if (buffer[parser->buffer_cursor] != CARRIAGE_CHAR)
        {
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
    }
    else
    {
        if (parser->hold_linefeed_newline != CARRIAGE_CHAR)
        {
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
    }

    if (parser->buffer_cursor == buffer_len - 1)
    {
        parser->hold_linefeed_newline = CARRIAGE_CHAR;
        return HTTPRequestParserReturnHungry;
    }
    parser->buffer_cursor++;
    if (buffer[parser->buffer_cursor] == NEWLINE_CHAR)
    {
        parser->state = HTTPRequestParserStateNewLineEnd;
        parser->hold_linefeed_newline = NULL_CHAR;
        return handleHTTPRequestParserStateNewLineEnd(parser, request, buffer,
                                                      buffer_len);
    }
    request->bail_resp_code = HTTPCodeBadRequest;
    return HTTPRequestParserReturnError;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateHeaderValue(HTTPRequestParser *parser,
                                        HTTPRequest *request, char *buffer,
                                        size_t buffer_len)
{
    // ENTER_FUNC
    assert(parser->state == HTTPRequestParserStateHeaderValue);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    size_t i = parser->buffer_cursor;
    // Log(DEBUG, "i: %d", (int)i);

    DynString *header_value = NULL;
    size_t header_value_cursor;
    if (parser->hold != NULL)
    {
        header_value = parser->hold;
        parser->hold = NULL;
        header_value_cursor = parser->hold_cursor;
    }
    else
    {
        header_value = DynStringDefaultInit();
        header_value_cursor = 0;
        if (header_value == NULL)
        {
            return HTTPRequestParserReturnError;
        }
        assert(buffer[i] == COLON_CHAR);
        i++;
        if (i == buffer_len - 1)
        {
            Log(FATAL, "TODO");
            maintainHTTPRequestParserState(parser,
                                           HTTPRequestParserStateHeaderValue);
            parser->hold = header_value;
            parser->hold_cursor = header_value_cursor;
            return HTTPRequestParserReturnHungry;
        }
        else
        {
            assert(buffer[i] == SPACE_CHAR);
            i++;
        }
    }

    while (ALWAYS)
    {
        // printchar(buffer[i]);
        if (buffer[i] == NULL_CHAR)
        {
            Log(FATAL, "TODO");
        }
        else if (header_value_cursor > parser->config.max_header_value_length)
        {
            DynStringFree(header_value);
            httpRequestParserResetHolder(parser);
            request->bail_resp_code = HTTPCodeRequestHeaderFieldsTooLarge;
            return HTTPRequestParserReturnError;
        }
        // -2 to save room for peaking
        else if (i == buffer_len - 2)
        {
            maintainHTTPRequestParserState(parser,
                                           HTTPRequestParserStateHeaderValue);
            DynStringAddCharAt(header_value, header_value_cursor, buffer[i]);
            header_value_cursor++;
            parser->hold = header_value;
            parser->hold_cursor = header_value_cursor;
            // save dynstring
            // Log(FATAL, "TODO");
            return HTTPRequestParserReturnHungry;
        }
        // this needs a lot of testing......
        else if (buffer[i] == CARRIAGE_CHAR)
        {
            if (request->headers == NULL)
            {
                request->headers = HashMapInitDefault();
                if (request->headers == NULL)
                {
                    Log(FATAL, "no memory for hashmap for headers TODO");
                }
            }

            Log(TRACE, "inserting into headers map... {%s: %s}",
                parser->header_key, header_value->value);
            HashMapInsert(request->headers, parser->header_key,
                          ItemInit(DynStringToCString(header_value),
                                   &SL_COLLECTIONS_TYPE_STRING,
                                   &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
            parser->header_key = NULL;
            DynStringFree(header_value);
            parser->buffer_cursor = i;
            parser->state = HTTPRequestParserStateHeaderKey;
            httpRequestParserResetHolder(parser);

            if (HashMapTotalEntriesCount(request->headers) >
                parser->config.max_header_count)
            {
                request->bail_resp_code = HTTPCodeRequestHeaderFieldsTooLarge;
                return HTTPRequestParserReturnError;
            }

            parser->state = HTTPRequestParserStateLineFeed;
            return handleHTTPRequestParserStateLineFeed(parser, request, buffer,
                                                        buffer_len);
        }
        DynStringAddCharAt(header_value, header_value_cursor, buffer[i]);
        i++;
        header_value_cursor++;
    }

    return HTTPRequestParserReturnError;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateHeaderKey(HTTPRequestParser *parser,
                                      HTTPRequest *request, char *buffer,
                                      size_t buffer_len)
{
    // ENTER_FUNC
    assert(parser->state == HTTPRequestParserStateHeaderKey);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    size_t i = parser->buffer_cursor;
    // Log(DEBUG, "i: %d", (int)i);

    DynString *header_key = NULL;
    size_t header_key_cursor;
    if (parser->hold != NULL)
    {
        header_key = parser->hold;
        parser->hold = NULL;
        header_key_cursor = parser->hold_cursor;
    }
    else
    {
        header_key = DynStringDefaultInit();
        header_key_cursor = 0;
        if (header_key == NULL)
        {
            return HTTPRequestParserReturnError;
        }
    }

    while (ALWAYS)
    {
        // printchar(buffer[i]);
        if (buffer[i] == NULL_CHAR)
        {
            Log(FATAL, "TODO");
        }
        else if (header_key_cursor > parser->config.max_header_key_length)
        {
            DynStringFree(header_key);
            httpRequestParserResetHolder(parser);
            request->bail_resp_code = HTTPCodeRequestHeaderFieldsTooLarge;
            return HTTPRequestParserReturnError;
        }
        else if (i == buffer_len - 1)
        {
            maintainHTTPRequestParserState(parser,
                                           HTTPRequestParserStateHeaderKey);
            DynStringAddCharAt(header_key, header_key_cursor, buffer[i]);
            header_key_cursor++;
            parser->hold = header_key;
            parser->hold_cursor = header_key_cursor;
            // save dynstring
            // Log(FATAL, "TODO");
            return HTTPRequestParserReturnHungry;
        }
        else if (buffer[i] == COLON_CHAR)
        {
            // Log(TRACE, "found colon after suspected header key");
            // DynStringPrint(header_key);
            // fflush(stdout);
            parser->header_key =
                DynStringToCString(header_key); // hold key in parser until we
                                                // have a value to match it with
            DynStringFree(header_key);
            parser->buffer_cursor = i;
            parser->state = HTTPRequestParserStateHeaderValue;
            httpRequestParserResetHolder(parser);
            return handleHTTPRequestParserStateHeaderValue(parser, request,
                                                           buffer, buffer_len);
        }
        DynStringAddCharAt(header_key, header_key_cursor, buffer[i]);
        i++;
        header_key_cursor++;
    }

    return HTTPRequestParserReturnError;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateNewLine(HTTPRequestParser *parser,
                                    HTTPRequest *request, char *buffer,
                                    size_t buffer_len)
{
    assert(parser->state == HTTPRequestParserStateNewLine);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    if (parser->hold_linefeed_newline == NULL_CHAR)
    {
        if (buffer[parser->buffer_cursor] != NEWLINE_CHAR)
        {
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
    }
    else
    {
        if (parser->hold_linefeed_newline != NEWLINE_CHAR)
        {
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
    }

    if (parser->buffer_cursor == buffer_len - 1)
    {
        parser->hold_linefeed_newline = NEWLINE_CHAR;
        return HTTPRequestParserReturnHungry;
    }
    parser->buffer_cursor++;
    if (buffer[parser->buffer_cursor] == CARRIAGE_CHAR)
    {
        parser->state = HTTPRequestParserStateLineFeedEnd;
        parser->hold_linefeed_newline = NULL_CHAR;
        return handleHTTPRequestParserStateLineFeedEnd(parser, request, buffer,
                                                       buffer_len);
    }
    else
    {
        parser->state = HTTPRequestParserStateHeaderKey;
        parser->hold_linefeed_newline = NULL_CHAR;
        return handleHTTPRequestParserStateHeaderKey(parser, request, buffer,
                                                     buffer_len);
    }
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateLineFeed(HTTPRequestParser *parser,
                                     HTTPRequest *request, char *buffer,
                                     size_t buffer_len)
{
    assert(parser->state == HTTPRequestParserStateLineFeed);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    if (parser->hold_linefeed_newline == NULL_CHAR)
    {
        if (buffer[parser->buffer_cursor] != CARRIAGE_CHAR)
        {
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
    }
    else
    {
        if (parser->hold_linefeed_newline != CARRIAGE_CHAR)
        {
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
    }

    if (parser->buffer_cursor == buffer_len - 1)
    {
        parser->hold_linefeed_newline = CARRIAGE_CHAR;
        return HTTPRequestParserReturnHungry;
    }
    parser->buffer_cursor++;
    if (buffer[parser->buffer_cursor] == NEWLINE_CHAR)
    {
        parser->state = HTTPRequestParserStateNewLine;
        parser->hold_linefeed_newline = NULL_CHAR;
        return handleHTTPRequestParserStateNewLine(parser, request, buffer,
                                                   buffer_len);
    }
    request->bail_resp_code = HTTPCodeBadRequest;
    return HTTPRequestParserReturnError;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateVersion(HTTPRequestParser *parser,
                                    HTTPRequest *request, char *buffer,
                                    size_t buffer_len)
{
    // ENTER_FUNC
    assert(parser->state == HTTPRequestParserStateVersion);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    size_t i = parser->buffer_cursor;

    DynString *version = NULL;
    size_t version_cursor;
    if (parser->hold != NULL)
    {
        version = parser->hold;
        parser->hold = NULL;
        version_cursor = parser->hold_cursor;
    }
    else
    {
        version = DynStringDefaultInit();
        version_cursor = 0;
        if (version == NULL)
        {
            return HTTPRequestParserReturnError;
        }
        assert(buffer[i] == SPACE_CHAR);
        i++;
    }

    // Log(DEBUG, "i: %d", (int)i);

    while (ALWAYS)
    {
        // printchar(buffer[i]);
        if (buffer[i] == NULL_CHAR)
        {
            Log(FATAL, "TODO");
        }
        else if (version_cursor > 8)
        {
            request->bail_resp_code = HTTPCodeBadRequest;
            return HTTPRequestParserReturnError;
        }
        else if (i == buffer_len - 1)
        {
            maintainHTTPRequestParserState(parser,
                                           HTTPRequestParserStateVersion);
            DynStringAddCharAt(version, version_cursor, buffer[i]);
            version_cursor++;
            parser->hold = version;
            parser->hold_cursor = version_cursor;
            // DynStringPrint(version);
            //  save dynstring
            Log(DEBUG, "i: %d", (int)i);
            Log(DEBUG, "buffer_len: %d", (int)buffer_len);
            Log(FATAL, "TODO");
            return HTTPRequestParserReturnHungry;
        }
        else if (buffer[i] == CARRIAGE_CHAR)
        {
            // DynStringPrint(version);
            // fflush(stdout);
            request->version = DynStringToCString(version);
            DynStringFree(version);
            parser->buffer_cursor = i;
            // Log(FATAL, "TODO");
            parser->state = HTTPRequestParserStateHeaderKey;
            httpRequestParserResetHolder(parser);

            if (!IsHTTPVersionValid(request->version, strlen(request->version)))
            {
                request->bail_resp_code = HTTPCodeBadRequest;
                return HTTPRequestParserReturnError;
            }

            parser->state = HTTPRequestParserStateLineFeed;
            return handleHTTPRequestParserStateLineFeed(parser, request, buffer,
                                                        buffer_len);
        }
        DynStringAddCharAt(version, version_cursor, buffer[i]);
        i++;
        version_cursor++;
    }
    return HTTPRequestParserReturnError;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStatePath(HTTPRequestParser *parser,
                                 HTTPRequest *request, char *buffer,
                                 size_t buffer_len)
{
    // ENTER_FUNC
    // printf("JOSH: %d\n", (int)buffer_len);
    assert(parser->state == HTTPRequestParserStatePath);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    size_t i = parser->buffer_cursor;

    DynString *path = NULL;
    size_t path_cursor;
    if (parser->hold != NULL)
    {
        path = parser->hold;
        parser->hold = NULL;
        path_cursor = parser->hold_cursor;
    }
    else
    {
        path = DynStringDefaultInit();
        path_cursor = 0;
        if (path == NULL)
        {
            return HTTPRequestParserReturnError;
        }
        assert(buffer[i] == SPACE_CHAR);
        i++;
    }
    // Log(DEBUG, "i: %d", (int)i);
    while (ALWAYS)
    {
        if (buffer[i] == NULL_CHAR)
        {
            Log(FATAL, "TODO");
        }
        else if (path_cursor > parser->config.max_path_length)
        {
            DynStringFree(path);
            request->bail_resp_code = HTTPCodeURITooLong;
            return HTTPRequestParserReturnError;
        }
        else if (i == buffer_len - 1)
        {
            maintainHTTPRequestParserState(parser, HTTPRequestParserStatePath);
            // maybe we can move this code down more?
            DynStringAddCharAt(path, path_cursor, buffer[i]);
            path_cursor++;
            parser->hold = path;
            parser->hold_cursor = path_cursor;
            return HTTPRequestParserReturnHungry;
        }
        else if (buffer[i] == SPACE_CHAR)
        {
            // Log(TRACE, "found space character after suspected path");
            request->full_path = DynStringToCString(path);

            // pass request in because we need to modify the bail response
            // code if have an issue
            HTTPRequestParseQueryParamsFromFullPath(request);

            DynStringFree(path);

            parser->buffer_cursor = i;

            httpRequestParserResetHolder(parser);
            parser->state = HTTPRequestParserStateVersion;
            return handleHTTPRequestParserStateVersion(parser, request, buffer,
                                                       buffer_len);
        }
        DynStringAddCharAt(path, path_cursor, buffer[i]);
        i++;
        path_cursor++;
    }
    return HTTPRequestParserReturnError;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateMethod(HTTPRequestParser *parser,
                                   HTTPRequest *request, char *buffer,
                                   size_t buffer_len)
{
    // ENTER_FUNC
    assert(parser->state == HTTPRequestParserStateMethod);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    size_t i = parser->buffer_cursor;

    DynString *method = NULL;
    size_t method_cursor;
    if (parser->hold != NULL)
    {
        method = parser->hold;
        parser->hold = NULL;
        method_cursor = parser->hold_cursor;
    }
    else
    {
        method = DynStringDefaultInit();
        method_cursor = 0;
        if (method == NULL)
        {
            return HTTPRequestParserReturnError;
        }
    }
    while (ALWAYS)
    {
        if (buffer[i] == NULL_CHAR)
        {
            Log(FATAL, "TODO");
        }
        else if (method_cursor > HTTP_METHOD_MAX_LENGTH)
        {
            request->bail_resp_code = HTTPCodeMethodNotAllowed;
            return HTTPRequestParserReturnError;
        }
        else if (i == buffer_len - 1)
        {
            maintainHTTPRequestParserState(parser, HTTPRequestParserStatePath);
            parser->hold = method;
            parser->hold_cursor = method_cursor;
            return HTTPRequestParserReturnHungry;
        }
        else if (buffer[i] == SPACE_CHAR)
        {
            // Log(TRACE, "found space character after suspected method");
            request->method = HTTPStrToMethod(DynStringToCString(method));
            if (request->method == HTTPMethodInit)
            {
                Log(FATAL, "TODO");
            }
            parser->buffer_cursor = i;
            DynStringFree(method);
            parser->state = HTTPRequestParserStatePath;
            httpRequestParserResetHolder(parser);
            return handleHTTPRequestParserStatePath(parser, request, buffer,
                                                    buffer_len);
        }
        DynStringAddCharAt(method, method_cursor, buffer[i]);
        i++;
        method_cursor++;
    }

    return HTTPRequestParserReturnError;
}

static enum HTTPRequestParserReturn
handleHTTPRequestParserStateStartStream(HTTPRequestParser *parser,
                                        HTTPRequest *request, char *buffer,
                                        size_t buffer_len)
{
    // ENTER_FUNC
    assert(parser->state == HTTPRequestParserStateStartStream);
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len <= 0)
    {
        return HTTPRequestParserReturnError;
    }

    parser->state = HTTPRequestParserStateMethod;
    return handleHTTPRequestParserStateMethod(parser, request, buffer,
                                              buffer_len);
}

extern enum HTTPRequestParserReturn
HTTPRequestParserParse(HTTPRequestParser *parser, HTTPRequest *request,
                       char *buffer, size_t buffer_len)
{
    // ENTER_FUNC
    if (parser == NULL || request == NULL || buffer == NULL || buffer_len == 0)
    {
        return HTTPRequestParserReturnError;
    }
    // printBuffer(buffer, buffer_len);
    // fflush(stdout);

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
    else if (parser->state == HTTPRequestParserStateVersion)
    {
        return handleHTTPRequestParserStateVersion(parser, request, buffer,
                                                   buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateLineFeed)
    {
        return handleHTTPRequestParserStateLineFeed(parser, request, buffer,
                                                    buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateNewLine)
    {
        return handleHTTPRequestParserStateNewLine(parser, request, buffer,
                                                   buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateHeaderKey)
    {
        return handleHTTPRequestParserStateHeaderKey(parser, request, buffer,
                                                     buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateHeaderValue)
    {
        return handleHTTPRequestParserStateHeaderValue(parser, request, buffer,
                                                       buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateLineFeedEnd)
    {
        return handleHTTPRequestParserStateLineFeedEnd(parser, request, buffer,
                                                       buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateNewLineEnd)
    {
        return handleHTTPRequestParserStateNewLineEnd(parser, request, buffer,
                                                      buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateBodyFixed)
    {
        return handleHTTPRequestParserStateBodyFixed(parser, request, buffer,
                                                     buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateBodyChunked)
    {
        return handleHTTPRequestParserStateBodyChunked(parser, request, buffer,
                                                       buffer_len);
    }
    else if (parser->state == HTTPRequestParserStateEndStream)
    {
        return handleHTTPRequestParserStateEndStream(parser, request, buffer,
                                                     buffer_len);
    }

    return HTTPRequestParserReturnError;
}
