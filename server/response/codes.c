#include <stdbool.h>
#include <stdlib.h>

#include "../../http.h"

extern const char *HTTPStatusClass(enum HTTPCode code)
{
    if (code >= 100 && code < 200)
    {
        return "1XX";
    }
    else if (code >= 200 && code < 300)
    {
        return "2XX";
    }
    else if (code >= 300 && code < 400)
    {
        return "3XX";
    }
    else if (code >= 400 && code < 500)
    {
        return "4XX";
    }
    else if (code >= 500 && code < 600)
    {
        return "5XX";
    }
    return NULL;
}

extern const char *HTTPStatusCodeToString(enum HTTPCode code, bool message)
{
    switch (code)
    {
    // 1XX
    case HTTPCodeContinue:
        return message ? "Continue" : "100";
    case HTTPCodeSwitchingProtocols:
        return message ? "Switching Protocols" : "101";
    case HTTPCodeProcessing:
        return message ? "Processing" : "102";
    case HTTPCodeEarlyHints:
        return message ? "Early Hints" : "103";

    // 2XX
    case HTTPCodeOK:
        return message ? "OK" : "200";
    case HTTPCodeCreated:
        return message ? "Created" : "201";
    case HTTPCodeAccepted:
        return message ? "Accepted" : "202";
    case HTTPCodeNonAuthoritativeInformation:
        return message ? "Non-Authoritative Information" : "203";
    case HTTPCodeNoContent:
        return message ? "No Content" : "204";
    case HTTPCodeResetContent:
        return message ? "Reset Content" : "205";
    case HTTPCodePartialContent:
        return message ? "Partial Content" : "206";
    case HTTPCodeMultiStatus:
        return message ? "Multi-Status" : "207";
    case HTTPCodeAlreadyReported:
        return message ? "Already Reported" : "208";
    case HTTPCodeIMUsed:
        return message ? "IM Used" : "226";

    // 3XX
    case HTTPCodeMultipleChoices:
        return message ? "Multiple Choices" : "300";
    case HTTPCodeMovedPermanently:
        return message ? "Moved Permanently" : "301";
    case HTTPCodeFound:
        return message ? "Found" : "302";
    case HTTPCodeSeeOther:
        return message ? "See Other" : "303";
    case HTTPCodeNotModified:
        return message ? "Not Modified" : "304";
    case HTTPCodeTemporaryRedirect:
        return message ? "Temporary Redirect" : "307";
    case HTTPCodePermanentRedirect:
        return message ? "Permanent Redirect" : "308";

    // 4XX
    case HTTPCodeBadRequest:
        return message ? "Bad Request" : "400";
    case HTTPCodeUnauthorized:
        return message ? "Unauthorized" : "401";
    case HTTPCodePaymentRequired:
        return message ? "Payment Required" : "402";
    case HTTPCodeForbidden:
        return message ? "Forbidden" : "403";
    case HTTPCodeNotFound:
        return message ? "Not Found" : "404";
    case HTTPCodeMethodNotAllowed:
        return message ? "Method Not Allowed" : "405";
    case HTTPCodeNotAcceptable:
        return message ? "Not Acceptable" : "406";
    case HTTPCodeProxyAuthenticationRequired:
        return message ? "Proxy Authentication Required" : "407";
    case HTTPCodeRequestTimeout:
        return message ? "Request Timeout" : "408";
    case HTTPCodeConflict:
        return message ? "Conflict" : "409";
    case HTTPCodeGone:
        return message ? "Gone" : "410";
    case HTTPCodeLengthRequired:
        return message ? "Length Required" : "411";
    case HTTPCodePreconditionFailed:
        return message ? "Precondition Failed" : "412";
    case HTTPCodeContentTooLarge:
        return message ? "Content Too Large" : "413";
    case HTTPCodeURITooLong:
        return message ? "URI Too Long" : "414";
    case HTTPCodeUnsupportedMediaType:
        return message ? "Unsupported Media Type" : "415";
    case HTTPCodeRangeNotSatisfiable:
        return message ? "Range Not Satisfiable" : "416";
    case HTTPCodeExpectationFailed:
        return message ? "Expectation Failed" : "417";
    case HTTPCodeImATeapot:
        return message ? "I'm a teapot" : "418";
    case HTTPCodeMisdirectedRequest:
        return message ? "Misdirected Request" : "421";
    case HTTPCodeUnprocessableContent:
        return message ? "Unprocessable Content" : "422";
    case HTTPCodeLocked:
        return message ? "Locked" : "423";
    case HTTPCodeFailedDependency:
        return message ? "Failed Dependency" : "424";
    case HTTPCodeTooEarly:
        return message ? "Too Early" : "425";
    case HTTPCodeUpgradeRequired:
        return message ? "Upgrade Required" : "426";
    case HTTPCodePreconditionRequired:
        return message ? "Precondition Required" : "428";
    case HTTPCodeTooManyRequests:
        return message ? "Too Many Requests" : "429";
    case HTTPCodeRequestHeaderFieldsTooLarge:
        return message ? "Request Header Fields Too Large" : "431";
    case HTTPCodeUnavailableForLegalReasons:
        return message ? "Unavailable For Legal Reasons" : "451";

    // 5XX
    case HTTPCodeInternalServerError:
        return message ? "Internal Server Error" : "500";
    case HTTPCodeNotImplemented:
        return message ? "Not Implemented" : "501";
    case HTTPCodeBadGateway:
        return message ? "Bad Gateway" : "502";
    case HTTPCodeServiceUnavailable:
        return message ? "Service Unavailable" : "503";
    case HTTPCodeGatewayTimeout:
        return message ? "Gateway Timeout" : "504";
    case HTTPCodeHTTPVersionNotSupported:
        return message ? "HTTP Version Not Supported" : "505";
    case HTTPCodeVariantAlsoNegotiates:
        return message ? "Variant Also Negotiates" : "506";
    case HTTPCodeInsufficientStorage:
        return message ? "Insufficient Storage" : "507";
    case HTTPCodeLoopDetected:
        return message ? "Loop Detected" : "508";
    case HTTPCodeNotExtended:
        return message ? "Not Extended" : "510";
    case HTTPCodeNetworkAuthenticationRequired:
        return message ? "Network Authentication Required" : "511";

    default:
        return 0;
    }
}
