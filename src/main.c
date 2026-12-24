#include "include/returnCodes.h"
#include "include/wikiCycle.h"
#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <uchar.h>

// TODO: THIS IS BIG!!!!! https://en.wikipedia.org/wiki/Building -> https://en.wikipedia.org/wiki/Structure#Load-bearing

int main(const int argc, char const *const argv[]) {
    if (argc > 2) {
        puts("USAGE: Optional single argument is a hash map bucket size.\n");
        exit(1);
    }

    constexpr uint_least32_t default_bucket_size = 10000;
    uint_least32_t bucket_size = default_bucket_size;
    if (argc == 2) {
        constexpr uint_least32_t BASE_TEN = 10;
        bucket_size = (uint_least32_t)strtoul(argv[1], nullptr, BASE_TEN);

        if (errno == ERANGE) {
            perror("Could not convert your input to a bucket size. Use a smaller number next time. Exiting now.\n");
            exit(errno);
        }
    }

    constexpr uint_least8_t pre_and_post_slug_length = 65;
    char8_t *pWiki_article_slug = malloc(LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    if (pWiki_article_slug == nullptr) {
        perror("Malloc of article slug variable failed. Exiting now.");
        exit(MALLOC_FAILURE_RC);
    }

    for (;;) {
        pWiki_article_slug[0] = '\0';
        puts("\nEnter a wiki article slug...");
        if (fgets((char *const)pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME, stdin) != nullptr) {
            // fgets grabs the newline character, so we need to cut it off
            uint_least64_t newline_index = strcspn((const char *const)pWiki_article_slug, "\n");

            if (newline_index < LONGEST_WIKI_ARTICLE_NAME) {
                pWiki_article_slug[newline_index] = '\0';
            }
        }

        cutDownToSlug(pWiki_article_slug);

        findWikiCycle(bucket_size, pWiki_article_slug, u8"https://en.wikipedia.org/w/api.php?action=parse&page=", u8"&format=json");
        puts("");
    }
}
