#include <errno.h>
#include <pthread.h>
#include <signal.h>

#include "../../http.h"

#include <standardloop/logger.h>
#include <standardloop/util.h>

volatile sig_atomic_t GLOBAL_WORKER_RUNNING = true;

static void threadWorkerSigHandler(int);

static void threadWorkerSigHandler(int signum)
{
    Log(ERROR, "Worker thread: Received SIGUSR1 signal (%d).\n", signum);
    GLOBAL_WORKER_RUNNING = false;
    // pthread_exit(NULL);
}

void *ThreadWorker(void *arg)
{
    struct sigaction sa;
    sa.sa_handler = threadWorkerSigHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGUSR1, &sa, NULL) == -1)
    {
        Log(ERROR, "Worker thread: sigaction failed");
        pthread_exit(NULL);
    }

    ThreadArg *args = (ThreadArg *)arg;
    while (GLOBAL_WORKER_RUNNING)
    {
        if (errno == EINTR)
        {
            break;
        }
        int client_socket = AcceptRequest(args->scheduler, args->workers);
        if (client_socket == -1)
        {
            break;
        }
        HandleRequest(args->router, client_socket, args->parser_config);
    }
    pthread_mutex_unlock(&args->workers->LOCK);
    Log(INFO, "finishing up requests in queue...");
    while (args->scheduler->curr_size > 0)
    {
        int client_socket = AcceptRequest(args->scheduler, args->workers);
        HandleRequest(args->router, client_socket, args->parser_config);
    }
    Log(INFO, "done...");
    // pthread_exit(NULL);
    return NULL;
}
