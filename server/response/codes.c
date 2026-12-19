#include <stdbool.h>
#include <stdlib.h>

#include "../../http.h"

extern const char *HTTPStatusClass(enum HTTPCode code)
{
    switch ((int)code / 100)
    {
    case 1:
        return "1XX";
    case 2:
        return "2XX";
    case 3:
        return "3XX";
    case 4:
        return "4XX";
    case 5:
        return "5XX";
    default:
        return NULL;
    }
}

extern const char *HTTPStatusCodeToString(enum HTTPCode code, bool message)
{
    switch (code)
    {
#define X(name, num, str) \
    case HTTPCode##name:  \
        return message ? str : #num;
        HTTP_CODES(X)
#undef X
    default:
        return NULL;
    }
}
