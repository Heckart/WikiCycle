#include "../include/unitTest_wikiCycle.h"
#include "../../src/include/returnCodes.h"
#include "../../src/include/wikiCycle.h"
#include <assert.h>
#include <bsd/string.h>
#ifdef MSAN_INCLUDE // getting false positives from clang's memory sanitizer because strlcat is uninstrumented by msan
#include <sanitizer/msan_interface.h>
#endif
#include <stddefer.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <uchar.h>

void test_cutDownToSlug_notFullLink(void) {
    constexpr uint_least8_t pre_and_post_slug_length = 65;
    char8_t *pWiki_article_slug = malloc(LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    if (pWiki_article_slug == nullptr) {
        perror("Malloc of article slug variable failed. Exiting now.");
        exit(MALLOC_FAILURE_RC);
    }
    defer { free(pWiki_article_slug); }

    strlcpy((char *const)pWiki_article_slug, "Unit_testing", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
    assert(strncmp((const char *const)pWiki_article_slug, "Unit_testing", 12) == 0);

    strlcpy((char *const)pWiki_article_slug, "Reality", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
    assert(strncmp((const char *const)pWiki_article_slug, "Reality", 8) == 0);
}

void test_cutDownToSlug_fullLinks(void) {
    constexpr uint_least8_t pre_and_post_slug_length = 65;
    char8_t *pWiki_article_slug = malloc(LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    if (pWiki_article_slug == nullptr) {
        perror("Malloc of article slug variable failed. Exiting now.");
        exit(MALLOC_FAILURE_RC);
    }
    defer { free(pWiki_article_slug); }

    strlcpy((char *const)pWiki_article_slug, "wikipedia.org/wiki/Reality", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Reality", 8) == 0);

    strlcpy((char *const)pWiki_article_slug, "wikipedia.com/wiki/Unit_testing", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Unit_testing", 12) == 0);

    strlcpy((char *const)pWiki_article_slug, "en.wikipedia.org/wiki/Existence", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Existence", 10) == 0);

    strlcpy((char *const)pWiki_article_slug, "www.wikipedia.org/wiki/Software", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Software", 9) == 0);
}

void test_cutDownToSlug_linksWithHTTPS(void) {
    constexpr uint_least8_t pre_and_post_slug_length = 65;
    char8_t *pWiki_article_slug = malloc(LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    if (pWiki_article_slug == nullptr) {
        perror("Malloc of article slug variable failed. Exiting now.");
        exit(MALLOC_FAILURE_RC);
    }
    defer { free(pWiki_article_slug); }

    strlcpy((char *const)pWiki_article_slug, "https://wikipedia.com/wiki/Unit_testing", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Unit_testing", 12) == 0);

    strlcpy((char *const)pWiki_article_slug, "https://wikipedia.org/wiki/Reality", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Reality", 8) == 0);

    strlcpy((char *const)pWiki_article_slug, "https://en.wikipedia.org/wiki/Existence", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Existence", 10) == 0);

    strlcpy((char *const)pWiki_article_slug, "https://www.wikipedia.org/wiki/Software", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Software", 9) == 0);
}

void test_cutDownToSlug_linksWithQuestionmark(void) {
    constexpr uint_least8_t pre_and_post_slug_length = 65;
    char8_t *pWiki_article_slug = malloc(LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    if (pWiki_article_slug == nullptr) {
        perror("Malloc of article slug variable failed. Exiting now.");
        exit(MALLOC_FAILURE_RC);
    }
    defer { free(pWiki_article_slug); }

    strlcpy((char *const)pWiki_article_slug, "wikipedia.com/wiki/Unit_testing?ignore_this", LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Unit_testing", 12) == 0);

    strlcpy((char *const)pWiki_article_slug, "https://wikipedia.org/wiki/Reality?ignore_this_too",
            LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Reality", 8) == 0);

    strlcpy((char *const)pWiki_article_slug, "https://en.wikipedia.org/wiki/Existence?wprov=sfla1",
            LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
    cutDownToSlug(pWiki_article_slug);
#ifdef MSAN_INCLUDE
    __msan_unpoison(pWiki_article_slug, LONGEST_WIKI_ARTICLE_NAME + pre_and_post_slug_length);
#endif
    assert(strncmp((const char *const)pWiki_article_slug, "Existence", 10) == 0);
}
