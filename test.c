#include <assert.h>
#include <standardloop/testing.h>
#include <stdio.h>
#include <stdlib.h>

#include <standardloop/logger.h>
#include <standardloop/util.h>

#include "./http.h"

int main(void)
{
    TestingInit();
    TestHTTPRequestParser();
    TestingTearDown();

    //     int port = atoi(GetEnv("PORT", "8080"));
    //     int num_threads = atoi(GetEnv("NUM_THREADS", "4"));
    //     int buffer_size = atoi(GetEnv("BUFFER_SIZE", "100"));
    //     struct LoggerOptions options = {.log_level = TRACE,
    //                                     .log_type = STANDARD_FMT,
    //                                     .timestamp = true,
    //                                     .flush = true,
    //                                     .newline = true,
    //                                     .color = true,
    //                                     .display_level = true};
    //     LoggerInit(options);
    //
    //     HTTPServer *server = HTTPServerInit(port, num_threads, buffer_size);
    //     return HTTPServerStart(server);

    return EXIT_SUCCESS;
}
