# API Reference

## Classes

| Name                                                  | Description |
| ----------------------------------------------------- | ----------- |
| [`Route`](#route)                                     |             |
| [`Router`](#router)                                   |             |
| [`Scheduler`](#scheduler)                             |             |
| [`ThreadArg`](#threadarg)                             |             |
| [`RouteParam`](#routeparam)                           |             |
| [`RouteTable`](#routetable)                           |             |
| [`ThreadPool`](#threadpool)                           |             |
| [`HTTPServer`](#httpserver)                           |             |
| [`HTTPRequest`](#httprequest)                         |             |
| [`HTTPResponse`](#httpresponse)                       |             |
| [`HTTPServerConfig`](#httpserverconfig)               |             |
| [`HTTPRequestParser`](#httprequestparser)             |             |
| [`HttpRequestParserConfig`](#httprequestparserconfig) |             |

## Macros

---

### BUFFER_SIZE

```cpp
#define BUFFER_SIZE 1024
```

---

### MAX_LINE_LENGTH

```cpp
#define MAX_LINE_LENGTH 50
```

---

### ERROR_SIZE_T

```cpp
#define ERROR_SIZE_T 0
```

---

### ROUTER_ERROR

```cpp
#define ROUTER_ERROR -1
```

---

### HTTP_REQUEST_PARSER_DEFAULT_CONFIG

```cpp
#define HTTP_REQUEST_PARSER_DEFAULT_CONFIG (struct HttpRequestParserConfig){.request_buffer_size = 1024,       \
                                 .max_path_length = 2000,           \
                                 .max_header_key_length = 256,      \
                                 .max_header_value_length = 8192,   \
                                 .max_headers_total_length = 65536, \
                                 .max_header_count = 100}
```

## Enumerations

---

### HTTPCode

```cpp
enum HTTPCode
```

| Value                                   | Description |
| --------------------------------------- | ----------- |
| `HTTPCodeInitValue`                     |             |
| `HTTPCodeContinue`                      |             |
| `HTTPCodeSwitchingProtocols`            |             |
| `HTTPCodeProcessing`                    |             |
| `HTTPCodeEarlyHints`                    |             |
| `HTTPCodeOK`                            |             |
| `HTTPCodeCreated`                       |             |
| `HTTPCodeAccepted`                      |             |
| `HTTPCodeNonAuthoritativeInformation`   |             |
| `HTTPCodeNoContent`                     |             |
| `HTTPCodeResetContent`                  |             |
| `HTTPCodePartialContent`                |             |
| `HTTPCodeMultiStatus`                   |             |
| `HTTPCodeAlreadyReported`               |             |
| `HTTPCodeIMUsed`                        |             |
| `HTTPCodeMultipleChoices`               |             |
| `HTTPCodeMovedPermanently`              |             |
| `HTTPCodeFound`                         |             |
| `HTTPCodeSeeOther`                      |             |
| `HTTPCodeNotModified`                   |             |
| `HTTPCodeUseProxy`                      |             |
| `HTTPCodeunused`                        |             |
| `HTTPCodeTemporaryRedirect`             |             |
| `HTTPCodePermanentRedirect`             |             |
| `HTTPCodeBadRequest`                    |             |
| `HTTPCodeUnauthorized`                  |             |
| `HTTPCodePaymentRequired`               |             |
| `HTTPCodeForbidden`                     |             |
| `HTTPCodeNotFound`                      |             |
| `HTTPCodeMethodNotAllowed`              |             |
| `HTTPCodeNotAcceptable`                 |             |
| `HTTPCodeProxyAuthenticationRequired`   |             |
| `HTTPCodeRequestTimeout`                |             |
| `HTTPCodeConflict`                      |             |
| `HTTPCodeGone`                          |             |
| `HTTPCodeLengthRequired`                |             |
| `HTTPCodePreconditionFailed`            |             |
| `HTTPCodeContentTooLarge`               |             |
| `HTTPCodePayloadTooLarge`               |             |
| `HTTPCodeURITooLong`                    |             |
| `HTTPCodeUnsupportedMediaType`          |             |
| `HTTPCodeRangeNotSatisfiable`           |             |
| `HTTPCodeExpectationFailed`             |             |
| `HTTPCodeImATeapot`                     |             |
| `HTTPCodeMisdirectedRequest`            |             |
| `HTTPCodeUnprocessableContent`          |             |
| `HTTPCodeUnprocessableEntity`           |             |
| `HTTPCodeLocked`                        |             |
| `HTTPCodeFailedDependency`              |             |
| `HTTPCodeTooEarly`                      |             |
| `HTTPCodeUpgradeRequired`               |             |
| `HTTPCodePreconditionRequired`          |             |
| `HTTPCodeTooManyRequests`               |             |
| `HTTPCodeRequestHeaderFieldsTooLarge`   |             |
| `HTTPCodeUnavailableForLegalReasons`    |             |
| `HTTPCodeInternalServerError`           |             |
| `HTTPCodeNotImplemented`                |             |
| `HTTPCodeBadGateway`                    |             |
| `HTTPCodeServiceUnavailable`            |             |
| `HTTPCodeGatewayTimeout`                |             |
| `HTTPCodeHTTPVersionNotSupported`       |             |
| `HTTPCodeVariantAlsoNegotiates`         |             |
| `HTTPCodeInsufficientStorage`           |             |
| `HTTPCodeLoopDetected`                  |             |
| `HTTPCodeNotExtended`                   |             |
| `HTTPCodeNetworkAuthenticationRequired` |             |

---

### HTTPMethod

```cpp
enum HTTPMethod
```

| Value               | Description |
| ------------------- | ----------- |
| `HTTPMethodInit`    |             |
| `HTTPMethodGET`     |             |
| `HTTPMethodHEAD`    |             |
| `HTTPMethodPOST`    |             |
| `HTTPMethodPUT`     |             |
| `HTTPMethodDELETE`  |             |
| `HTTPMethodCONNECT` |             |
| `HTTPMethodOPTIONS` |             |
| `HTTPMethodTRACE`   |             |
| `HTTPMethodPATCH`   |             |

---

### ThreadPolicy

```cpp
enum ThreadPolicy
```

| Value  | Description |
| ------ | ----------- |
| `FIFO` |             |

---

### HTTPRequestParserReturn

```cpp
enum HTTPRequestParserReturn
```

| Value                           | Description |
| ------------------------------- | ----------- |
| `HTTPRequestParserReturnDone`   |             |
| `HTTPRequestParserReturnError`  |             |
| `HTTPRequestParserReturnHungry` |             |

---

### HTTPRequestParserState

```cpp
enum HTTPRequestParserState
```

| Value                               | Description |
| ----------------------------------- | ----------- |
| `HTTPRequestParserStateStartStream` |             |
| `HTTPRequestParserStateMethod`      |             |
| `HTTPRequestParserStatePath`        |             |
| `HTTPRequestParserStateVersion`     |             |
| `HTTPRequestParserStateLineFeed`    |             |
| `HTTPRequestParserStateNewLine`     |             |
| `HTTPRequestParserStateHeaderKey`   |             |
| `HTTPRequestParserStateHeaderValue` |             |
| `HTTPRequestParserStateLineFeedEnd` |             |
| `HTTPRequestParserStateNewLineEnd`  |             |
| `HTTPRequestParserStateBodyFixed`   |             |
| `HTTPRequestParserStateBodyChunked` |             |
| `HTTPRequestParserStateEndStream`   |             |
| `HTTPRequestParserStateError`       |             |

## Typedefs

---

### RouteHandler

```cpp
using RouteHandler = void
```

## Functions

---

### HTTPClass

```cpp
char const * HTTPClass(enum HTTPCode)
```

---

### HTTPStatusCodeToString

```cpp
char const * HTTPStatusCodeToString(enum HTTPCode, bool)
```

---

### HTTPMethodToStr

```cpp
char * HTTPMethodToStr(enum HTTPMethod)
```

---

### HTTPStrToMethod

```cpp
enum HTTPMethod HTTPStrToMethod(char *)
```

---

### HTTPRequestInit

```cpp
HTTPRequest * HTTPRequestInit()
```

---

### HTTPRequestFree

```cpp
void HTTPRequestFree(HTTPRequest *)
```

---

### HTTPRequestPrint

```cpp
void HTTPRequestPrint(HTTPRequest *)
```

---

### HTTPResponseFree

```cpp
void HTTPResponseFree(HTTPResponse *)
```

---

### HTTPResponseInit

```cpp
HTTPResponse * HTTPResponseInit()
```

---

### HTTPResponseToString

```cpp
char * HTTPResponseToString(HTTPResponse *)
```

---

### RouterInit

```cpp
Router * RouterInit()
```

---

### RouterFree

```cpp
void RouterFree(Router *)
```

---

### InitRouteTable

```cpp
RouteTable * InitRouteTable(enum HTTPMethod, int)
```

---

### PrintRouteTable

```cpp
void PrintRouteTable(RouteTable * tabe)
```

---

### AddRouteToTable

```cpp
int AddRouteToTable(RouteTable *, char *, RouteHandler *)
```

---

### GetRouteFromTable

```cpp
Route * GetRouteFromTable(RouteTable *, char *)
```

---

### HTTPServerInit

```cpp
HTTPServer * HTTPServerInit(struct HTTPServerConfig server_options)
```

---

### HTTPServerDefaultInit

```cpp
HTTPServer * HTTPServerDefaultInit(u_int16_t port)
```

---

### HTTPServerFree

```cpp
void HTTPServerFree(HTTPServer *)
```

---

### HTTPServerStart

```cpp
int HTTPServerStart(HTTPServer *)
```

---

### ThreadPoolInit

```cpp
ThreadPool * ThreadPoolInit(int)
```

---

### ThreadPoolShutdown

```cpp
void ThreadPoolShutdown(ThreadPool * thread_pool)
```

---

### ThreadPoolFree

```cpp
void ThreadPoolFree(ThreadPool * thread_pool)
```

---

### ThreadsStart

```cpp
void ThreadsStart(Router * router, Scheduler *, ThreadPool *, struct HttpRequestParserConfig parser_config)
```

---

### SchedulerInit

```cpp
Scheduler * SchedulerInit(enum ThreadPolicy, int)
```

---

### ScheduleRequestToBeHandled

```cpp
void ScheduleRequestToBeHandled(Scheduler *, ThreadPool *, int)
```

---

### CompleteAlreadyScheduledRequests

```cpp
void CompleteAlreadyScheduledRequests(Scheduler *, ThreadPool *)
```

---

### AcceptRequest

```cpp
int AcceptRequest(Scheduler *, ThreadPool *)
```

---

### SchedulerFree

```cpp
void SchedulerFree(Scheduler *)
```

---

### ThreadWorker

```cpp
void * ThreadWorker(void * arg)
```

---

### HandleRequest

```cpp
void HandleRequest(Router * router, int client_socket, struct HttpRequestParserConfig parser_config)
```

---

### HandleGenericError

```cpp
void HandleGenericError(int, enum HTTPCode)
```

---

### HandleStaticPath

```cpp
void HandleStaticPath(int client_socket, char * path)
```

---

### SendResponse

```cpp
void SendResponse(HTTPResponse *)
```

---

### HTTPRequestParserInit

```cpp
HTTPRequestParser * HTTPRequestParserInit(struct HttpRequestParserConfig config)
```

---

### HTTPRequestParserFree

```cpp
void HTTPRequestParserFree(HTTPRequestParser * parser)
```

---

### HTTPRequestParserParse

```cpp
enum HTTPRequestParserReturn HTTPRequestParserParse(HTTPRequestParser * parser, HTTPRequest * request, char * buffer, size_t buffer_len)
```

---

### HTTPRequestParseQueryParamsFromFullPath

```cpp
void HTTPRequestParseQueryParamsFromFullPath(HTTPRequest * request)
```

---

### IsHTTPVersionValid

```cpp
bool IsHTTPVersionValid(char * version, size_t version_length)
```

## Variables

---

### BAD_GATEWAY_STRING

```cpp
const char * BAD_GATEWAY_STRING
```

---

### NOT_FOUND_STRING

```cpp
const char * NOT_FOUND_STRING
```

---

### BAD_REQUEST_STRING

```cpp
const char * BAD_REQUEST_STRING
```

---

### METHOD_NOT_SUPP_STRING

```cpp
const char * METHOD_NOT_SUPP_STRING
```

## Route

```cpp
struct Route
```

### Public Attributes

| Return           | Name                          | Description |
| ---------------- | ----------------------------- | ----------- |
| `struct route *` | [`next`](#next)               |             |
| `RouteParam *`   | [`params`](#params)           |             |
| `char *`         | [`route_regex`](#route_regex) |             |
| `RouteHandler *` | [`handler`](#handler)         |             |

---

#### next

```cpp
struct route * next
```

---

#### params

```cpp
RouteParam * params
```

---

#### route_regex

```cpp
char * route_regex
```

---

#### handler

```cpp
RouteHandler * handler
```

## Router

```cpp
struct Router
```

### Public Attributes

| Return         | Name                              | Description |
| -------------- | --------------------------------- | ----------- |
| `RouteTable *` | [`head_table`](#head_table)       |             |
| `RouteTable *` | [`get_table`](#get_table)         |             |
| `RouteTable *` | [`options_table`](#options_table) |             |
| `RouteTable *` | [`post_table`](#post_table)       |             |
| `RouteTable *` | [`put_table`](#put_table)         |             |
| `RouteTable *` | [`delete_table`](#delete_table)   |             |
| `RouteTable *` | [`connect_table`](#connect_table) |             |
| `RouteTable *` | [`patch_table`](#patch_table)     |             |
| `RouteTable *` | [`trace_table`](#trace_table)     |             |

---

#### head_table

```cpp
RouteTable * head_table
```

---

#### get_table

```cpp
RouteTable * get_table
```

---

#### options_table

```cpp
RouteTable * options_table
```

---

#### post_table

```cpp
RouteTable * post_table
```

---

#### put_table

```cpp
RouteTable * put_table
```

---

#### delete_table

```cpp
RouteTable * delete_table
```

---

#### connect_table

```cpp
RouteTable * connect_table
```

---

#### patch_table

```cpp
RouteTable * patch_table
```

---

#### trace_table

```cpp
RouteTable * trace_table
```

## Scheduler

```cpp
struct Scheduler
```

### Public Attributes

| Return                  | Name                                | Description |
| ----------------------- | ----------------------------------- | ----------- |
| `enum ThreadPolicy`     | [`policy`](#policy)                 |             |
| `int`                   | [`buffer_size`](#buffer_size-1)     |             |
| `int`                   | [`curr_size`](#curr_size)           |             |
| `Queue *`               | [`buffer`](#buffer)                 |             |
| `volatile sig_atomic_t` | [`cerver_running`](#cerver_running) |             |

---

#### policy

```cpp
enum ThreadPolicy policy
```

---

#### buffer_size

```cpp
int buffer_size
```

---

#### curr_size

```cpp
int curr_size
```

---

#### buffer

```cpp
Queue * buffer
```

---

#### cerver_running

```cpp
volatile sig_atomic_t cerver_running
```

## ThreadArg

```cpp
struct ThreadArg
```

### Public Attributes

| Return                           | Name                              | Description |
| -------------------------------- | --------------------------------- | ----------- |
| `Scheduler *`                    | [`scheduler`](#scheduler-1)       |             |
| `ThreadPool *`                   | [`workers`](#workers)             |             |
| `int`                            | [`worker_number`](#worker_number) |             |
| `Router *`                       | [`router`](#router-1)             |             |
| `struct HttpRequestParserConfig` | [`parser_config`](#parser_config) |             |

---

#### scheduler

```cpp
Scheduler * scheduler
```

---

#### workers

```cpp
ThreadPool * workers
```

---

#### worker_number

```cpp
int worker_number
```

---

#### router

```cpp
Router * router
```

---

#### parser_config

```cpp
struct HttpRequestParserConfig parser_config
```

## RouteParam

```cpp
struct RouteParam
```

### Public Attributes

| Return   | Name                        | Description |
| -------- | --------------------------- | ----------- |
| `char *` | [`param_name`](#param_name) |             |
| `int`    | [`path_index`](#path_index) |             |

---

#### param_name

```cpp
char * param_name
```

---

#### path_index

```cpp
int path_index
```

## RouteTable

```cpp
struct RouteTable
```

### Public Attributes

| Return            | Name                | Description |
| ----------------- | ------------------- | ----------- |
| `Route *`         | [`routes`](#routes) |             |
| `int`             | [`size`](#size)     |             |
| `int`             | [`max`](#max)       |             |
| `enum HTTPMethod` | [`method`](#method) |             |

---

#### routes

```cpp
Route * routes
```

---

#### size

```cpp
int size
```

---

#### max

```cpp
int max
```

---

#### method

```cpp
enum HTTPMethod method
```

## ThreadPool

```cpp
struct ThreadPool
```

### Public Attributes

| Return            | Name                                  | Description |
| ----------------- | ------------------------------------- | ----------- |
| `int`             | [`num_threads`](#num_threads)         |             |
| `int`             | [`working_threads`](#working_threads) |             |
| `pthread_t *`     | [`pool`](#pool)                       |             |
| `pthread_mutex_t` | [`LOCK`](#lock)                       |             |
| `pthread_cond_t`  | [`FILL`](#fill)                       |             |
| `pthread_cond_t`  | [`EMPTY`](#empty)                     |             |
| `pthread_cond_t`  | [`SIG`](#sig)                         |             |

---

#### num_threads

```cpp
int num_threads
```

---

#### working_threads

```cpp
int working_threads
```

---

#### pool

```cpp
pthread_t * pool
```

---

#### LOCK

```cpp
pthread_mutex_t LOCK
```

---

#### FILL

```cpp
pthread_cond_t FILL
```

---

#### EMPTY

```cpp
pthread_cond_t EMPTY
```

---

#### SIG

```cpp
pthread_cond_t SIG
```

## HTTPServer

```cpp
struct HTTPServer
```

### Public Attributes

| Return                    | Name                                | Description |
| ------------------------- | ----------------------------------- | ----------- |
| `int`                     | [`server_fd`](#server_fd)           |             |
| `struct sockaddr_in`      | [`address`](#address)               |             |
| `int`                     | [`addrlen`](#addrlen)               |             |
| `struct HTTPServerConfig` | [`server_options`](#server_options) |             |
| `Router *`                | [`router`](#router-2)               |             |

---

#### server_fd

```cpp
int server_fd
```

---

#### address

```cpp
struct sockaddr_in address
```

---

#### addrlen

```cpp
int addrlen
```

---

#### server_options

```cpp
struct HTTPServerConfig server_options
```

---

#### router

```cpp
Router * router
```

## HTTPRequest

```cpp
struct HTTPRequest
```

### Public Attributes

| Return            | Name                                | Description |
| ----------------- | ----------------------------------- | ----------- |
| `int`             | [`client_socket`](#client_socket)   |             |
| `enum HTTPMethod` | [`method`](#method-1)               |             |
| `char *`          | [`full_path`](#full_path)           |             |
| `char *`          | [`path`](#path)                     |             |
| `HashMap *`       | [`query_params`](#query_params)     |             |
| `char *`          | [`version`](#version)               |             |
| `char *`          | [`host`](#host)                     |             |
| `u_int16_t`       | [`port`](#port)                     |             |
| `enum HTTPCode`   | [`bail_resp_code`](#bail_resp_code) |             |
| `HashMap *`       | [`headers`](#headers)               |             |
| `HashMap *`       | [`path_params`](#path_params)       |             |

---

#### client_socket

```cpp
int client_socket
```

---

#### method

```cpp
enum HTTPMethod method
```

---

#### full_path

```cpp
char * full_path
```

---

#### path

```cpp
char * path
```

---

#### query_params

```cpp
HashMap * query_params
```

---

#### version

```cpp
char * version
```

---

#### host

```cpp
char * host
```

---

#### port

```cpp
u_int16_t port
```

---

#### bail_resp_code

```cpp
enum HTTPCode bail_resp_code
```

---

#### headers

```cpp
HashMap * headers
```

---

#### path_params

```cpp
HashMap * path_params
```

## HTTPResponse

```cpp
struct HTTPResponse
```

### Public Attributes

| Return          | Name                                | Description |
| --------------- | ----------------------------------- | ----------- |
| `int`           | [`client_socket`](#client_socket-1) |             |
| `char *`        | [`version`](#version-1)             |             |
| `enum HTTPCode` | [`response_code`](#response_code)   |             |
| `HashMap *`     | [`headers`](#headers-1)             |             |
| `char *`        | [`body`](#body)                     |             |

---

#### client_socket

```cpp
int client_socket
```

---

#### version

```cpp
char * version
```

---

#### response_code

```cpp
enum HTTPCode response_code
```

---

#### headers

```cpp
HashMap * headers
```

---

#### body

```cpp
char * body
```

## HTTPServerConfig

```cpp
struct HTTPServerConfig
```

### Public Attributes

| Return                           | Name                                                | Description |
| -------------------------------- | --------------------------------------------------- | ----------- |
| `u_int16_t`                      | [`port`](#port-1)                                   |             |
| `u_int16_t`                      | [`num_threads`](#num_threads-1)                     |             |
| `u_int16_t`                      | [`max_request_queue_size`](#max_request_queue_size) |             |
| `struct HttpRequestParserConfig` | [`parser_config`](#parser_config-1)                 |             |

---

#### port

```cpp
u_int16_t port
```

---

#### num_threads

```cpp
u_int16_t num_threads
```

---

#### max_request_queue_size

```cpp
u_int16_t max_request_queue_size
```

---

#### parser_config

```cpp
struct HttpRequestParserConfig parser_config
```

## HTTPRequestParser

```cpp
struct HTTPRequestParser
```

### Public Attributes

| Return                           | Name                                              | Description |
| -------------------------------- | ------------------------------------------------- | ----------- |
| `enum HTTPRequestParserState`    | [`state`](#state)                                 |             |
| `char`                           | [`hold_linefeed_newline`](#hold_linefeed_newline) |             |
| `size_t`                         | [`buffer_cursor`](#buffer_cursor)                 |             |
| `DynString *`                    | [`hold`](#hold)                                   |             |
| `size_t`                         | [`hold_cursor`](#hold_cursor)                     |             |
| `char *`                         | [`header_key`](#header_key)                       |             |
| `struct HttpRequestParserConfig` | [`config`](#config)                               |             |

---

#### state

```cpp
enum HTTPRequestParserState state
```

---

#### hold_linefeed_newline

```cpp
char hold_linefeed_newline
```

---

#### buffer_cursor

```cpp
size_t buffer_cursor
```

---

#### hold

```cpp
DynString * hold
```

---

#### hold_cursor

```cpp
size_t hold_cursor
```

---

#### header_key

```cpp
char * header_key
```

---

#### config

```cpp
struct HttpRequestParserConfig config
```

## HttpRequestParserConfig

```cpp
struct HttpRequestParserConfig
```

### Public Attributes

| Return      | Name                                                    | Description |
| ----------- | ------------------------------------------------------- | ----------- |
| `u_int16_t` | [`request_buffer_size`](#request_buffer_size)           |             |
| `u_int16_t` | [`max_path_length`](#max_path_length)                   |             |
| `u_int32_t` | [`max_header_key_length`](#max_header_key_length)       |             |
| `u_int32_t` | [`max_header_value_length`](#max_header_value_length)   |             |
| `u_int32_t` | [`max_headers_total_length`](#max_headers_total_length) |             |
| `u_int16_t` | [`max_header_count`](#max_header_count)                 |             |

---

#### request_buffer_size

```cpp
u_int16_t request_buffer_size
```

---

#### max_path_length

```cpp
u_int16_t max_path_length
```

---

#### max_header_key_length

```cpp
u_int32_t max_header_key_length
```

---

#### max_header_value_length

```cpp
u_int32_t max_header_value_length
```

---

#### max_headers_total_length

```cpp
u_int32_t max_headers_total_length
```

---

#### max_header_count

```cpp
u_int16_t max_header_count
```
