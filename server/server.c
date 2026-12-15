#include <errno.h>
#include <netinet/in.h> // sockaddr_in
#include <pthread.h>
#include <signal.h> // signal polling for graceful shutdown
#include <stdio.h>
#include <stdlib.h> // EXIT_FAILURE
#include <string.h> // strlen()
#include <string.h>
#include <sys/_types/_u_int16_t.h>
#include <sys/socket.h> // socket() bind() listen() accept() sockaddr
#include <unistd.h>     // write() close()

#include <standardloop/logger.h>
#include <standardloop/util.h>

#include "../http.h"

volatile sig_atomic_t GLOBAL_SERVER_RUNNING = true;

static void httpServerSigHandler(int);

// NOTE: SIGKILL cannot be trapped
// TODO: Log is not safe inside this function
static void httpServerSigHandler(int signum)
{
    switch (signum)
    {
    case SIGINT:
        Log(ERROR, "SIGINT received!");
        break;
    case SIGTERM:
        Log(ERROR, "SIGTERM received!");
        break;
    default:
        break;
    }
    GLOBAL_SERVER_RUNNING = false;
}

HTTPServer *HTTPServerDefaultInit(u_int16_t port)
{
    return HTTPServerInit(
        (struct HTTPServerConfig){.port = port,
                                  .num_threads = 4,
                                  .max_request_queue_size = 10,
                                  .parser_config =
                                      {
                                          .request_buffer_size = 1024,
                                          .max_path_length = 2000,
                                      }

        });
}

HTTPServer *HTTPServerInit(struct HTTPServerConfig server_options)
{
    int server_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        Log(FATAL, "cannot create socker file descriptor");
        return NULL;
    }
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &(int){1},
                   sizeof(int)) < 0)
    {
        Log(FATAL, "couldn't set socket options");
        return NULL;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(server_options.port);

    memset(address.sin_zero, '\0', sizeof address.sin_zero);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        Log(FATAL, "Couldnt bind socket");
        return NULL;
    }

    if (listen(server_fd, 10) < 0)
    {
        Log(FATAL, "couldn't listen on socket\n");
        return NULL;
    }
    HTTPServer *http_server = malloc(sizeof(HTTPServer));
    if (http_server == NULL)
    {
        Log(FATAL, "cannot allocate memory for server\n");
    }
    http_server->server_fd = server_fd;
    http_server->address = address;
    http_server->addrlen = addrlen;
    http_server->server_options = server_options;

    http_server->router = RouterInit();
    if (http_server->router == NULL)
    {
        free(http_server);
        Log(FATAL, "cannot allocate memory for router\n");
        return NULL;
    }

    return http_server;
}

int HTTPServerStart(HTTPServer *http_server)
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = httpServerSigHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) == -1)
    {
        Log(FATAL, "sigaction SIGINT fail");
        return 1;
    }
    if (sigaction(SIGTERM, &sa, NULL) == -1)
    {
        Log(FATAL, "sigaction SIGTERM fail");
        return 1;
    }

    int client_socket;
    Scheduler *scheduler =
        SchedulerInit(FIFO, http_server->server_options.max_request_queue_size);
    if (scheduler == NULL)
    {
        Log(FATAL, "[5XX]: Couldn't allocate memory to scheduler");
    }
    Log(TRACE, "Starting scheduler");

    ThreadPool *thread_pool =
        ThreadPoolInit(http_server->server_options.num_threads);
    if (thread_pool == NULL)
    {
        Log(FATAL, "[5XX]: Couldn't allocate memory to thread_pool\n");
    }

    ThreadsStart(http_server->router, scheduler, thread_pool,
                 http_server->server_options.parser_config);
    Log(TRACE, "Starting threads");
    Log(INFO, "vist http://localhost:%d", ntohs(http_server->address.sin_port));

    // server loop
    while (GLOBAL_SERVER_RUNNING)
    {
        client_socket = accept(http_server->server_fd,
                               (struct sockaddr *)&http_server->address,
                               (socklen_t *)&http_server->addrlen);
        if (errno == EINTR)
        {
            break;
        }
        else if (client_socket < 0)
        {
            // if (errno == EINTR)
            // {
            //     break;
            // }
            Log(ERROR, "[5XX]: Couldn't accect connections on socket\n");
        }
        else
        {
            // if (errno == EINTR)
            // {
            //     break;
            // }
            ScheduleRequestToBeHandled(scheduler, thread_pool, client_socket);
        }
    }

    // Loop above only breaks out from signals
    Log(ERROR, "Shutting Down...");
    // close(client_socket);
    CompleteAlreadyScheduledRequests(scheduler, thread_pool);
    ThreadPoolShutdown(thread_pool);
    ThreadPoolFree(thread_pool);
    SchedulerFree(scheduler);
    HTTPServerFree(http_server);
    Log(ERROR, "bye bye...");
    return 0;
}

void HTTPServerFree(HTTPServer *http_server)
{
    if (http_server != NULL)
    {
        if (http_server->router != NULL)
        {
            RouterFree(http_server->router);
        }
        free(http_server);
    }
}
