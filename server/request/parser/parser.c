#include "../../../http.h"

char *HTTPMethodToStr(enum HTTPMethod method)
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
