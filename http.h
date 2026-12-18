#ifndef SL_HTTP_H
#define SL_HTTP_H

#include "standardloop/dynstring.h"
#include <netinet/in.h> // sockaddr_in
#include <standardloop/collections.h>
#include <stdbool.h>
#include <sys/_types/_u_int16_t.h>

#define BUFFER_SIZE 1024
#define MAX_LINE_LENGTH 50
#define ERROR_SIZE_T 0

extern const char *BAD_GATEWAY_STRING;
extern const char *NOT_FOUND_STRING;
extern const char *BAD_REQUEST_STRING;
extern const char *METHOD_NOT_SUPP_STRING;

// codes
enum HTTPCode
{
    // // Init
    HTTPCodeInitValue = 0,

    // 1XX
    HTTPCodeContinue = 100,
    // FIXME: 102?
    HTTPCodeSwitchingProtocols = 101,
    HTTPCodeProcessing = 102,
    HTTPCodeEarlyHints = 103,

    // 2XX
    HTTPCodeOK = 200,
    HTTPCodeCreated = 201,
    HTTPCodeAccepted = 202,
    HTTPCodeNonAuthoritativeInformation = 203,
    HTTPCodeNoContent = 204,
    HTTPCodeResetContent = 205,
    HTTPCodePartialContent = 206,
    HTTPCodeMultiStatus = 207,
    HTTPCodeAlreadyReported = 208,
    HTTPCodeIMUsed = 226,

    // 3XX
    HTTPCodeMultipleChoices = 300,
    HTTPCodeMovedPermanently = 301,
    HTTPCodeFound = 302,
    HTTPCodeSeeOther = 303,
    HTTPCodeNotModified = 304,
    HTTPCodeUseProxy = 305, // DEPRECATED
    HTTPCodeunused = 306,   // DEPRECATED
    HTTPCodeTemporaryRedirect = 307,
    HTTPCodePermanentRedirect = 308,

    // 4XX
    HTTPCodeBadRequest = 400,
    HTTPCodeUnauthorized = 401,
    HTTPCodePaymentRequired = 402,
    HTTPCodeForbidden = 403,
    HTTPCodeNotFound = 404,
    HTTPCodeMethodNotAllowed = 405,
    HTTPCodeNotAcceptable = 406,
    HTTPCodeProxyAuthenticationRequired = 407,
    HTTPCodeRequestTimeout = 408,
    HTTPCodeConflict = 409,
    HTTPCodeGone = 410,
    HTTPCodeLengthRequired = 411,
    HTTPCodePreconditionFailed = 412,
    HTTPCodeContentTooLarge = 413,
    HTTPCodePayloadTooLarge = 413,
    HTTPCodeURITooLong = 414,
    HTTPCodeUnsupportedMediaType = 415,
    HTTPCodeRangeNotSatisfiable = 416,
    HTTPCodeExpectationFailed = 417,
    HTTPCodeImATeapot = 418,
    HTTPCodeMisdirectedRequest = 421,
    HTTPCodeUnprocessableContent = 422,
    HTTPCodeUnprocessableEntity = 422,
    HTTPCodeLocked = 423,
    HTTPCodeFailedDependency = 424,
    HTTPCodeTooEarly = 425,
    HTTPCodeUpgradeRequired = 426,
    HTTPCodePreconditionRequired = 428,
    HTTPCodeTooManyRequests = 429,
    HTTPCodeRequestHeaderFieldsTooLarge = 431,
    HTTPCodeUnavailableForLegalReasons = 451,

    // 5XX
    HTTPCodeInternalServerError = 500,
    HTTPCodeNotImplemented = 501,
    HTTPCodeBadGateway = 502,
    HTTPCodeServiceUnavailable = 503,
    HTTPCodeGatewayTimeout = 504,
    HTTPCodeHTTPVersionNotSupported = 505,
    HTTPCodeVariantAlsoNegotiates = 506,
    HTTPCodeInsufficientStorage = 507,
    HTTPCodeLoopDetected = 508,
    HTTPCodeNotExtended = 510,
    HTTPCodeNetworkAuthenticationRequired = 511,
};

extern char const *HTTPClass(enum HTTPCode);
extern char const *HTTPStatusCodeToString(enum HTTPCode, bool);
///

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
    // void *body;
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
