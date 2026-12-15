#include "../../../http.h"
#include <_time.h>
#include <assert.h>
#include <standardloop/collections.h>
#include <standardloop/dynstring.h>
#include <standardloop/logger.h>
#include <standardloop/util.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

extern void HTTPRequestParseQueryParamsFromFullPath(HTTPRequest *request)
{
    if (request != NULL && request->full_path != NULL)
    {
        size_t full_path_len = strlen(request->full_path);
        size_t i = 0;
        for (; i < full_path_len; i++)
        {
            if (request->full_path[i] == QUESTION_CHAR)
            {
                break;
            }
        }
        // we have query params
        if (i != full_path_len)
        {
            HashMap *query_params_map = HashMapInitDefault();
            if (query_params_map == NULL)
            {
                Log(ERROR, "no memory for query_params_map");
                request->bail_resp_code = HTTPCodeInternalServerError;
                return;
            }
            DynString *key_dynstring = DynStringDefaultInit();
            size_t key_dynstring_cursor = 0;

            DynString *value_dynstring = DynStringDefaultInit();
            size_t value_dynstring_cursor = 0;
            // TODO -> NULL check

            bool is_key = true;

            assert(request->full_path[i] == QUESTION_CHAR);
            for (size_t j = i + 1; j < full_path_len; j++)
            {
                // printf("%c\n", request->full_path[j]);
                // if (request->full_path[j] == '2')
                // {
                //     printf("JOSH: %d\n", (int)j);
                //     printf("full_path_len: %d\n", (int)full_path_len);
                // }
                if (request->full_path[j] == EQUAL_CHAR)
                {
                    key_dynstring_cursor = 0;
                    is_key = false;
                    continue;
                }
                if (request->full_path[j] == AND_CHAR || j == full_path_len - 1)
                {
                    if (j == full_path_len - 1)
                    {
                        DynStringAddCharAt(value_dynstring,
                                           value_dynstring_cursor,
                                           request->full_path[j]);
                    }
                    value_dynstring_cursor = 0;
                    is_key = true;
                    char *key_str = DynStringToCString(key_dynstring);
                    HashMapInsert(
                        query_params_map, key_str,
                        ItemInit(DynStringToCString(value_dynstring),
                                 &SL_COLLECTIONS_TYPE_STRING,
                                 &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
                    free(key_str);
                    DynStringResetAndRecreate(&key_dynstring);
                    DynStringResetAndRecreate(&value_dynstring);
                    continue;
                }

                if (is_key)
                {
                    DynStringAddCharAt(key_dynstring, key_dynstring_cursor,
                                       request->full_path[j]);
                    key_dynstring_cursor++;
                }
                else
                {
                    DynStringAddCharAt(value_dynstring, value_dynstring_cursor,
                                       request->full_path[j]);
                    value_dynstring_cursor++;
                }
            }
            DynStringFree(key_dynstring);
            DynStringFree(value_dynstring);
            request->query_params = query_params_map;
        }
    }
}
