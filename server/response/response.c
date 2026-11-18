#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h> // write() close()

#include <standardloop/collections.h>
#include <standardloop/logger.h>
#include <standardloop/util.h>

#include "../../http.h"

const char *BAD_GATEWAY_STRING =
    "HTTP/1.1 503 Bad Gateway\nServer: c-http/v0.0.0\nContent-Type: "
    "text/plain\nContent-Length: 3\n\n503";
const char *NOT_FOUND_STRING =
    "HTTP/1.1 404 Not Found\nServer: c-http/v0.0.0\nContent-Type: "
    "text/plain\nContent-Length: 3\n\n404";
const char *BAD_REQUEST_STRING =
    "HTTP/1.1 400 Bad Request\nServer: c-http/v0.0.0\nContent-Type: "
    "text/plain\nContent-Length: 3\n\n400";
const char *METHOD_NOT_SUPP_STRING =
    "HTTP/1.1 405 Method Not Allowed \nServer: c-http/v0.0.0\nContent-Type: "
    "text/plain\nContent-Length: 3\n\n405";

char *generateResponseDate();
ComplexHashMap *generateDefaultResponseHeaders();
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

// TODO: null checks
ComplexHashMap *generateDefaultResponseHeaders()
{
    ComplexHashMap *response_headers = ComplexHashMapInitDefault();
    Item *key = NULL;
    Item *value = NULL;

    // Date: <day-name>, <day> <month> <year> <hour>:<minute>:<second> GMT
    key = ItemInit(QuickAllocatedString("Date"), &SL_COLLECTIONS_TYPE_STRING,
                   &ItemValueStringOperations);
    value = ItemInit(generateResponseDate(), &SL_COLLECTIONS_TYPE_STRING,
                     &ItemValueStringOperations);
    ComplexHashMapInsert(response_headers, key, value);

    // Server header TODO: add flag to disable this
    key = ItemInit(QuickAllocatedString("Sever"), &SL_COLLECTIONS_TYPE_STRING,
                   &ItemValueStringOperations);
    value = ItemInit(QuickAllocatedString("cerver/0.0.1 (macOS)"),
                     &SL_COLLECTIONS_TYPE_STRING, &ItemValueStringOperations);
    ComplexHashMapInsert(response_headers, key, value);

    // Content-Type: text/plain FIXME: HARDCODED
    key = ItemInit(QuickAllocatedString("Content-Type"),
                   &SL_COLLECTIONS_TYPE_STRING, &ItemValueStringOperations);
    value = ItemInit(QuickAllocatedString("text/plain"),
                     &SL_COLLECTIONS_TYPE_STRING, &ItemValueStringOperations);
    ComplexHashMapInsert(response_headers, key, value);

    return response_headers;
}

// hmm
char *headersToString(ComplexHashMap *map)
{
    if (map == NULL)
    {
        // errno = EINVAL;
        return NULL;
    }
    size_t obj_as_string_size = 1; // "\0"
    char *obj_as_string = malloc(sizeof(char) * obj_as_string_size);
    if (obj_as_string == NULL)
    {
        return NULL;
    }
    obj_as_string[0] = NULL_CHAR;

    size_t chars_written = 0;

    u_int64_t entry_count = 0;
    for (u_int64_t i = 0; i < ((ComplexHashMap *)map)->capacity; i++)
    {
        ComplexHashMapItem *map_entry = ((ComplexHashMap *)map)->entries[i];
        bool needs_newline = false;

        while (map_entry != NULL)
        {
            char *entry_key = ItemToString(map_entry->key);
            size_t duplicated_key_size = strlen(entry_key);
            char *duplicated_key =
                strdup(entry_key); // or PutQuotesAroundString?

            // duplicated_key_size += 2;

            char *entry_value = ItemToString(map_entry->value);
            size_t entry_value_len = strlen(entry_value);
            if ((map_entry->next == NULL &&
                 entry_count < ((ComplexHashMap *)map)->size - 1) ||
                map_entry->next != NULL)
            {
                needs_newline = true;
            }

            obj_as_string_size += duplicated_key_size;
            obj_as_string_size++; // ':'
            obj_as_string_size += entry_value_len;
            obj_as_string_size += needs_newline;

            obj_as_string = realloc(obj_as_string, obj_as_string_size);

            CopyStringCanary(obj_as_string, duplicated_key, chars_written);
            chars_written += duplicated_key_size;
            CopyStringCanary(obj_as_string, ":", chars_written);
            chars_written++;
            CopyStringCanary(obj_as_string, entry_value, chars_written);
            chars_written += entry_value_len;
            if (needs_newline)
            {
                CopyStringCanary(obj_as_string, "\n", chars_written);
                chars_written++;
            }
            free(duplicated_key);
            free(entry_value);
            if (map_entry->next == NULL)
            {
                entry_count++;
            }
            needs_newline = false;
            map_entry = map_entry->next;
        }
    }

    obj_as_string[obj_as_string_size - 1] = NULL_CHAR;
    return obj_as_string;
}

void FreeHTTPResponse(HTTPResponse *response)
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

HTTPResponse *CreateHTTPResponse()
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

char *HTTPResponseToString(HTTPResponse *resp)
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
