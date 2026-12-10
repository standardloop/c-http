#include "../../../http.h"
#include <standardloop/logger.h>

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

HTTPRequestParser *HTTPRequestParserInit()
{
    HTTPRequestParser *parser = malloc(sizeof(HTTPRequestParser));
    if (parser == NULL)
    {
        Log(FATAL, "no memory for creating HTTPRequestParser");
        return NULL;
    }
    parser->state = HTTPRequestParserStateStartStream;
    return parser;
}

enum HTTPRequestParserReturn HTTPRequestParserParse(HTTPRequestParser *parser,
                                                    HTTPRequest *request)
{
    if (parser == NULL || request == NULL)
    {
        return HTTPRequestParserReturnError;
    }

    return HTTPRequestParserReturnError;
}
