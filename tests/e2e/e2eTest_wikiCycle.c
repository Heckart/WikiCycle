#include "../include/e2eTest_wikiCycle.h"
#include "../../src/include/orderedStrictHashTable.h"
#include "../../src/include/returnCodes.h"
#include "../../src/include/wikiCycle.h"
#include "../include/python_http_server.h"
#include <assert.h>
#include <stddef.h>
#include <stddefer.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

void test_wikiCycle_determineCycle(void) {
    constexpr uint_least32_t bucket_size = 10000;

    const pid_t server_pid = start_http_server(); // NOLINT(misc-include-cleaner)

    if ((server_pid < 0) || (wait_for_server() != 0)) {
        perror("Python HTTP server failed to start\n");
        stop_http_server(server_pid);
        assert(1 == 2 && "python server failed to initialize");
    }

    OrderedStrictHashTable *const pWiki_cycle = findWikiCycle(bucket_size, u8"Unit_testing", u8"localhost:8080/wiki/", nullptr);
    defer { destroyOSHT(pWiki_cycle); }

    assert(pWiki_cycle->bucket_size == bucket_size);

    assert(strncmp("Unit testing", (const char *const)pWiki_cycle->pStart_node->pNode_name, LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Software testing", (const char *const)pWiki_cycle->pStart_node->pNext_node->pNode_name, LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Software", (const char *const)pWiki_cycle->pStart_node->pNext_node->pNext_node->pNode_name, LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Computer program", (const char *const)pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNode_name,
                   LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Sequence", (const char *const)pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNext_node->pNode_name,
                   LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Mathematical object",
                   (const char *const)pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNode_name,
                   LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Abstract entity",
                   (const char *const)pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNode_name,
                   LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Abstract and concrete",
                   (const char *const)
                       pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNode_name,
                   LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Philosophy",
                   (const char *const)pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node
                       ->pNext_node->pNode_name,
                   LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Existence",
                   (const char *const)pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node
                       ->pNext_node->pNext_node->pNode_name,
                   LONGEST_WIKI_ARTICLE_NAME + 1) == 0);
    assert(strncmp("Reality",
                   (const char *const)pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node
                       ->pNext_node->pNext_node->pNext_node->pNode_name,
                   LONGEST_WIKI_ARTICLE_NAME + 1) == 0);

    assert(strncmp("Reality", (const char *const)pWiki_cycle->pTail_node->pNode_name, LONGEST_WIKI_ARTICLE_NAME + 1) == 0);

    assert(pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node
               ->pNext_node->pNext_node == nullptr);

    assert(pWiki_cycle->pStart_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node->pNext_node
               ->pNext_node == pWiki_cycle->pTail_node);

    stop_http_server(server_pid);
}
