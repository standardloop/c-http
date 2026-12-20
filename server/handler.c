#include <errno.h>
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

#include "../http.h"
#include <standardloop/collections.h>
#include <standardloop/logger.h>
#include <standardloop/util.h>

static bool shouldKeepAlive(HTTPRequest *req)
{
    if (req->bail_resp_code == HTTPCodeBadRequest)
    {
        return false;
    }

    Item *connection_close = HashMapGet(req->headers, "Connection");
    if (connection_close != NULL && connection_close->value != NULL &&
        strcmp(connection_close->value, "close") == 0)
    {
        return false;
    }

    // HTTP/1.1: default is keep-alive
    return true;
}

// Looks of work needed here
void SendResponse(HTTPResponse *resp)
{
    if (resp == NULL)
    {
        // FIXME: handle generic error
        HandleGenericError(resp->client_socket, HTTPCodeBadGateway);
        return;
    }
    // add Content-Length header
    // HashMapInsert(resp->headers,
    //               JSONValueInit(STRING_t, Int64ToString(strlen(resp->body)),
    //                             QuickAllocatedString("Content-Length")));

    // <VERSION> <STATUS_CODE> <STATUS_STRING>\n<HEADERS>\n\n<BODY>

    char *response_as_string = HTTPResponseToString(
        resp); // maybe send length back so don't have to compute
    if (response_as_string == NULL)
    {
        HandleGenericError(resp->client_socket, HTTPCodeBadGateway);
        return;
    }
    (void)write(resp->client_socket, response_as_string,
                strlen(response_as_string));
    // const char *hello = "HTTP/1.1 200 OK\nContent-Type:
    // text/plain\nContent-Length: 6\n\nHello!";
    // (void)write(resp->client_socket, hello, strlen(hello));
}

extern void HandleRequest(Router *router, int client_socket,
                          struct HttpRequestParserConfig parser_config)
{
    HTTPRequest *request = HTTPRequestInit();
    request->client_socket = client_socket;
    HTTPResponse *response = NULL;
    ssize_t valread;
    size_t buffer_size = parser_config.request_buffer_size;
    char buffer[buffer_size];
    HTTPRequestParser *parser = HTTPRequestParserInit(parser_config);

    while (ALWAYS)
    {
        valread = read(client_socket, buffer, sizeof(char) * (buffer_size - 1));
        buffer[valread] = NULL_CHAR;
        if (valread == 0)
        {
            Log(WARN, "[4XX]: Didn't read more than 0\n");
            HandleGenericError(client_socket, HTTPCodeBadRequest);
            break;
        }
        enum HTTPRequestParserReturn parser_return =
            HTTPRequestParserParse(parser, request, buffer, valread);
        if (parser_return == HTTPRequestParserReturnError)
        {
            Log(WARN, "[5XX]: parser encountered an error while parsing");
            break;
        }
        else if (parser_return == HTTPRequestParserReturnDone)
        {
            Log(TRACE, "parser returned Done!");
            HTTPRequestPrint(request);
            break;
        }
        else if (parser_return == HTTPRequestParserReturnHungry)
        {
            continue;
        }
    }
    if (request == NULL || request->bail_resp_code != 0)
    {
        HandleGenericError(client_socket, request->bail_resp_code);
    }
    else
    {
        request->client_socket =
            client_socket; // does req obj need this information?
        if (router != NULL)
        {
            Log(TRACE, "Router is not NULL");
            response = HTTPResponseInit();
            if (response == NULL)
            {
                Log(ERROR, "cannot allocate memory for HTTPResponse\n");
                HandleGenericError(client_socket, HTTPCodeBadGateway);
            }
            else
            {
                response->client_socket = client_socket;
                response->version = request->version;
                Route *route = NULL;
                bool router_found = false;
                switch (request->method)
                {
                // FIXME: treating HEAD and GET the same
                case HTTPMethodHEAD:
                case HTTPMethodGET:
                    if (router->get_table != NULL)
                    {
                        router_found = true;
                        route =
                            GetRouteFromTable(router->get_table, request->path);
                    }
                    break;
                case HTTPMethodOPTIONS:
                    break;
                case HTTPMethodPOST:
                    break;
                case HTTPMethodPUT:
                    break;
                case HTTPMethodPATCH:
                    break;
                case HTTPMethodDELETE:
                    break;
                case HTTPMethodCONNECT:
                    break;
                case HTTPMethodTRACE:
                    break;
                case HTTPMethodInit:
                default:
                    Log(INFO, "HTTPMethodInit\n");
                    break;
                }
                if (!router_found)
                {
                    Log(WARN, "405");
                    HandleGenericError(client_socket, HTTPCodeMethodNotAllowed);
                }
                else if (route == NULL)
                {
                    Log(WARN, "404");
                    HandleGenericError(client_socket, HTTPCodeNotFound);
                }
                else
                {
                    // We only know about path/route params after we have
                    // identified the route We cannot parse this
                    // CreateParsedHTTPRequest because there isn't enough
                    // information
                    // if (route->params != NULL)
                    // {
                    //     request->path_params =
                    //         ParsePathParams(route->params);
                    // }
                    route->handler(request,
                                   response); // all handler functions should
                                              // read the request object and
                                              // modify the respone obj
                    // handler should use HTTPResponseSend();
                }
            }
        }
    }

    if (!shouldKeepAlive(request))
    {
        close(client_socket);
    }

    HTTPRequestFree(request);
    HTTPResponseFree(response);
}

// FIXME, mising headers
extern void HandleGenericError(int client_socket, enum HTTPCode response_code)
{
    switch (response_code)
    {
    case HTTPCodeMethodNotAllowed:
        (void)write(client_socket, METHOD_NOT_SUPP_STRING,
                    strlen(METHOD_NOT_SUPP_STRING));
        break;
    case HTTPCodeNotFound:
        (void)write(client_socket, NOT_FOUND_STRING, strlen(NOT_FOUND_STRING));
        break;
    case HTTPCodeBadGateway:
        (void)write(client_socket, BAD_GATEWAY_STRING,
                    strlen(BAD_GATEWAY_STRING));
        break;
    case HTTPCodeBadRequest:
        (void)write(client_socket, BAD_REQUEST_STRING,
                    strlen(BAD_REQUEST_STRING));
        break;
    default:
        (void)write(client_socket, METHOD_NOT_SUPP_STRING,
                    strlen(METHOD_NOT_SUPP_STRING));
        break;
    }
}

extern void HandleStaticPath(int client_socket, char *path)
{
    Log(TRACE, "[handleStaticPath]");

    FILE *file;
    file = fopen(path + 1, "r");
    if (file == NULL)
    {
        HandleGenericError(client_socket, HTTPCodeNotFound);
        return;
    }
    size_t bytes_read;
    char buffer[SL_HTTP_REQUEST_BUFFER_SIZE];
    snprintf(buffer, strlen("HTTP/1.1 200 OK\r\n\r\n") + 1,
             "HTTP/1.1 200 OK\r\n\r\n"); // FIXME, clean thi sup
    write(client_socket, buffer, strlen(buffer));

    while ((bytes_read = fread(buffer, 1, SL_HTTP_REQUEST_BUFFER_SIZE, file)) >
           0)
    {
        write(client_socket, buffer, bytes_read);
    }
    fclose(file);
}
