#include "../../../http.h"
#include <standardloop/testing.h>
#include <stdbool.h>

extern void TestHTTPRequestParser()
{
    TestCaseVerify(true, "fail on purpose", false);
}
