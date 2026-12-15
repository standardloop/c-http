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
    // HTTPCerverDefault = -1,

    // 1XX
    HTTPContinue = 100,
    // FIXME: 102?
    HTTPSwitchingProtocols = 101,
    HTTPProcessing = 102,
    HTTPEarlyHints = 103,

    // 2XX
    HTTPOK = 200,
    HTTPCreated = 201,
    HTTPAccepted = 202,
    HTTPNonAuthoritativeInformation = 203,
    HTTPNoContent = 204,
    HTTPResetContent = 205,
    HTTPPartialContent = 206,
    HTTPMultiStatus = 207,
    HTTPAlreadyReported = 208,
    HTTPIMUsed = 226,

    // 3XX
    HTTPMultipleChoices = 300,
    HTTPMovedPermanently = 301,
    HTTPFound = 302,
    HTTPSeeOther = 303,
    HTTPNotModified = 304,
    HTTPUseProxy = 305, // DEPRECATED
    HTTPunused = 306,   // DEPRECATED
    HTTPTemporaryRedirect = 307,
    HTTPPermanentRedirect = 308,

    // 4XX
    HTTPBadRequest = 400,
    HTTPUnauthorized = 401,
    HTTPPaymentRequired = 402,
    HTTPForbidden = 403,
    HTTPNotFound = 404,
    HTTPMethodNotAllowed = 405,
    HTTPNotAcceptable = 406,
    HTTPProxyAuthenticationRequired = 407,
    HTTPRequestTimeout = 408,
    HTTPConflict = 409,
    HTTPGone = 410,
    HTTPLengthRequired = 411,
    HTTPPreconditionFailed = 412,
    HTTPContentTooLarge = 413,
    HTTPPayloadTooLarge = 413,
    HTTPURITooLong = 414,
    HTTPUnsupportedMediaType = 415,
    HTTPRangeNotSatisfiable = 416,
    HTTPExpectationFailed = 417,
    HTTPImATeapot = 418,
    HTTPMisdirectedRequest = 421,
    HTTPUnprocessableContent = 422,
    HTTPUnprocessableEntity = 422,
    HTTPLocked = 423,
    HTTPFailedDependency = 424,
    HTTPTooEarly = 425,
    HTTPUpgradeRequired = 426,
    HTTPPreconditionRequired = 428,
    HTTPTooManyRequests = 429,
    HTTPRequestHeaderFieldsTooLarge = 431,
    HTTPUnavailableForLegalReasons = 451,

    // 5XX
    HTTPInternalServerError = 500,
    HTTPNotImplemented = 501,
    HTTPBadGateway = 502,
    HTTPServiceUnavailable = 503,
    HTTPGatewayTimeout = 504,
    HTTPHTTPVersionNotSupported = 505,
    HTTPVariantAlsoNegotiates = 506,
    HTTPInsufficientStorage = 507,
    HTTPLoopDetected = 508,
    HTTPNotExtended = 510,
    HTTPNetworkAuthenticationRequired = 511,
};

extern char *HTTPClass(enum HTTPCode);
extern char *HTTPStatusCodeToString(enum HTTPCode, bool);
///

enum HTTPMethod
{
    HTTPGET,
    HTTPHEAD,
    HTTPPOST,
    HTTPPUT,
    HTTPDELETE,
    HTTPCONNECT,
    HTTPOPTIONS,
    HTTPTRACE,
    HTTPPATCH,
    HTTPFAKE
};

extern char *HTTPMethodToStr(enum HTTPMethod);
extern enum HTTPMethod HTTPStrToMethod(char *);

typedef struct
{
    int client_socket;
    enum HTTPMethod method;
    char *full_path;
    char *path;
    HashMap *query_params;
    char *version;  // 1.1
    char *host;     // localhost
    u_int16_t port; // 8080
    enum HTTPCode bail_resp_code;
    HashMap *headers;
    // JSON *body; // for now only support JSON body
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

struct HttpRequestParserConfig
{
    u_int16_t request_buffer_size;
    u_int16_t max_path_length;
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
    HTTPRequestParserStateHeaderKey,
    HTTPRequestParserStateHeaderValue,
    HTTPRequestParserStateBody,
    HTTPRequestParserStateEndStream,
    HTTPRequestParserStateError,
};

typedef struct
{
    enum HTTPRequestParserState state;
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

#endif
