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
#include <standardloop/collections.h>
#include <standardloop/json.h>
#include <standardloop/logger.h>
#include <standardloop/util.h>

extern HTTPRequest *HTTPRequestInit()
{
    HTTPRequest *request = malloc(sizeof(HTTPRequest));
    if (request == NULL)
    {
        return NULL;
    }
    request->client_socket = -1;
    request->method = HTTPMethodGET;
    request->path = NULL;
    request->query_params = NULL;
    request->version = NULL;
    request->host = NULL;
    request->port = 0;
    request->bail_resp_code =
        HTTPCodeInitValue; // not a real code, but just a default
    request->headers = NULL;
    // request->body = NULL;
    request->path_params = NULL;

    return request;
}

void HTTPRequestFree(HTTPRequest *request)
{
    if (request != NULL)
    {
        if (request->full_path != NULL)
        {
            free(request->full_path);
        }
        if (request->query_params != NULL)
        {
            HashMapFree(request->query_params);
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
            HashMapFree(request->headers);
        }
        if (request->path_params != NULL)
        {
            // FreeHashMap(request->path_params);
        }
        if (request->body.value != NULL)
        {
            // FIXME: check body type
            if (request->body.type == CT_JSON)
            {
                JSONFree(request->body.value);
            }
        }
        free(request);
    }
}

void HTTPRequestPrint(HTTPRequest *request)
{
    if (request->method != HTTPMethodInit)
    {
        Log(DEBUG, "[METHOD]: %s", HTTPMethodToStr(request->method));
    }
    if (request->host != NULL)
    {
        Log(DEBUG, "[HOST]: %s", request->host);
    }
    if (request->port != 0)
    {
        Log(DEBUG, "[PORT]: %d", request->port);
    }
    if (request->path != NULL)
    {
        Log(DEBUG, "[PATH]: %s", request->path);
    }
    if (request->query_params != NULL)
    {
        Log(DEBUG, "[QUERY_PARAMS]: ");
        // PrintHashMap(request->query_params);
    }
    if (request->headers != NULL)
    {
        Log(DEBUG, "[HEADERS]: %s", HashMapToString(request->headers));

        // PrintHashMap(request->headers);
    }
    // if (request->body != NULL)
    // {
    //     printf("[DEBUG][BODY]: ");
    //     PrintJSON(request->body);
    //     printf("\n");
    // }
}
