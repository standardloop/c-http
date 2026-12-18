#include "../../../http.h"
#include "standardloop/testing.h"
#include <assert.h>
#include <standardloop/collections.h>
#include <standardloop/dynstring.h>
#include <standardloop/logger.h>
#include <standardloop/util.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

// valid
/*
 HTTP/1.1
 HTTP/1.0
 HTTP/0.9
 HTTP/2.0
 HTTP/3.0
 HTTP/0.0
 HTTP/9.9
*/

// invald
/*
  HTTP/1        (no dot or minor digit)
  HTTP/1.       (no minor digit)
  HTTP/.1       (no major digit)
  HTTP/10.1     (two-digit major)
  HTTP/1.10     (two-digit minor)
  HTTP//1.1     (extra slash)
  http/1.1      (name is case-sensitive)
  HTTP/1.1.1    (extra component)
  HTTP /1.1     (space inside the token)
*/
extern void TestIsHTTPVersionValid()
{
    char *version_str;
    version_str = "HTTP/1.1";
    TestCaseVerify(true, "test 1.1",
                   IsHTTPVersionValid("HTTP/1.1", strlen(version_str)));

    TestCaseVerify(true, "test lower case should fail",
                   !IsHTTPVersionValid("http/1.1", strlen(version_str)));
}
