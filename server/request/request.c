#include <netinet/in.h> // sockaddr_in
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdlib.h> // EXIT_FAILURE
#include <string.h> // strlen()
#include <strings.h>
#include <sys/socket.h> // socket() bind() listen() accept() sockaddr
#include <unistd.h>     // write() close()

#include "../../http.h"

#include <standardloop/logger.h>
#include <standardloop/util.h>

// static char *locateQueryStart(char *, size_t);
static HTTPRequest *createBlankHTTPRequest();

// static char *locateQueryStart(char *buffer, size_t size)
// {
//     size_t char_count = 0;
//     char *buffer_iterator = buffer;
//     while (char_count < size && buffer_iterator != NULL &&
//            *buffer_iterator != CARRIAGE_CHAR &&
//            *buffer_iterator != NEWLINE_CHAR && *buffer_iterator != NULL_CHAR)
//     {
//         if (*buffer_iterator == QUESTION_CHAR)
//         {
//             return buffer_iterator;
//         }
//         buffer_iterator++;
//         char_count++;
//     }
//     return NULL;
// }

static HTTPRequest *createBlankHTTPRequest()
{
    HTTPRequest *request = malloc(sizeof(HTTPRequest));
    if (request == NULL)
    {
        return NULL;
    }
    request->client_socket = -1;
    request->method = HTTPGET;
    request->path = NULL;
    request->query_params = NULL;
    request->version = NULL;
    request->host = NULL;
    request->port = -1;
    request->bail_resp_code = HTTPBadGateway;
    request->headers = NULL;
    // request->body = NULL;
    request->path_params = NULL;

    return request;
}

HTTPRequest *CreateParsedHTTPRequest(char *buffer, size_t buffer_size)
{
    if (buffer == NULL || buffer_size == 0)
    {
        Log(ERROR, "[4XX]: buffer is NULL for CreateParsedHTTPRequest or "
                   "buffer_size is 0\n");
        return NULL;
    }
    HTTPRequest *request = createBlankHTTPRequest();
    if (request == NULL)
    {
        Log(ERROR, "[5XX]: no memory for malloc-ing HTTPRequest\n");
        return NULL;
    }

    return request;
}

void FreeHTTPRequest(HTTPRequest *request)
{
    if (request != NULL)
    {
        if (request->path != NULL)
        {
            free(request->path);
        }
        if (request->query_params != NULL)
        {
            // FreeHashMap(request->query_params);
        }
        if (request->version != NULL)
        {
            free(request->version);
        }
        if (request->host != NULL)
        {
            free(request->host);
        }
        if (request->headers != NULL)
        {
            // FreeHashMap(request->headers);
        }
        if (request->path_params != NULL)
        {
            // FreeHashMap(request->path_params);
        }
        // if (request->body != NULL)
        // {
        //     // FIXME: check body type
        //     // free(request->body);
        //     FreeJSON(request->body);
        // }
        free(request);
    }
}

// FIXME user logger here
void PrintHTTPRequest(HTTPRequest *request)
{
    if (request->method != HTTPFAKE)
    {
        printf("[DEBUG][METHOD]: %s\n", HTTPMethodToStr(request->method));
    }
    if (request->host != NULL)
    {
        printf("[DEBUG][HOST]: %s\n", request->host);
    }
    if (request->port != 0)
    {
        printf("[DEBUG][PORT]: %d\n", request->port);
    }
    if (request->path != NULL)
    {
        printf("[DEBUG][PATH]: %s\n", request->path);
    }
    if (request->query_params != NULL)
    {
        printf("[DEBUG][QUERY_PARAMS]: ");
        // PrintHashMap(request->query_params);
        printf("\n");
    }
    if (request->headers != NULL)
    {
        printf("[DEBUG][HEADERS]: ");
        // PrintHashMap(request->headers);
        printf("\n");
    }
    // if (request->body != NULL)
    // {
    //     printf("[DEBUG][BODY]: ");
    //     PrintJSON(request->body);
    //     printf("\n");
    // }
}
