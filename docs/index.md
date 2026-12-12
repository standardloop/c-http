# API Reference

## Classes

| Name                                      | Description |
| ----------------------------------------- | ----------- |
| [`Route`](#route)                         |             |
| [`Router`](#router)                       |             |
| [`Scheduler`](#scheduler)                 |             |
| [`ThreadArg`](#threadarg)                 |             |
| [`RouteParam`](#routeparam)               |             |
| [`RouteTable`](#routetable)               |             |
| [`ThreadPool`](#threadpool)               |             |
| [`HTTPServer`](#httpserver)               |             |
| [`HTTPRequest`](#httprequest)             |             |
| [`HTTPResponse`](#httpresponse)           |             |
| [`HTTPRequestParser`](#httprequestparser) |             |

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

## Enumerations

---

### HTTPCode

```cpp
enum HTTPCode
```

| Value                               | Description |
| ----------------------------------- | ----------- |
| `HTTPContinue`                      |             |
| `HTTPSwitchingProtocols`            |             |
| `HTTPProcessing`                    |             |
| `HTTPEarlyHints`                    |             |
| `HTTPOK`                            |             |
| `HTTPCreated`                       |             |
| `HTTPAccepted`                      |             |
| `HTTPNonAuthoritativeInformation`   |             |
| `HTTPNoContent`                     |             |
| `HTTPResetContent`                  |             |
| `HTTPPartialContent`                |             |
| `HTTPMultiStatus`                   |             |
| `HTTPAlreadyReported`               |             |
| `HTTPIMUsed`                        |             |
| `HTTPMultipleChoices`               |             |
| `HTTPMovedPermanently`              |             |
| `HTTPFound`                         |             |
| `HTTPSeeOther`                      |             |
| `HTTPNotModified`                   |             |
| `HTTPUseProxy`                      |             |
| `HTTPunused`                        |             |
| `HTTPTemporaryRedirect`             |             |
| `HTTPPermanentRedirect`             |             |
| `HTTPBadRequest`                    |             |
| `HTTPUnauthorized`                  |             |
| `HTTPPaymentRequired`               |             |
| `HTTPForbidden`                     |             |
| `HTTPNotFound`                      |             |
| `HTTPMethodNotAllowed`              |             |
| `HTTPNotAcceptable`                 |             |
| `HTTPProxyAuthenticationRequired`   |             |
| `HTTPRequestTimeout`                |             |
| `HTTPConflict`                      |             |
| `HTTPGone`                          |             |
| `HTTPLengthRequired`                |             |
| `HTTPPreconditionFailed`            |             |
| `HTTPContentTooLarge`               |             |
| `HTTPPayloadTooLarge`               |             |
| `HTTPURITooLong`                    |             |
| `HTTPUnsupportedMediaType`          |             |
| `HTTPRangeNotSatisfiable`           |             |
| `HTTPExpectationFailed`             |             |
| `HTTPImATeapot`                     |             |
| `HTTPMisdirectedRequest`            |             |
| `HTTPUnprocessableContent`          |             |
| `HTTPUnprocessableEntity`           |             |
| `HTTPLocked`                        |             |
| `HTTPFailedDependency`              |             |
| `HTTPTooEarly`                      |             |
| `HTTPUpgradeRequired`               |             |
| `HTTPPreconditionRequired`          |             |
| `HTTPTooManyRequests`               |             |
| `HTTPRequestHeaderFieldsTooLarge`   |             |
| `HTTPUnavailableForLegalReasons`    |             |
| `HTTPInternalServerError`           |             |
| `HTTPNotImplemented`                |             |
| `HTTPBadGateway`                    |             |
| `HTTPServiceUnavailable`            |             |
| `HTTPGatewayTimeout`                |             |
| `HTTPHTTPVersionNotSupported`       |             |
| `HTTPVariantAlsoNegotiates`         |             |
| `HTTPInsufficientStorage`           |             |
| `HTTPLoopDetected`                  |             |
| `HTTPNotExtended`                   |             |
| `HTTPNetworkAuthenticationRequired` |             |

---

### HTTPMethod

```cpp
enum HTTPMethod
```

| Value         | Description |
| ------------- | ----------- |
| `HTTPGET`     |             |
| `HTTPHEAD`    |             |
| `HTTPPOST`    |             |
| `HTTPPUT`     |             |
| `HTTPDELETE`  |             |
| `HTTPCONNECT` |             |
| `HTTPOPTIONS` |             |
| `HTTPTRACE`   |             |
| `HTTPPATCH`   |             |
| `HTTPFAKE`    |             |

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
| `HTTPRequestParserStateHeaderKey`   |             |
| `HTTPRequestParserStateHeaderValue` |             |
| `HTTPRequestParserStateBody`        |             |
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
char * HTTPClass(enum HTTPCode)
```

---

### HTTPStatusCodeToString

```cpp
char * HTTPStatusCodeToString(enum HTTPCode, bool)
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
HTTPServer * HTTPServerInit(int, int, int)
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
void ThreadsStart(Router * router, Scheduler *, ThreadPool *)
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
void HandleRequest(Router *, int)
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
HTTPRequestParser * HTTPRequestParserInit()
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

| Return         | Name                              | Description |
| -------------- | --------------------------------- | ----------- |
| `Scheduler *`  | [`scheduler`](#scheduler-1)       |             |
| `ThreadPool *` | [`workers`](#workers)             |             |
| `int`          | [`worker_number`](#worker_number) |             |
| `Router *`     | [`router`](#router-1)             |             |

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

| Return               | Name                                      | Description |
| -------------------- | ----------------------------------------- | ----------- |
| `int`                | [`server_fd`](#server_fd)                 |             |
| `struct sockaddr_in` | [`address`](#address)                     |             |
| `int`                | [`addrlen`](#addrlen)                     |             |
| `int`                | [`num_threads`](#num_threads-1)           |             |
| `int`                | [`queue_buffer_size`](#queue_buffer_size) |             |
| `Router *`           | [`router`](#router-2)                     |             |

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

#### num_threads

```cpp
int num_threads
```

---

#### queue_buffer_size

```cpp
int queue_buffer_size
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

## HTTPRequestParser

```cpp
struct HTTPRequestParser
```

### Public Attributes

| Return                        | Name                              | Description |
| ----------------------------- | --------------------------------- | ----------- |
| `enum HTTPRequestParserState` | [`state`](#state)                 |             |
| `size_t`                      | [`buffer_cursor`](#buffer_cursor) |             |
| `DynString *`                 | [`hold`](#hold)                   |             |
| `size_t`                      | [`hold_cursor`](#hold_cursor)     |             |
| `char *`                      | [`header_key`](#header_key)       |             |

---

#### state

```cpp
enum HTTPRequestParserState state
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
