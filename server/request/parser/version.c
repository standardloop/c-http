#include "../../../http.h"
#include <assert.h>
#include <ctype.h>
#include <standardloop/collections.h>
#include <standardloop/dynstring.h>
#include <standardloop/logger.h>
#include <standardloop/util.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

extern bool IsHTTPVersionValid(char *version, size_t version_length)
{
    if (version == NULL || version_length != 8)
    {
        return false;
    }
    return version[0] == 'H' && version[1] == 'T' && version[2] == 'T' &&
           version[3] == 'P' && version[4] == '/' &&
           isdigit((unsigned char)version[5]) && version[6] == '.' &&
           isdigit((unsigned char)version[7]);
}
