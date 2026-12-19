#include "../../http.h"
#include <standardloop/testing.h>
#include <stdio.h>
#include <string.h>

static void testToStringKnown()
{
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPContentTypeToString(CT_JSON), "application/json") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPContentTypeToString(CT_FORM_URLENCODED),
                          "application/x-www-form-urlencoded") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPContentTypeToString(CT_MULTIPART_FORM_DATA),
                          "multipart/form-data") == 0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPContentTypeToString(CT_TEXT_PLAIN), "text/plain") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPContentTypeToString(CT_HTML), "text/html") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPContentTypeToString(CT_PNG), "image/png") == 0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPContentTypeToString(CT_YAML), "application/yaml") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPContentTypeToString(CT_JSON_PATCH),
                          "application/json-patch+json") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPContentTypeToString(CT_APPLY_PATCH_YAML),
                          "application/apply-patch+yaml") == 0);
}

static void testToStringInvalid()
{
    TestCaseVerify(true, "WIP", HTTPContentTypeToString(CT_UNKNOWN) == NULL);
    TestCaseVerify(true, "WIP", HTTPContentTypeToString(CT_COUNT) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPContentTypeToString(
                       (enum HTTPContentType)(CT_COUNT + 100)) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPContentTypeToString((enum HTTPContentType) - 1) == NULL);
}

// ---------- string -> enum ----------

static void testStringToEnumExact()
{
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/json") == CT_JSON);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("text/html") == CT_HTML);
    TestCaseVerify(
        true, "WIP",
        StringToHTTPContentType("application/x-www-form-urlencoded") ==
            CT_FORM_URLENCODED);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("multipart/form-data") ==
                       CT_MULTIPART_FORM_DATA);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/yaml") == CT_YAML);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("image/svg+xml") == CT_SVG);
}

static void testStringToEnumCaseInsensitive()
{
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("APPLICATION/JSON") == CT_JSON);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("Application/Json") == CT_JSON);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("TEXT/HTML") == CT_HTML);
}

static void testStringToEnumParams()
{
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/json; charset=utf-8") ==
                       CT_JSON);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/json;charset=utf-8") ==
                       CT_JSON);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("Text/HTML; Charset=UTF-8") ==
                       CT_HTML);
    TestCaseVerify(
        true, "WIP",
        StringToHTTPContentType("multipart/form-data; boundary=----abc123") ==
            CT_MULTIPART_FORM_DATA);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("text/html;") == CT_HTML);
}

static void testStringToEnumWhiteSpace()
{
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("  application/json") == CT_JSON);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("\tapplication/json") == CT_JSON);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/json  ") == CT_JSON);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/json ; charset=x") ==
                       CT_JSON);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("  text/plain \t; charset=x") ==
                       CT_TEXT_PLAIN);
}

static void testStringToEnumPrefix()
{
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/json-patch+json") ==
                       CT_JSON_PATCH);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/jsonx") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/jso") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/json/extra") ==
                       CT_UNKNOWN);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("text/htm") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("text/html5") == CT_UNKNOWN);
}

static void testStringToEnumMalformed()
{
    TestCaseVerify(true, "WIP", StringToHTTPContentType(NULL) == CT_UNKNOWN);
    TestCaseVerify(true, "WIP", StringToHTTPContentType("") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP", StringToHTTPContentType("   ") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP", StringToHTTPContentType(";") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType(";charset=utf-8") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP", StringToHTTPContentType("json") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application/nope") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP",
                   StringToHTTPContentType("application / json") == CT_UNKNOWN);
    TestCaseVerify(true, "WIP", StringToHTTPContentType("*/*") == CT_UNKNOWN);
}

static void testRoundTrip()
{
    for (int t = CT_UNKNOWN + 1; t < CT_COUNT; t++)
    {
        const char *s = HTTPContentTypeToString((enum HTTPContentType)t);
        TestCaseVerify(true, "WIP", s != NULL);
        TestCaseVerify(true, "WIP",
                       StringToHTTPContentType(s) == (enum HTTPContentType)t);
    }
}

static void testNoDuplicateStrings()
{
    for (int a = CT_UNKNOWN + 1; a < CT_COUNT; a++)
    {
        for (int b = a + 1; b < CT_COUNT; b++)
        {
            const char *sa = HTTPContentTypeToString((enum HTTPContentType)a);
            const char *sb = HTTPContentTypeToString((enum HTTPContentType)b);
            TestCaseVerify(true, "WIP", sa != NULL && sb != NULL);
            TestCaseVerify(true, "WIP", strcmp(sa, sb) != 0);
        }
    }
}

static void testStringsAreLowercaseAndWellFormed()
{
    for (int t = CT_UNKNOWN + 1; t < CT_COUNT; t++)
    {
        const char *s = HTTPContentTypeToString((enum HTTPContentType)t);
        TestCaseVerify(true, "WIP", s != NULL);
        TestCaseVerify(true, "WIP", strchr(s, '/') != NULL);
        TestCaseVerify(true, "WIP", strchr(s, ';') == NULL);
        TestCaseVerify(true, "WIP", strchr(s, ' ') == NULL);
        for (const char *p = s; *p; p++)
        {
            TestCaseVerify(true, "WIP", !(*p >= 'A' && *p <= 'Z'));
        }
    }
}

extern void TestHTTPContentTypes()
{
    testStringToEnumExact();
    testStringToEnumParams();
    testStringToEnumWhiteSpace();
    testStringToEnumPrefix();
    testToStringKnown();
    testStringToEnumMalformed();
    testRoundTrip();
    testNoDuplicateStrings();
    testStringsAreLowercaseAndWellFormed();
    testStringToEnumCaseInsensitive();
    testToStringInvalid();
}
