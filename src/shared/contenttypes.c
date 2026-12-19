#include "../../http.h"
#include <stddef.h>
#include <string.h>
#include <strings.h> // strncasecmp

static const char *const CONTENT_TYPE_STRINGS[CT_COUNT] = {[CT_UNKNOWN] = NULL,
#define X(name, str) [CT_##name] = str,
                                                           CONTENT_TYPES(X)
#undef X
};

const char *HTTPContentTypeToString(enum HTTPContentType t)
{
    if (t <= CT_UNKNOWN || t >= CT_COUNT)
        return NULL;
    return CONTENT_TYPE_STRINGS[t];
}

enum HTTPContentType StringToHTTPContentType(const char *s)
{
    if (s != NULL)
    {
        while (*s == ' ' || *s == '\t')
        {
            s++; // leading whitespace
        }

        size_t len = 0;
        while (s[len] != '\0' && s[len] != ';')
        {
            len++; // stop at parameters
        }
        while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t'))
        {
            len--;
        }

        for (int t = CT_UNKNOWN + 1; t < CT_COUNT; t++)
        {
            const char *name = CONTENT_TYPE_STRINGS[t];
            if (strlen(name) == len && strncasecmp(s, name, len) == 0)
            {
                return (enum HTTPContentType)t;
            }
        }
    }
    return CT_UNKNOWN;
}
