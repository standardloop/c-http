#ifndef SL_HTTP_H
#define SL_HTTP_H

#include "standardloop/dynstring.h"
#include <netinet/in.h> // sockaddr_in
#include <standardloop/collections.h>
#include <stdbool.h>
#include <sys/_types/_u_int16_t.h>

#define SL_HTTP_REQUEST_BUFFER_SIZE 1024
#define MAX_LINE_LENGTH 50
#define ERROR_SIZE_T 0

extern const char *BAD_GATEWAY_STRING;
extern const char *NOT_FOUND_STRING;
extern const char *BAD_REQUEST_STRING;
extern const char *METHOD_NOT_SUPP_STRING;

// content types
#define CONTENT_TYPES(X)                                               \
    X(JSON, "application/json")                                        \
    X(FORM_URLENCODED, "application/x-www-form-urlencoded")            \
    X(MULTIPART_FORM_DATA, "multipart/form-data")                      \
    X(TEXT_PLAIN, "text/plain")                                        \
    X(OCTET_STREAM, "application/octet-stream")                        \
    X(HTML, "text/html")                                               \
    X(CSS, "text/css")                                                 \
    X(JAVASCRIPT, "text/javascript")                                   \
    X(CSV, "text/csv")                                                 \
    X(XML, "application/xml")                                          \
    X(TEXT_XML, "text/xml")                                            \
    X(PDF, "application/pdf")                                          \
    X(ZIP, "application/zip")                                          \
    X(GZIP, "application/gzip")                                        \
    X(PNG, "image/png")                                                \
    X(JPEG, "image/jpeg")                                              \
    X(WEBP, "image/webp")                                              \
    X(SVG, "image/svg+xml")                                            \
    X(MPEG_AUDIO, "audio/mpeg")                                        \
    X(MP4_VIDEO, "video/mp4")                                          \
    X(LD_JSON, "application/ld+json")                                  \
    X(PROBLEM_JSON, "application/problem+json")                        \
    X(GRPC, "application/grpc")                                        \
    X(GRAPHQL_JSON, "application/graphql-response+json")               \
    X(YAML, "application/yaml")                                        \
    X(K8S_PROTOBUF, "application/vnd.kubernetes.protobuf")             \
    X(JSON_PATCH, "application/json-patch+json")                       \
    X(MERGE_PATCH_JSON, "application/merge-patch+json")                \
    X(STRATEGIC_MERGE_PATCH, "application/strategic-merge-patch+json") \
    X(APPLY_PATCH_YAML, "application/apply-patch+yaml")

enum HTTPContentType
{
    CT_UNKNOWN = 0,
#define X(name, str) CT_##name,
    CONTENT_TYPES(X)
#undef X
    CT_COUNT
};

extern const char *HTTPContentTypeToString(enum HTTPContentType t);
extern enum HTTPContentType StringToHTTPContentType(const char *s);

/// @cond INTERNAL
extern void TestHTTPContentTypes();
/// @endcond

// codes
#define HTTP_CODES(X)                                                      \
    /* 1XX */                                                              \
    X(Continue, 100, "Continue")                                           \
    X(SwitchingProtocols, 101, "Switching Protocols")                      \
    X(Processing, 102, "Processing")                                       \
    X(EarlyHints, 103, "Early Hints")                                      \
    /* 2XX */                                                              \
    X(OK, 200, "OK")                                                       \
    X(Created, 201, "Created")                                             \
    X(Accepted, 202, "Accepted")                                           \
    X(NonAuthoritativeInformation, 203, "Non-Authoritative Information")   \
    X(NoContent, 204, "No Content")                                        \
    X(ResetContent, 205, "Reset Content")                                  \
    X(PartialContent, 206, "Partial Content")                              \
    X(MultiStatus, 207, "Multi-Status")                                    \
    X(AlreadyReported, 208, "Already Reported")                            \
    X(IMUsed, 226, "IM Used")                                              \
    /* 3XX */                                                              \
    X(MultipleChoices, 300, "Multiple Choices")                            \
    X(MovedPermanently, 301, "Moved Permanently")                          \
    X(Found, 302, "Found")                                                 \
    X(SeeOther, 303, "See Other")                                          \
    X(NotModified, 304, "Not Modified")                                    \
    X(TemporaryRedirect, 307, "Temporary Redirect")                        \
    X(PermanentRedirect, 308, "Permanent Redirect")                        \
    /* 4XX */                                                              \
    X(BadRequest, 400, "Bad Request")                                      \
    X(Unauthorized, 401, "Unauthorized")                                   \
    X(PaymentRequired, 402, "Payment Required")                            \
    X(Forbidden, 403, "Forbidden")                                         \
    X(NotFound, 404, "Not Found")                                          \
    X(MethodNotAllowed, 405, "Method Not Allowed")                         \
    X(NotAcceptable, 406, "Not Acceptable")                                \
    X(ProxyAuthenticationRequired, 407, "Proxy Authentication Required")   \
    X(RequestTimeout, 408, "Request Timeout")                              \
    X(Conflict, 409, "Conflict")                                           \
    X(Gone, 410, "Gone")                                                   \
    X(LengthRequired, 411, "Length Required")                              \
    X(PreconditionFailed, 412, "Precondition Failed")                      \
    X(ContentTooLarge, 413, "Content Too Large")                           \
    X(URITooLong, 414, "URI Too Long")                                     \
    X(UnsupportedMediaType, 415, "Unsupported Media Type")                 \
    X(RangeNotSatisfiable, 416, "Range Not Satisfiable")                   \
    X(ExpectationFailed, 417, "Expectation Failed")                        \
    X(ImATeapot, 418, "I'm a teapot")                                      \
    X(MisdirectedRequest, 421, "Misdirected Request")                      \
    X(UnprocessableContent, 422, "Unprocessable Content")                  \
    X(Locked, 423, "Locked")                                               \
    X(FailedDependency, 424, "Failed Dependency")                          \
    X(TooEarly, 425, "Too Early")                                          \
    X(UpgradeRequired, 426, "Upgrade Required")                            \
    X(PreconditionRequired, 428, "Precondition Required")                  \
    X(TooManyRequests, 429, "Too Many Requests")                           \
    X(RequestHeaderFieldsTooLarge, 431, "Request Header Fields Too Large") \
    X(UnavailableForLegalReasons, 451, "Unavailable For Legal Reasons")    \
    /* 5XX */                                                              \
    X(InternalServerError, 500, "Internal Server Error")                   \
    X(NotImplemented, 501, "Not Implemented")                              \
    X(BadGateway, 502, "Bad Gateway")                                      \
    X(ServiceUnavailable, 503, "Service Unavailable")                      \
    X(GatewayTimeout, 504, "Gateway Timeout")                              \
    X(HTTPVersionNotSupported, 505, "HTTP Version Not Supported")          \
    X(VariantAlsoNegotiates, 506, "Variant Also Negotiates")               \
    X(InsufficientStorage, 507, "Insufficient Storage")                    \
    X(LoopDetected, 508, "Loop Detected")                                  \
    X(NotExtended, 510, "Not Extended")                                    \
    X(NetworkAuthenticationRequired, 511, "Network Authentication Required")

#define HTTP_CODE_EXTRA(Y)                                     \
    Y(UseProxy, 305)            /* DEPRECATED */               \
    Y(unused, 306)              /* DEPRECATED */               \
    Y(PayloadTooLarge, 413)     /* alias of ContentTooLarge */ \
    Y(UnprocessableEntity, 422) /* alias of UnprocessableContent */

enum HTTPCode
{
    HTTPCodeInitValue = 0,

#define X(name, num, str) HTTPCode##name = num,
    HTTP_CODES(X)
#undef X

#define Y(name, num) HTTPCode##name = num,
    HTTP_CODE_EXTRA(Y)
#undef Y
};

extern const char *HTTPStatusClass(enum HTTPCode code);
extern const char *HTTPStatusCodeToString(enum HTTPCode code, bool message);
/// @cond INTERNAL
extern void TestHTTPCodes();
/// @endcond

enum HTTPMethod
{
    HTTPMethodInit = 0,
    HTTPMethodGET,
    HTTPMethodHEAD,
    HTTPMethodPOST,
    HTTPMethodPUT,
    HTTPMethodDELETE,
    HTTPMethodCONNECT,
    HTTPMethodOPTIONS,
    HTTPMethodTRACE,
    HTTPMethodPATCH,
};

extern char *HTTPMethodToStr(enum HTTPMethod);
extern enum HTTPMethod HTTPStrToMethod(char *);

enum HTTPRequestBodyTypes
{
    HTTPRequestBodyTypeJSON
};

typedef struct
{
    int client_socket;
    enum HTTPMethod method;
    char *full_path; // path + query_params
    char *path;      // full_path without query params
    HashMap *query_params;
    char *version;  // 1.1
    char *host;     // localhost
    u_int16_t port; // 8080
    enum HTTPCode bail_resp_code;
    HashMap *headers;

    struct
    {
        enum HTTPContentType type;
        void *value;
        size_t length;
    } body;

    HashMap *path_params;
} HTTPRequest;

extern HTTPRequest *HTTPRequestInit();

extern void HTTPRequestFree(HTTPRequest *);
extern void HTTPRequestPrint(HTTPRequest *);

typedef struct
{
    int client_socket;
    char *version; // 1.1
    enum HTTPCode response_code;
    HashMap *headers;
    char *body; // FIXME
} HTTPResponse;

extern void HTTPResponseFree(HTTPResponse *);
extern HTTPResponse *HTTPResponseInit();
extern char *HTTPResponseToString(HTTPResponse *);

#define ROUTER_ERROR -1

typedef void(RouteHandler)(const HTTPRequest *, HTTPResponse *);

typedef struct
{
    char *param_name;
    int path_index;
} RouteParam;

typedef struct route
{
    struct route *next;
    RouteParam *params;
    char *route_regex;
    RouteHandler *handler;
} Route;

typedef struct
{
    Route *routes;
    int size;
    int max;
    enum HTTPMethod method;
} RouteTable;

typedef struct
{
    RouteTable *head_table;
    RouteTable *get_table;
    RouteTable *options_table;
    RouteTable *post_table;
    RouteTable *put_table;
    RouteTable *delete_table;
    RouteTable *connect_table;
    RouteTable *patch_table;
    RouteTable *trace_table;
    // bool add_cerver_header;
} Router;

extern Router *RouterInit();
extern void RouterFree(Router *);

extern RouteTable *InitRouteTable(enum HTTPMethod, int);
extern void PrintRouteTable(RouteTable *tabe);
extern int AddRouteToTable(RouteTable *, char *, RouteHandler *);

extern Route *GetRouteFromTable(RouteTable *, char *);

#define HTTP_REQUEST_PARSER_DEFAULT_CONFIG                              \
    (struct HttpRequestParserConfig){.request_buffer_size = 1024,       \
                                     .max_path_length = 2000,           \
                                     .max_header_key_length = 256,      \
                                     .max_header_value_length = 8192,   \
                                     .max_headers_total_length = 65536, \
                                     .max_header_count = 100}

struct HttpRequestParserConfig
{
    u_int16_t request_buffer_size;
    u_int16_t max_path_length;
    u_int32_t max_header_key_length;
    u_int32_t max_header_value_length;
    u_int32_t max_headers_total_length;
    u_int16_t max_header_count;
};

struct HTTPServerConfig
{
    u_int16_t port;
    u_int16_t num_threads;
    u_int16_t max_request_queue_size;
    struct HttpRequestParserConfig parser_config;
};

typedef struct
{
    int server_fd;
    struct sockaddr_in address;
    int addrlen;

    struct HTTPServerConfig server_options;

    Router *router;

    // FIXME do we need more?
    // RouteTable *_table;
} HTTPServer;

extern HTTPServer *HTTPServerInit(struct HTTPServerConfig server_options);
extern HTTPServer *HTTPServerDefaultInit(u_int16_t port);
extern void HTTPServerFree(HTTPServer *);
extern int HTTPServerStart(HTTPServer *);

// thread
enum ThreadPolicy
{
    FIFO = 0
};

typedef struct
{
    enum ThreadPolicy policy;
    int buffer_size;
    int curr_size;
    Queue *buffer;
    volatile sig_atomic_t cerver_running;
} Scheduler;

typedef struct
{
    int num_threads;
    int working_threads;
    pthread_t *pool;
    pthread_mutex_t LOCK;
    pthread_cond_t FILL;
    pthread_cond_t EMPTY;
    pthread_cond_t SIG;
} ThreadPool;

extern ThreadPool *ThreadPoolInit(int);
extern void ThreadPoolShutdown(ThreadPool *thread_pool);
extern void ThreadPoolFree(ThreadPool *thread_pool);
extern void ThreadsStart(Router *router, Scheduler *, ThreadPool *,
                         struct HttpRequestParserConfig parser_config);
extern Scheduler *SchedulerInit(enum ThreadPolicy, int);
extern void ScheduleRequestToBeHandled(Scheduler *, ThreadPool *, int);
extern void CompleteAlreadyScheduledRequests(Scheduler *, ThreadPool *);
extern int AcceptRequest(Scheduler *, ThreadPool *);
extern void SchedulerFree(Scheduler *);

typedef struct
{
    Scheduler *scheduler;
    ThreadPool *workers;
    int worker_number;
    Router *router;
    struct HttpRequestParserConfig parser_config;
} ThreadArg;

extern void *ThreadWorker(void *arg);

///
extern void HandleRequest(Router *router, int client_socket,
                          struct HttpRequestParserConfig parser_config);
extern void HandleGenericError(int, enum HTTPCode);
extern void HandleStaticPath(int client_socket, char *path);
extern void SendResponse(HTTPResponse *);

// parser

enum HTTPRequestParserReturn
{
    HTTPRequestParserReturnDone = 0,
    HTTPRequestParserReturnError = 1,
    HTTPRequestParserReturnHungry = 2,
};

enum HTTPRequestParserState
{
    HTTPRequestParserStateStartStream,
    HTTPRequestParserStateMethod,
    HTTPRequestParserStatePath,
    HTTPRequestParserStateVersion,
    HTTPRequestParserStateLineFeed,
    HTTPRequestParserStateNewLine,
    HTTPRequestParserStateHeaderKey,
    HTTPRequestParserStateHeaderValue,
    HTTPRequestParserStateLineFeedEnd,
    HTTPRequestParserStateNewLineEnd,
    HTTPRequestParserStateBodyFixed,
    HTTPRequestParserStateBodyChunked,
    HTTPRequestParserStateEndStream,
    HTTPRequestParserStateError,
};

typedef struct
{
    enum HTTPRequestParserState state;
    char hold_linefeed_newline;
    size_t buffer_cursor;
    DynString *hold;
    size_t hold_cursor;
    char *header_key;

    struct
    {
        size_t content_length;
        size_t content_length_cursor;
        uint8_t *value;
    } body;

    struct HttpRequestParserConfig config;
} HTTPRequestParser;

HTTPRequestParser *HTTPRequestParserInit(struct HttpRequestParserConfig config);
extern void HTTPRequestParserFree(HTTPRequestParser *parser);
enum HTTPRequestParserReturn HTTPRequestParserParse(HTTPRequestParser *parser,
                                                    HTTPRequest *request,
                                                    char *buffer,
                                                    size_t buffer_len);

/// @cond INTERNAL
extern void TestHTTPRequestParser();
/// @endcond

extern void HTTPRequestParseQueryParamsFromFullPath(HTTPRequest *request);

/// @cond INTERNAL
extern void TestHTTPRequestParseQueryParamsFromFullPath();
/// @endcond

// version
extern bool IsHTTPVersionValid(char *version, size_t version_length);

/// @cond INTERNAL
extern void TestIsHTTPVersionValid();
/// @endcond

#endif
