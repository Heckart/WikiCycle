#include "include/e2eTest_wikiCycle.h"
#include "include/integrationTest_http_wikiStringSearch.h"
#include "include/integrationTest_wikiStringSearch_orderedStrictHashTable.h"
#include "include/regressionTest_wikiStringSearch.h"
#include "include/unitTest_http.h"
#include "include/unitTest_orderedStrictHashTable.h"
#include "include/unitTest_read_file_to_string.h"
#include "include/unitTest_wikiCycle.h"
#include "include/unitTest_wikiStringSearch.h"
#include <stdio.h>
#define GREEN "\x1b[32m"
#define MAGENTA "\x1b[35m"
#define RESET "\x1b[0m"

/*
 * This file is a consolidated entry point for all unit/regression/integration/e2e tests so there can be one compiled main that runs them all.
 * Performance tests will be a bit of a different situation. We will cross that bridge when we get there.
 */

int main(void) {

    (void)fputs(MAGENTA "Starting test suite" RESET "\n", stderr);
    // === START UNIT TESTS ==========================================================================================================================
    //                                                                                                                                               |
    (void)fputs(MAGENTA "Starting unit tests" RESET "\n", stderr); //                                                                                |
    //                                                                                                                                               |
    // == UNIT TESTS - END localhost_http_server =================================================================================                   |
    //                                                                                                                                               |
    // == UNIT TESTS - START read_file_from_string ===============================================================================                   |
    //                                                                                                                           |                   |
    (void)fputs(MAGENTA "Starting unit tests for read_file_from_string" RESET "\n", stderr); //                                  |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - read_file_from_string - START whole package ==========================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for read_file_from_string whole package" RESET "\n", stderr); //|                   |                   |
    test_read_file_to_string_basic_file_exists();                                                          //|                   |                   |
    test_read_file_to_string_nonASCII_UTF8();                                                              //|                   |                   |
    test_read_file_to_string_nullTerminator();                                                             //|                   |                   |
    test_read_file_to_string_nonexistent_file();                                                           //|                   |                   |
    (void)fputs(GREEN "Unit tests for read_file_from_string whole package passed" RESET "\n", stderr); //    |                   |                   |
    // === UNIT TESTS - read_file_from_string - END complete package =========================================                   |                   |
    //                                                                                                                           |                   |
    (void)fputs(GREEN "All unit tests for read_file_from_string passed" RESET "\n", stderr); //                                  |                   |
    //                                                                                                                           |                   |
    // == UNIT TESTS - END read_file_from_string =================================================================================                   |
    //                                                                                                                                               |
    // === UNIT TESTS - START OrderedStrictHashTable =============================================================================                   |
    //                                                                                                                           |                   |
    (void)fputs(MAGENTA "Starting unit tests for OrderedStrictHashTable" RESET "\n", stderr); //                                 |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - OrderedStrictHashTable - START createOSHT ============================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for createOSHT" RESET "\n", stderr); //                         |                   |                   |
    test_createOSHT_properMemberInitializations();                                //                         |                   |                   |
    test_createOSHT_zeroBucketInitialization();                                   //                         |                   |                   |
    (void)fputs(GREEN "Unit tests for createOSHT passed" RESET "\n", stderr);     //                         |                   |                   |
    // === UNIT TESTS - OrderedStrictHashTable - END createOSHT ==============================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - OrderedStrictHashTable - START destroyOSHT ===========================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for destroyOSHT" RESET "\n", stderr); //                        |                   |                   |
    test_destroyOSHT_noLeaksAfterNoInserts();                                      //                        |                   |                   |
    test_destroyOSHT_noLeaksAfterOneInsert();                                      //                        |                   |                   |
    test_destroyOSHT_noLeaksAfterMultipleInserts();                                //                        |                   |                   |
    (void)fputs(GREEN "Unit tests for destroyOSHT passed" RESET "\n", stderr);     //                        |                   |                   |
    // === UNIT TESTS - OrderedStrictHashTable - END destroyOSHT =============================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - OrderedStrictHashTable - START hashExistsInOSHT ======================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for hashExistsInOSHT" RESET "\n", stderr); //                   |                   |                   |
    test_hashExistsInOSHT_checkNodesThatExist();                                        //                   |                   |                   |
    test_hashExistsInOSHT_checkNodesThatDoNotExist();                                   //                   |                   |                   |
    (void)fputs(GREEN "Unit tests for hashExistsInOSHT passed" RESET "\n", stderr);     //                   |                   |                   |
    // === UNIT TESTS - OrderedStrictHashTable - END hashExistsInOSHT ========================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - OrderedStrictHashTable - START insertToOSHT ==========================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for insertToOSHT" RESET "\n", stderr); //                       |                   |                   |
    test_insertToOSHT_basicNodeInsertions();                                        //                       |                   |                   |
    test_insertToOSHT_duplicateInsertion();                                         //                       |                   |                   |
    test_insertToOSHT_collision();                                                  //                       |                   |                   |
    test_insertToOSHT_nonASCIIUTF8();                                               //                       |                   |                   |
    (void)fputs(GREEN "Unit tests for insertToOSHT passed" RESET "\n", stderr);     //                       |                   |                   |
    // === UNIT TESTS - OrderedStrictHashTable - END insertToOSHT ============================================                   |                   |
    //                                                                                                                           |                   |
    (void)fputs(GREEN "All unit tests for OrderedStrictHashTable passed" RESET "\n", stderr); //                                 |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - END OrderedStrictHashTable ===============================================================================                   |
    //                                                                                                                                               |
    // === UNIT TESTS - START http ===============================================================================================                   |
    //                                                                                                                           |                   |
    (void)fputs(MAGENTA "Starting unit tests for http" RESET "\n", stderr); //                                                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - http - START createCurlString ========================================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for createCurlString" RESET "\n", stderr); //                   |                   |                   |
    test_http_createCurlString_properInitialization();                                  //                   |                   |                   |
    (void)fputs(GREEN "Unit tests for createCurlString passed" RESET "\n", stderr);     //                   |                   |                   |
    // === UNIT TESTS - http - END createCurlString ==========================================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - http - START destroyCurlString =======================================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for destroyCurlString" RESET "\n", stderr); //                  |                   |                   |
    test_http_destroyCurlString_noLeaksEmpty();                                          //                  |                   |                   |
    test_http_destroyCurlString_noLeaksOneInsert();                                      //                  |                   |                   |
    test_http_destroyCurlString_noLeaksManyInserts();                                    //                  |                   |                   |
    (void)fputs(GREEN "Unit tests for destroyCurlString passed" RESET "\n", stderr); //                      |                   |                   |
    // === UNIT TESTS - http - END createCurlString ==========================================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - http - START curlWriteCallback =======================================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for curlWriteCallback" RESET "\n", stderr); //                  |                   |                   |
    test_http_curlWriteCallback_basicInserts();                                          //                  |                   |                   |
    test_http_curlWriteCallback_NonASCIIUTF8Inserts();                                   //                  |                   |                   |
    test_http_curlWriteCallback_HTMLInsert();                                            //                  |                   |                   |
    (void)fputs(GREEN "Unit tests for curlWriteCallback passed" RESET "\n", stderr); //                      |                   |                   |
    // === UNIT TESTS - http - END curlWriteCallback =========================================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - http - START makeGETRequestAndReturnUTF8Response =====================================                   |                   |
#ifndef MSAN_SKIP //                                                                                         |                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for makeGETRequestAndReturnUTF8Response " RESET "\n", stderr); //                   |                   |
    test_http_makeGETRequestAndReturnUTF8Response_nullTerminator();                                         //                   |                   |
    test_http_makeGETRequestAndReturnUTF8Response_basicRequest();                                           //                   |                   |
    test_http_makeGETRequestAndReturnUTF8Response_nonASCIIUTF8();                                           //                   |                   |
    test_http_makeGETRequestAndReturnUTF8Response_longHTMLPage();                                           //                   |                   |
    test_http_makeGETRequestAndReturnUTF8Response_exitOnFailedRequest();                                    //                   |                   |
#endif //                                                                                                    |                   |                   |
    (void)fputs(GREEN "Unit tests for makeGETRequestAndReturnUTF8Response passed" RESET "\n", stderr); //    |                   |                   |
    // === UNIT TESTS - http - END curlWriteCallback =========================================================                   |                   |
    //                                                                                                                           |                   |
    (void)fputs(GREEN "All unit tests for http passed" RESET "\n", stderr); //                                                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - END http =================================================================================================                   |
    //                                                                                                                                               |
    // === UNIT TESTS - START wikiStringSearch ===================================================================================                   |
    //                                                                                                                           |                   |
    (void)fputs(MAGENTA "Starting unit tests for wikiStringSearch" RESET "\n", stderr); //                                       |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - wikiStringSearch - stringHasNAdditionalLength START ==================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for stringHasNAdditionalLength" RESET "\n", stderr); //         |                   |                   |
    test_stringHasNAdditionalLength_lengthExists();                                               //         |                   |                   |
    test_stringHasNAdditionalLength_lengthDoesntExist();                                          //         |                   |                   |
    test_stringHasNAdditionalLength_nonASCIIUTF8Tests();                                          //         |                   |                   |
    (void)fputs(GREEN "Unit tests for stringHasNAdditionalLength passed" RESET "\n", stderr);     //         |                   |                   |
    // === UNIT TESTS - wikiStringSearch - END stringHasNAdditionalLength ====================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - wikiStringSearch - START getWikiTitle ================================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for getWikiTitle" RESET "\n", stderr); //                       |                   |                   |
    test_getWikiTitle_pagesWithTitles();                                            //                       |                   |                   |
    test_getWikiTitle_pagesWithoutTitles();                                         //                       |                   |                   |
    (void)fputs(GREEN "Unit tests for getWikiTitle passed" RESET "\n", stderr);     //                       |                   |                   |
    // === UNIT TESTS - wikiStringSearch - END getWikiTitle ==================================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - wikiStringSearch - START getIndexOfFirstWikiParagraph ================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for getIndexOfFirstWikiParagraph" RESET "\n", stderr); //       |                   |                   |
    test_getIndexOfFirstWikiParagraph_firstParaExists();                                            //       |                   |                   |
    test_getIndexOfFirstWikiParagraph_firstParaDoesntExist();                                       //       |                   |                   |
    (void)fputs(GREEN "Unit tests for getIndexOfFirstWikiParagraph passed" RESET "\n", stderr);     //       |                   |                   |
    // === UNIT TESTS - wikiStringSearch - END getIndexOfFirstWikiParagraph ==================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - wikiStringSearch - START maintainPunctuationCounts ===================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for maintainPunctuationCounts" RESET "\n", stderr); //          |                   |                   |
    test_maintainPunctuationCounts_sentences();                                                  //          |                   |                   |
    (void)fputs(GREEN "Unit tests for maintainPunctuationCounts passed" RESET "\n", stderr);     //          |                   |                   |
    // === UNIT TESTS - wikiStringSearch - END curlWriteCallback =============================================                   |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - wikiStringSearch - START getNextWikiArticleSlugFromWikiParagraph =====================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for getNextWikiArticleSlugFromWikiParagraph" RESET "\n", stderr); //                |                   |
    test_getNextWikiArticleSlugFromWikiParagraph_linkExists();                                                 //                |                   |
    test_getNextWikiArticleSlugFromWikiParagraph_linkDoesntExist();                                            //                |                   |
    (void)fputs(GREEN "Unit tests for getNextWikiArticleSlugFromWikiParagraph passed" RESET "\n", stderr);     //                |                   |
    // === UNIT TESTS - wikiStringSearch - END getNextWikiArticleSlugFromWikiParagraph =======================                   |                   |
    //                                                                                                                           |                   |
    (void)fputs(GREEN "All unit tests for wikiStringSearch passed" RESET "\n", stderr); //                                       |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - END wikiStringSearch =====================================================================================                   |
    //                                                                                                                                               |
    // == UNIT TESTS - START wikiCycle ===========================================================================================                   |
    //                                                                                                                           |                   |
    (void)fputs(MAGENTA "Starting unit tests for wikiCycle" RESET "\n", stderr); //                                              |                   |
    //                                                                                                                           |                   |
    // === UNIT TESTS - wikiCycle - START cutDownToSlug ======================================================                   |                   |
    (void)fputs(MAGENTA "Starting unit tests for cutDownToSlug" RESET "\n", stderr); //                      |                   |                   |
    test_cutDownToSlug_notFullLink();                                                //                      |                   |                   |
    test_cutDownToSlug_fullLinks();                                                  //                      |                   |                   |
    test_cutDownToSlug_linksWithHTTPS();                                             //                      |                   |                   |
    test_cutDownToSlug_linksWithQuestionmark();                                      //                      |                   |                   |
    (void)fputs(GREEN "Unit tests for cutDownToSlug passed" RESET "\n", stderr);     //                      |                   |                   |
    // === UNIT TESTS - wikiCycle - END cutDownToSlug ========================================================                   |                   |
    //                                                                                                                           |                   |
    (void)fputs(GREEN "All unit tests for wikiCycle passed" RESET "\n", stderr); //                                              |                   |
    //                                                                                                                           |                   |
    // == UNIT TESTS - END wikiCycle =============================================================================================                   |
    //                                                                                                                                               |
    (void)fputs(GREEN "All unit tests passed" RESET "\n", stderr); //                                                                                |
    //                                                                                                                                               |
    // === END UNIT TESTS ============================================================================================================================

    // === START REGRESSION TESTS ====================================================================================================================
    //                                                                                                                                               |
    (void)fputs(MAGENTA "Starting regression tests" RESET "\n", stderr); //                                                                          |
    //                                                                                                                                               |
    // == REGRESSION TESTS - START wikiStringSearch ==============================================================================                   |
    (void)fputs(MAGENTA "Starting regression tests for http_wikiStringSearch" RESET "\n", stderr); //                            |                   |
    test_getIndexOfFirstWikiParagraph_pTagInTable();                                               //                            |                   |
    (void)fputs(GREEN "All regression tests for http_wikiStringSearch passed" RESET "\n", stderr); //                            |                   |
    // == REGRESSION TESTS - END wikiStringSearch ================================================================================                   |
    //                                                                                                                                               |
    (void)fputs(GREEN "All regression tests passed" RESET "\n", stderr); //                                                                          |
    //                                                                                                                                               |
    // === END REGRESSION TESTS ======================================================================================================================

    // === START INTEGRATION TESTS ===================================================================================================================
    //                                                                                                                                               |
    (void)fputs(MAGENTA "Starting integration tests" RESET "\n", stderr); //                                                                         |
    //                                                                                                                                               |
    // == INTEGRATION TESTS - START http_wikiStringSearch ========================================================================                   |
#ifndef MSAN_SKIP                                                                                   //                           |                   |
    (void)fputs(MAGENTA "Starting integration for http_wikiStringSearch" RESET "\n", stderr);       //                           |                   |
    test_http_wikiStringSearch_correctTitle();                                                      //                           |                   |
    test_http_wikiStringSearch_correctSlug();                                                       //                           |                   |
#endif                                                                                              //                           |                   |
    (void)fputs(GREEN "All integration tests for http_wikiStringSearch passed" RESET "\n", stderr); //                           |                   |
    // == INTEGRATION TESTS - END http_wikiStringSearch ==========================================================================                   |
    //                                                                                                                                               |
    // == INTEGRATION TESTS - START wikiStringSearch_orderedStrictHashTable ======================================================                   |
    (void)fputs(MAGENTA "Starting integration for wikiStringSearch_orderedStrictHashTable" RESET "\n", stderr);       //         |                   |
    test_wikiStringSearch_orderedStrictHashTable_findCycleOne();                                                      //         |                   |
    test_wikiStringSearch_orderedStrictHashTable_findCycleTwo();                                                      //         |                   |
    (void)fputs(GREEN "All integration tests for wikiStringSearch_orderedStrictHashTable passed" RESET "\n", stderr); //         |                   |
    // == INTEGRATION TESTS - END wikiStringSearch_orderedStrictHashTable ========================================================                   |
    //                                                                                                                                               |
    (void)fputs(GREEN "All integration tests passed" RESET "\n", stderr); //                                                                         |
    //                                                                                                                                               |
    // === END INTEGRATION TESTS =====================================================================================================================

    // === START E2E TESTS ===========================================================================================================================
    //                                                                                                                                               |
    (void)fputs(MAGENTA "Starting E2E tests" RESET "\n", stderr); //                                                                                 |
    //                                                                                                                                               |
    // == E2E TESTS - START wikiCycle ============================================================================================                   |
#ifndef MSAN_SKIP                                                               //                                               |                   |
    (void)fputs(MAGENTA "Starting E2E tests for wikiCycle" RESET "\n", stderr); //                                               |                   |
    test_wikiCycle_determineCycle();                                            //                                               |                   |
    (void)fputs(GREEN "All E2E tests for wikiCycle passed" RESET "\n", stderr); //                                               |                   |
#endif                                                                          //                                               |                   |
    // == E2E TESTS - END wikiCycle ==============================================================================================                   |
    //                                                                                                                                               |
    (void)fputs(GREEN "All E2E tests passed" RESET "\n", stderr); //                                                                                 |
    //                                                                                                                                               |
    // === END E2E TESTS =============================================================================================================================

    (void)fputs(MAGENTA "Complete test suite passed" RESET "\n", stderr);

    return 0;
}
