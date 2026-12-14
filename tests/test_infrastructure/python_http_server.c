#define _POSIX_C_SOURCE 200809L
#include "../include/python_http_server.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h> // NOLINT(misc-include-cleaner)
#include <sys/wait.h>
#include <unistd.h>

pid_t start_http_server(void) { // NOLINT(misc-include-cleaner)
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        // flawfinder: ignore; calling a program that we wrote and have total control over
        execlp("python3", "python3", "tests/test_infrastructure/python_http_server.py", (char *)NULL);

        perror("Python http server failed");
        _exit(EXIT_FAILURE);
    }

    // Parent process
    return pid;
}

int_least32_t wait_for_server(void) {
    // NOLINT(misc-include-cleaner)
    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080), // NOLINT(misc-include-cleaner)
    };

    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    constexpr uint_fast8_t one_minute = 60;
    for (uint_fast8_t second = 0; second < one_minute; ++second) {
        int_least32_t sock = socket(AF_INET, SOCK_STREAM, 0);

        if (sock >= 0) {
            if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == 0) {
                close(sock);
                return 0;
            }

            close(sock);
        }

        sleep(1);
    }

    return -1;
}
void stop_http_server(pid_t pid) {
    if (pid <= 0) {
        return;
    }

    kill(pid, SIGTERM);

    // Wait for child to terminate
    waitpid(pid, nullptr, 0);
}
