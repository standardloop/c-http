#include "../../http.h"
#include <standardloop/testing.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct expected
{
    enum HTTPCode code;
    const char *number;
    const char *message;
};

static const struct expected table[] = {
    // 1XX
    {HTTPCodeContinue, "100", "Continue"},
    {HTTPCodeSwitchingProtocols, "101", "Switching Protocols"},
    {HTTPCodeProcessing, "102", "Processing"},
    {HTTPCodeEarlyHints, "103", "Early Hints"},
    // 2XX
    {HTTPCodeOK, "200", "OK"},
    {HTTPCodeCreated, "201", "Created"},
    {HTTPCodeAccepted, "202", "Accepted"},
    {HTTPCodeNonAuthoritativeInformation, "203",
     "Non-Authoritative Information"},
    {HTTPCodeNoContent, "204", "No Content"},
    {HTTPCodeResetContent, "205", "Reset Content"},
    {HTTPCodePartialContent, "206", "Partial Content"},
    {HTTPCodeMultiStatus, "207", "Multi-Status"},
    {HTTPCodeAlreadyReported, "208", "Already Reported"},
    {HTTPCodeIMUsed, "226", "IM Used"},
    // 3XX
    {HTTPCodeMultipleChoices, "300", "Multiple Choices"},
    {HTTPCodeMovedPermanently, "301", "Moved Permanently"},
    {HTTPCodeFound, "302", "Found"},
    {HTTPCodeSeeOther, "303", "See Other"},
    {HTTPCodeNotModified, "304", "Not Modified"},
    {HTTPCodeTemporaryRedirect, "307", "Temporary Redirect"},
    {HTTPCodePermanentRedirect, "308", "Permanent Redirect"},
    // 4XX
    {HTTPCodeBadRequest, "400", "Bad Request"},
    {HTTPCodeUnauthorized, "401", "Unauthorized"},
    {HTTPCodePaymentRequired, "402", "Payment Required"},
    {HTTPCodeForbidden, "403", "Forbidden"},
    {HTTPCodeNotFound, "404", "Not Found"},
    {HTTPCodeMethodNotAllowed, "405", "Method Not Allowed"},
    {HTTPCodeNotAcceptable, "406", "Not Acceptable"},
    {HTTPCodeProxyAuthenticationRequired, "407",
     "Proxy Authentication Required"},
    {HTTPCodeRequestTimeout, "408", "Request Timeout"},
    {HTTPCodeConflict, "409", "Conflict"},
    {HTTPCodeGone, "410", "Gone"},
    {HTTPCodeLengthRequired, "411", "Length Required"},
    {HTTPCodePreconditionFailed, "412", "Precondition Failed"},
    {HTTPCodeContentTooLarge, "413", "Content Too Large"},
    {HTTPCodeURITooLong, "414", "URI Too Long"},
    {HTTPCodeUnsupportedMediaType, "415", "Unsupported Media Type"},
    {HTTPCodeRangeNotSatisfiable, "416", "Range Not Satisfiable"},
    {HTTPCodeExpectationFailed, "417", "Expectation Failed"},
    {HTTPCodeImATeapot, "418", "I'm a teapot"},
    {HTTPCodeMisdirectedRequest, "421", "Misdirected Request"},
    {HTTPCodeUnprocessableContent, "422", "Unprocessable Content"},
    {HTTPCodeLocked, "423", "Locked"},
    {HTTPCodeFailedDependency, "424", "Failed Dependency"},
    {HTTPCodeTooEarly, "425", "Too Early"},
    {HTTPCodeUpgradeRequired, "426", "Upgrade Required"},
    {HTTPCodePreconditionRequired, "428", "Precondition Required"},
    {HTTPCodeTooManyRequests, "429", "Too Many Requests"},
    {HTTPCodeRequestHeaderFieldsTooLarge, "431",
     "Request Header Fields Too Large"},
    {HTTPCodeUnavailableForLegalReasons, "451",
     "Unavailable For Legal Reasons"},
    // 5XX
    {HTTPCodeInternalServerError, "500", "Internal Server Error"},
    {HTTPCodeNotImplemented, "501", "Not Implemented"},
    {HTTPCodeBadGateway, "502", "Bad Gateway"},
    {HTTPCodeServiceUnavailable, "503", "Service Unavailable"},
    {HTTPCodeGatewayTimeout, "504", "Gateway Timeout"},
    {HTTPCodeHTTPVersionNotSupported, "505", "HTTP Version Not Supported"},
    {HTTPCodeVariantAlsoNegotiates, "506", "Variant Also Negotiates"},
    {HTTPCodeInsufficientStorage, "507", "Insufficient Storage"},
    {HTTPCodeLoopDetected, "508", "Loop Detected"},
    {HTTPCodeNotExtended, "510", "Not Extended"},
    {HTTPCodeNetworkAuthenticationRequired, "511",
     "Network Authentication Required"},
};

#define TABLE_LEN (sizeof table / sizeof table[0])

// ---------- spot checks ----------

static void testCommonCodes()
{
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusCodeToString(HTTPCodeOK, true), "OK") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusCodeToString(HTTPCodeOK, false), "200") ==
                       0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusCodeToString(HTTPCodeNotFound, true),
                          "Not Found") == 0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPStatusCodeToString(HTTPCodeNotFound, false), "404") == 0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPStatusCodeToString(HTTPCodeInternalServerError, true),
               "Internal Server Error") == 0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPStatusCodeToString(HTTPCodeInternalServerError, false),
               "500") == 0);
}

static void testHyphensAndApostrophes()
{
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusCodeToString(HTTPCodeMultiStatus, true),
                          "Multi-Status") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusCodeToString(
                              HTTPCodeNonAuthoritativeInformation, true),
                          "Non-Authoritative Information") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusCodeToString(HTTPCodeImATeapot, true),
                          "I'm a teapot") == 0);
}

static void testNonContiguousCodes()
{
    // 226 follows 208, and 510 follows 508, so there are gaps in the numbering
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPStatusCodeToString(HTTPCodeIMUsed, false), "226") == 0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPStatusCodeToString(HTTPCodeNotExtended, false), "510") == 0);
}

// ---------- every code in the table ----------

static void testEveryCodeMessage()
{
    for (size_t i = 0; i < TABLE_LEN; i++)
    {
        const char *s = HTTPStatusCodeToString(table[i].code, true);
        TestCaseVerify(true, "WIP", s != NULL);
        TestCaseVerify(true, "WIP", strcmp(s, table[i].message) == 0);
    }
}

static void testEveryCodeNumber()
{
    for (size_t i = 0; i < TABLE_LEN; i++)
    {
        const char *s = HTTPStatusCodeToString(table[i].code, false);
        TestCaseVerify(true, "WIP", s != NULL);
        TestCaseVerify(true, "WIP", strcmp(s, table[i].number) == 0);
        TestCaseVerify(true, "WIP", strlen(s) == 3);
        // the string must agree with the enum's own numeric value
        TestCaseVerify(true, "WIP", atoi(s) == (int)table[i].code);
    }
}

static void testTableHasNoDuplicates()
{
    for (size_t a = 0; a < TABLE_LEN; a++)
    {
        for (size_t b = a + 1; b < TABLE_LEN; b++)
        {
            TestCaseVerify(true, "WIP", table[a].code != table[b].code);
            TestCaseVerify(true, "WIP",
                           strcmp(table[a].number, table[b].number) != 0);
            TestCaseVerify(true, "WIP",
                           strcmp(table[a].message, table[b].message) != 0);
        }
    }
}

// ---------- full sweep: nothing extra is recognized ----------

static void testSweepMatchesTableExactly()
{
    // Every integer 0..999 is tried. The number of recognized codes must equal
    // the table size, so a code in the switch but missing from this table
    // (or the reverse) fails here.
    size_t recognized = 0;
    for (int i = 0; i < 1000; i++)
    {
        const char *msg = HTTPStatusCodeToString((enum HTTPCode)i, true);
        const char *num = HTTPStatusCodeToString((enum HTTPCode)i, false);

        // both modes must agree on whether the code is known
        TestCaseVerify(true, "WIP", (msg == NULL) == (num == NULL));

        if (msg != NULL)
        {
            recognized++;
            TestCaseVerify(true, "WIP", atoi(num) == i);
        }
    }
    TestCaseVerify(true, "WIP", recognized == TABLE_LEN);
}

// ---------- unknown, deprecated, aliases ----------

static void testUnknownCodesReturnNull()
{
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString(HTTPCodeInitValue, true) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString(HTTPCodeInitValue, false) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString((enum HTTPCode)99, true) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString((enum HTTPCode)299, true) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString((enum HTTPCode)419, true) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString((enum HTTPCode)509, true) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString((enum HTTPCode)600, true) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString((enum HTTPCode)999, false) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString((enum HTTPCode) - 1, true) == NULL);
}

static void testDeprecatedCodesHaveNoMessage()
{
    // matches the original switch, which never listed 305 or 306
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString(HTTPCodeUseProxy, true) == NULL);
    TestCaseVerify(true, "WIP",
                   HTTPStatusCodeToString(HTTPCodeunused, true) == NULL);
    TestCaseVerify(true, "WIP", HTTPCodeUseProxy == 305);
    TestCaseVerify(true, "WIP", HTTPCodeunused == 306);
}

static void testAliases()
{
    TestCaseVerify(true, "WIP",
                   HTTPCodePayloadTooLarge == HTTPCodeContentTooLarge);
    TestCaseVerify(true, "WIP",
                   HTTPCodeUnprocessableEntity == HTTPCodeUnprocessableContent);

    // an alias resolves to the same message as the primary name
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusCodeToString(HTTPCodePayloadTooLarge, true),
                          "Content Too Large") == 0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPStatusCodeToString(HTTPCodePayloadTooLarge, false), "413") ==
            0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPStatusCodeToString(HTTPCodeUnprocessableEntity, true),
               "Unprocessable Content") == 0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPStatusCodeToString(HTTPCodeUnprocessableEntity, false),
               "422") == 0);
}

static void testEnumValues()
{
    TestCaseVerify(true, "WIP", HTTPCodeInitValue == 0);
    TestCaseVerify(true, "WIP", HTTPCodeContinue == 100);
    TestCaseVerify(true, "WIP", HTTPCodeOK == 200);
    TestCaseVerify(true, "WIP", HTTPCodeFound == 302);
    TestCaseVerify(true, "WIP", HTTPCodeNotFound == 404);
    TestCaseVerify(true, "WIP", HTTPCodeImATeapot == 418);
    TestCaseVerify(true, "WIP", HTTPCodeNetworkAuthenticationRequired == 511);
}

// ---------- status class ----------

static void testClassEachRange()
{
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass(HTTPCodeContinue), "1XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass(HTTPCodeOK), "2XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass(HTTPCodeFound), "3XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass(HTTPCodeNotFound), "4XX") == 0);
    TestCaseVerify(
        true, "WIP",
        strcmp(HTTPStatusClass(HTTPCodeInternalServerError), "5XX") == 0);
}

static void testClassBoundaries()
{
    TestCaseVerify(true, "WIP", HTTPStatusClass((enum HTTPCode)99) == NULL);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)100), "1XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)199), "1XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)200), "2XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)299), "2XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)300), "3XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)399), "3XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)400), "4XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)499), "4XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)500), "5XX") == 0);
    TestCaseVerify(true, "WIP",
                   strcmp(HTTPStatusClass((enum HTTPCode)599), "5XX") == 0);
    TestCaseVerify(true, "WIP", HTTPStatusClass((enum HTTPCode)600) == NULL);
}

static void testClassInvalid()
{
    TestCaseVerify(true, "WIP", HTTPStatusClass(HTTPCodeInitValue) == NULL);
    TestCaseVerify(true, "WIP", HTTPStatusClass((enum HTTPCode) - 1) == NULL);
    TestCaseVerify(true, "WIP", HTTPStatusClass((enum HTTPCode) - 100) == NULL);
    TestCaseVerify(true, "WIP", HTTPStatusClass((enum HTTPCode)1000) == NULL);
}

static void testClassAgreesWithNumber()
{
    // the first digit of the number string must match the class string
    for (size_t i = 0; i < TABLE_LEN; i++)
    {
        const char *cls = HTTPStatusClass(table[i].code);
        TestCaseVerify(true, "WIP", cls != NULL);
        TestCaseVerify(true, "WIP", cls[0] == table[i].number[0]);
        TestCaseVerify(true, "WIP", strcmp(cls + 1, "XX") == 0);
    }
}

void TestHTTPCodes()
{
    testCommonCodes();
    testHyphensAndApostrophes();
    testNonContiguousCodes();
    testEveryCodeMessage();
    testEveryCodeNumber();
    testTableHasNoDuplicates();
    testSweepMatchesTableExactly();
    testUnknownCodesReturnNull();
    testDeprecatedCodesHaveNoMessage();
    testAliases();
    testEnumValues();
    testClassEachRange();
    testClassBoundaries();
    testClassInvalid();
    testClassAgreesWithNumber();
}
