#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h> // write() close()

#include <standardloop/logger.h>
#include <standardloop/util.h>

#include "../../http.h"

char *generateResponseDate();
HashMap *generateDefaultResponseHeaders();
// char *headersToString(HashMap *);

#define DATE_BUFFER_SIZE 100

char *generateResponseDate()
{
    char *date_string = malloc(sizeof(char) * DATE_BUFFER_SIZE);
    if (date_string == NULL)
    {
        return NULL;
    }
    time_t now = time(0);
    struct tm tm = *gmtime(&now);
    strftime(date_string, sizeof(char) * DATE_BUFFER_SIZE,
             "%a, %d %b %Y %H:%M:%S GMT", &tm);

    return date_string;
}

//
// HashMap *generateDefaultResponseHeaders()
// {
//     HashMap *response_headers = DefaultHashMapInit();
//
//     // Date: <day-name>, <day> <month> <year> <hour>:<minute>:<second> GMT
//     JSONValue *date_for_header_obj = JSONValueInit(
//         STRING_t, generateResponseDate(), QuickAllocatedString("Date"));
//     HashMapInsert(response_headers, date_for_header_obj);
//
//     // Server header TODO: add flag to disable this
//     JSONValue *server_header_obj =
//         JSONValueInit(STRING_t, QuickAllocatedString("cerver/0.0.1 (macOS)"),
//                       QuickAllocatedString("Server"));
//     HashMapInsert(response_headers, server_header_obj);
//
//     // Content-Type: text/plain FIXME: HARDCODED
//     JSONValue *content_header_obj =
//         JSONValueInit(STRING_t, QuickAllocatedString("text/plain"),
//                       QuickAllocatedString("Content-Type"));
//     HashMapInsert(response_headers, content_header_obj);
//
//     return response_headers;
// }

// char *headersToString(HashMap *headers)
// {
//     return NULL;
// }

void FreeHttpResponse(HTTPResponse *response)
{
    if (response != NULL)
    {
        // if (response->headers != NULL)
        // {
        //     FreeHashMap(response->headers);
        // }

        free(response);
    }
}

HTTPResponse *CreateHttpResponse()
{
    HTTPResponse *response = malloc(sizeof(HTTPResponse));
    if (response == NULL)
    {
        return NULL;
    }
    response->response_code = 0;
    response->version = NULL;
    response->body = NULL;
    // response->headers = generateDefaultResponseHeaders();
    if (response->headers == NULL)
    {
        // FIXME
        Log(ERROR, "couldn't allocate memory for response headers");
    }

    return response;
}

char *HttpResponseToString(HTTPResponse *resp)
{

    // "HTTP/1.1 200 OK\nContent-Type: text/plain\nContent-Length: 6\n\nHello!";

    if (resp == NULL)
    {
        return NULL;
    }
    size_t resp_as_string_size =
        4 + 1 + 3 + 1 + 3 + 1 + 1; // 14 // HTTP/1.1 XXX \0
    char *resp_as_string = malloc(sizeof(char) * resp_as_string_size);
    if (resp_as_string == NULL)
    {
        return NULL;
    }
    size_t chars_written = 0;
    resp_as_string[chars_written] = 'H';
    chars_written++;
    resp_as_string[chars_written] = 'T';
    chars_written++;
    resp_as_string[chars_written] = 'T';
    chars_written++;
    resp_as_string[chars_written] = 'P';
    chars_written++;
    resp_as_string[chars_written] = FORWARDLASH_CHAR;
    chars_written++;
    resp_as_string[chars_written] = resp->version[0];
    chars_written++;
    resp_as_string[chars_written] = resp->version[1];
    chars_written++;
    resp_as_string[chars_written] = resp->version[2];
    chars_written++;
    resp_as_string[chars_written] = SPACE_CHAR;
    chars_written++;

    char *status_code_as_str =
        HTTPStatusCodeToString(resp->response_code, false);
    if (status_code_as_str == NULL)
    {
        free(resp_as_string);
        return NULL;
    }
    for (size_t i = 0; i < 3; i++)
    {
        resp_as_string[chars_written] = status_code_as_str[i];
        chars_written++;
    }
    resp_as_string[chars_written] = SPACE_CHAR;
    chars_written++;

    // Status code phrase
    char *status_code_phrase =
        HTTPStatusCodeToString(resp->response_code, true);
    if (status_code_phrase == NULL)
    {
        free(resp_as_string);
        return NULL;
    }
    size_t status_code_phrase_size =
        strlen(status_code_phrase) + 1; // +1 for \n
    resp_as_string_size += status_code_phrase_size;
    resp_as_string = realloc(resp_as_string, resp_as_string_size);
    CopyStringCanary(resp_as_string, status_code_phrase, chars_written);
    chars_written += status_code_phrase_size - 1;
    resp_as_string[chars_written] = NEWLINE_CHAR;
    chars_written++;

    // Headers
    //     char *headers_as_string = headersToString(resp->headers);
    //     if (headers_as_string == NULL)
    //     {
    //         free(resp_as_string);
    //         return NULL;
    //     }
    //
    //     size_t headers_as_string_size = strlen(headers_as_string) + 1; // +1
    //     for \n resp_as_string_size += headers_as_string_size; resp_as_string
    //     = realloc(resp_as_string, resp_as_string_size);
    //     CopyStringCanary(resp_as_string, headers_as_string, chars_written);
    //     chars_written += headers_as_string_size - 1;
    //     resp_as_string[chars_written] = NEWLINE_CHAR;
    chars_written++;

    // BODY
    size_t body_size = strlen(resp->body) + 1; // +1 for \0
    resp_as_string_size += body_size;
    resp_as_string = realloc(resp_as_string, resp_as_string_size);
    CopyStringCanary(resp_as_string, resp->body, chars_written);
    chars_written += body_size - 1;
    resp_as_string[chars_written] = NULL_CHAR;
    chars_written++;
    return resp_as_string;
}
