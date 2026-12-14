#define _POSIX_C_SOURCE 200809L
#include "../include/integrationTest_http_wikiStringSearch.h"
#include "../../src/include/http.h"
#include "../../src/include/wikiStringSearch.h"
#include "../include/python_http_server.h"
#include <assert.h>
#include <sched.h>
#include <stddefer.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <uchar.h>

void test_http_wikiStringSearch_correctTitle(void) {
    pid_t server_pid = start_http_server();

    if ((server_pid < 0) || (wait_for_server() != 0)) {
        perror("Python HTTP server failed to start\n");
        stop_http_server(server_pid);
        assert(1 == 2 && "python server failed to initialize");
    }

    char8_t *const pHTML_request_one = makeGETRequestAndReturnUTF8Response(u8"localhost:8080/wiki/Unit_testing");
    defer { free(pHTML_request_one); }

    int_least64_t fake_global_index = 0;
    [[clang::suppress]] // analyzer doesnt understand defer yet
    char8_t *const pTitle_one = getWikiTitle(pHTML_request_one, &fake_global_index);
    defer { free(pTitle_one); }

    // cppcheck-suppress assertWithSideEffect
    assert(strnlen((const char *const)pTitle_one, 13) == 12);
    assert(strncmp((const char *const)pTitle_one, "Unit testing", 13) == 0);

    fake_global_index = 0;

    char8_t *const pHTML_request_two = makeGETRequestAndReturnUTF8Response(u8"localhost:8080/wiki/Knowledge");
    defer { free(pHTML_request_two); }

    [[clang::suppress]] // analyzer doesnt understand defer yet
    char8_t *const pTitle_two = getWikiTitle(pHTML_request_two, &fake_global_index);
    defer { free(pTitle_two); }

    // cppcheck-suppress assertWithSideEffect
    assert(strnlen((const char *const)pTitle_two, 10) == 9);
    assert(strncmp((const char *const)pTitle_two, "Knowledge", 10) == 0);

    stop_http_server(server_pid);
}

void test_http_wikiStringSearch_correctSlug(void) {
    pid_t server_pid = start_http_server();

    if ((server_pid < 0) || (wait_for_server() != 0)) {
        perror("Python HTTP server failed to start\n");
        stop_http_server(server_pid);
        assert(1 == 2 && "python server failed to initialize");
    }

    char8_t *const pHTML_request_one = makeGETRequestAndReturnUTF8Response(u8"localhost:8080/wiki/Unit_testing");
    defer { free(pHTML_request_one); }

    int_least64_t fake_global_index = 0;
    [[clang::suppress]] // analyzer doesnt understand defer yet
    char8_t *const pSlug_one = getNextWikiArticleSlugFromWikiParagraph(pHTML_request_one, fake_global_index);
    defer { free(pSlug_one); }

    // cppcheck-suppress assertWithSideEffect
    assert(strnlen((const char *const)pSlug_one, 17) == 16);
    assert(strncmp((const char *const)pSlug_one, "Software_testing", 17) == 0);

    fake_global_index = 0;

    char8_t *const pHTML_request_two = makeGETRequestAndReturnUTF8Response(u8"localhost:8080/wiki/Knowledge");
    defer { free(pHTML_request_two); }

    [[clang::suppress]] // analyzer doesnt understand defer yet
    char8_t *const pSlug_two = getNextWikiArticleSlugFromWikiParagraph(pHTML_request_two, fake_global_index);
    defer { free(pSlug_two); }

    // cppcheck-suppress assertWithSideEffect
    assert(strnlen((const char *const)pSlug_two, 7) == 6);
    assert(strncmp((const char *const)pSlug_two, "Belief", 7) == 0);

    stop_http_server(server_pid);
}
