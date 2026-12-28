/*
 SPDX-License-Identifier: MIT

 Parson (https://github.com/kgabis/parson)
 Copyright (c) 2012 - 2026 Krzysztof Gabis

 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
*/
#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#if defined(__APPLE__) && defined(__clang__)
    #pragma clang diagnostic ignored "-Wdeprecated-declarations"
#endif

#include "parson.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TEST(A) do {\
if (A) {\
    g_tests_passed++;\
} else {\
    printf("%d %-72s - FAILED\n", __LINE__, #A);\
    g_tests_failed++;\
}\
} while(0)

#define STREQ(A, B) ((A) && (B) ? strcmp((A), (B)) == 0 : 0)
#define DBL_EPSILON 2.2204460492503131e-16
#define DBL_EQ(a, b) (fabs((a) - (b)) < DBL_EPSILON)

void test_suite_1(void); /* Test 3 files from json.org + serialization*/
void test_suite_2(JSON_Value *value); /* Test correctness of parsed values */
void test_suite_2_no_comments(void);
void test_suite_2_with_comments(void);
void test_suite_3(void); /* Test parsing valid and invalid strings */
void test_suite_4(void); /* Test deep copy function */
void test_suite_5(void); /* Test building json values from scratch */
void test_suite_6(void); /* Test value comparing verification */
void test_suite_7(void); /* Test schema validation */
void test_suite_8(void); /* Test serialization */
void test_suite_9(void); /* Test serialization (pretty) */
void test_suite_10(void); /* Testing for memory leaks */
void test_suite_11(void); /* Additional things that require testing */
void test_suite_12(void); /* Reading past string's end */
void test_memory_leaks(void);
void test_failing_allocations(void);
void test_custom_number_format(void);
void test_custom_number_serialization_function(void);
void test_object_clear(void);
void test_array_apis(void);
void test_value_accessors(void);
void test_deep_copy_types(void);
void test_deep_copy_nested(void);
void test_deep_copy_independence(void);
void test_object_dotget_apis(void);
void test_object_dotset_apis(void);
void test_serialize_string_escapes(void);

void print_commits_info(const char *username, const char *repo);
void persistence_example(void);
void serialization_example(void);

static const char *g_tests_path = "tests";

static int g_malloc_count = 0;
static void *counted_malloc(size_t size);
static void counted_free(void *ptr);

typedef struct failing_alloc {
    int allocation_to_fail;
    int alloc_count;
    int total_count;
    int has_failed;
    int should_fail;
} failing_alloc_t;

static failing_alloc_t g_failing_alloc;

static void *failing_malloc(size_t size);
static void failing_free(void *ptr);

static char * read_file(const char * filename);
const char* get_file_path(const char *filename);

static int g_tests_passed;
static int g_tests_failed;

#ifdef TESTS_MAIN
int main(int argc, char *argv[]) {
#else
int tests_main(int argc, char *argv[]);
int tests_main(int argc, char *argv[]) {
#endif
#if 0 /* unconfuse xcode */
}
#endif
    /* Example functions from readme file:      */
    /* print_commits_info("torvalds", "linux"); */
    /* serialization_example(); */
    /* persistence_example(); */

    puts("################################################################################");
    puts("Running parson tests");

    if (argc == 2) {
        g_tests_path = argv[1];
    } else {
        g_tests_path = "tests";
    }

    json_set_allocation_functions(counted_malloc, counted_free);
    test_suite_1();
    test_suite_2_no_comments();
    test_suite_2_with_comments();
    test_suite_3();
    test_suite_4();
    test_suite_5();
    test_suite_6();
    test_suite_7();
    test_suite_8();
    test_suite_9();
    test_suite_10();
    test_suite_11();
    test_suite_12();
    test_memory_leaks();
    test_failing_allocations();
    test_custom_number_format();
    test_custom_number_serialization_function();
    test_object_clear();
    test_array_apis();
    test_value_accessors();
    test_deep_copy_types();
    test_deep_copy_nested();
    test_deep_copy_independence();
    test_object_dotget_apis();
    test_object_dotset_apis();
    test_serialize_string_escapes();

    printf("Tests failed: %d\n", g_tests_failed);
    printf("Tests passed: %d\n", g_tests_passed);
    puts("################################################################################");
    return 0;
}

void test_suite_1(void) {
    JSON_Value *val;
    TEST((val = json_parse_file(get_file_path("test_1_1.txt"))) != NULL);
    TEST(json_value_equals(json_parse_string(json_serialize_to_string(val)), val));
    TEST(json_value_equals(json_parse_string(json_serialize_to_string_pretty(val)), val));
    if (val) { json_value_free(val); }

    TEST((val = json_parse_file(get_file_path("test_1_2.txt"))) == NULL); /* Over 2048 levels of nesting */
    if (val) { json_value_free(val); }

    TEST((val = json_parse_file(get_file_path("test_1_3.txt"))) != NULL);
    TEST(json_value_equals(json_parse_string(json_serialize_to_string(val)), val));
    TEST(json_value_equals(json_parse_string(json_serialize_to_string_pretty(val)), val));
    if (val) { json_value_free(val); }

    TEST((val = json_parse_file_with_comments(get_file_path("test_1_1.txt"))) != NULL);
    TEST(json_value_equals(json_parse_string(json_serialize_to_string(val)), val));
    TEST(json_value_equals(json_parse_string(json_serialize_to_string_pretty(val)), val));
    if (val) { json_value_free(val); }

    TEST((val = json_parse_file_with_comments(get_file_path("test_1_2.txt"))) == NULL); /* Over 2048 levels of nesting */
    if (val) { json_value_free(val); }

    TEST((val = json_parse_file_with_comments(get_file_path("test_1_3.txt"))) != NULL);
    TEST(json_value_equals(json_parse_string(json_serialize_to_string(val)), val));
    TEST(json_value_equals(json_parse_string(json_serialize_to_string_pretty(val)), val));
    if (val) { json_value_free(val); }
}

void test_suite_2(JSON_Value *root_value) {
    JSON_Object *root_object;
    JSON_Array *array;
    JSON_Value *array_value;
    size_t len;
    size_t i;
    TEST(root_value);
    TEST(json_value_get_type(root_value) == JSONObject);
    root_object = json_value_get_object(root_value);

    TEST(json_object_has_value(root_object, "string"));
    TEST(!json_object_has_value(root_object, "_string"));
    TEST(json_object_has_value_of_type(root_object, "object", JSONObject));
    TEST(!json_object_has_value_of_type(root_object, "string array", JSONObject));
    TEST(json_object_has_value_of_type(root_object, "string array", JSONArray));
    TEST(!json_object_has_value_of_type(root_object, "object", JSONArray));
    TEST(json_object_has_value_of_type(root_object, "string", JSONString));
    TEST(!json_object_has_value_of_type(root_object, "positive one", JSONString));
    TEST(json_object_has_value_of_type(root_object, "positive one", JSONNumber));
    TEST(!json_object_has_value_of_type(root_object, "string", JSONNumber));
    TEST(json_object_has_value_of_type(root_object, "boolean true", JSONBoolean));
    TEST(!json_object_has_value_of_type(root_object, "positive one", JSONBoolean));
    TEST(json_object_has_value_of_type(root_object, "null", JSONNull));
    TEST(!json_object_has_value_of_type(root_object, "object", JSONNull));

    TEST(json_object_dothas_value(root_object, "object.nested array"));
    TEST(!json_object_dothas_value(root_object, "_object.nested array"));
    TEST(json_object_dothas_value_of_type(root_object, "object.nested object", JSONObject));
    TEST(!json_object_dothas_value_of_type(root_object, "object.nested array", JSONObject));
    TEST(json_object_dothas_value_of_type(root_object, "object.nested array", JSONArray));
    TEST(!json_object_dothas_value_of_type(root_object, "object.nested object", JSONArray));
    TEST(json_object_dothas_value_of_type(root_object, "object.nested string", JSONString));
    TEST(!json_object_dothas_value_of_type(root_object, "object.nested number", JSONString));
    TEST(json_object_dothas_value_of_type(root_object, "object.nested number", JSONNumber));
    TEST(!json_object_dothas_value_of_type(root_object, "_object.nested whatever", JSONNumber));
    TEST(json_object_dothas_value_of_type(root_object, "object.nested true", JSONBoolean));
    TEST(!json_object_dothas_value_of_type(root_object, "object.nested number", JSONBoolean));
    TEST(json_object_dothas_value_of_type(root_object, "object.nested null", JSONNull));
    TEST(!json_object_dothas_value_of_type(root_object, "object.nested object", JSONNull));

    TEST(STREQ(json_object_get_string(root_object, "string"), "lorem ipsum"));
    TEST(STREQ(json_object_get_string(root_object, "utf string"), "lorem ipsum"));
    TEST(STREQ(json_object_get_string(root_object, "utf-8 string"), "あいうえお"));
    TEST(STREQ(json_object_get_string(root_object, "surrogate string"), "lorem𝄞ipsum𝍧lorem"));

    len = json_object_get_string_len(root_object, "string with null");
    TEST(len == 7);
    TEST(memcmp(json_object_get_string(root_object, "string with null"), "abc\0def", len) == 0);

    TEST(DBL_EQ(json_object_get_number(root_object, "positive one"), 1.0));
    TEST(DBL_EQ(json_object_get_number(root_object, "negative one"), -1.0));
    TEST(DBL_EQ(json_object_get_number(root_object, "hard to parse number"), -0.000314));
    TEST(json_object_get_boolean(root_object, "boolean true") == 1);
    TEST(json_object_get_boolean(root_object, "boolean false") == 0);
    TEST(json_value_get_type(json_object_get_value(root_object, "null")) == JSONNull);

    array = json_object_get_array(root_object, "string array");
    if (array != NULL && json_array_get_count(array) > 1) {
        TEST(STREQ(json_array_get_string(array, 0), "lorem"));
        TEST(STREQ(json_array_get_string(array, 1), "ipsum"));
    } else {
        g_tests_failed++;
    }

    array = json_object_get_array(root_object, "x^2 array");
    if (array != NULL) {
        for (i = 0; i < json_array_get_count(array); i++) {
            TEST(DBL_EQ(json_array_get_number(array, i), (i * i)));
        }
    } else {
        g_tests_failed++;
    }

    TEST(json_object_get_array(root_object, "non existent array") == NULL);
    TEST(STREQ(json_object_dotget_string(root_object, "object.nested string"), "str"));
    TEST(json_object_dotget_boolean(root_object, "object.nested true") == 1);
    TEST(json_object_dotget_boolean(root_object, "object.nested false") == 0);
    TEST(json_object_dotget_value(root_object, "object.nested null") != NULL);
    TEST(DBL_EQ(json_object_dotget_number(root_object, "object.nested number"), 123));

    TEST(json_object_dotget_value(root_object, "should.be.null") == NULL);
    TEST(json_object_dotget_value(root_object, "should.be.null.") == NULL);
    TEST(json_object_dotget_value(root_object, ".") == NULL);
    TEST(json_object_dotget_value(root_object, "") == NULL);

    array = json_object_dotget_array(root_object, "object.nested array");
    TEST(array != NULL);
    TEST(json_array_get_count(array) > 1);
    if (array != NULL && json_array_get_count(array) > 1) {
        TEST(STREQ(json_array_get_string(array, 0), "lorem"));
        TEST(STREQ(json_array_get_string(array, 1), "ipsum"));
    }
    TEST(json_object_dotget_boolean(root_object, "object.nested true") == 1);

    TEST(STREQ(json_object_get_string(root_object, "/**/"), "comment"));
    TEST(STREQ(json_object_get_string(root_object, "//"), "comment"));
    TEST(STREQ(json_object_get_string(root_object, "url"), "https://www.example.com/search?q=12345"));
    TEST(STREQ(json_object_get_string(root_object, "escaped chars"), "\" \\ /"));

    TEST(json_object_get_object(root_object, "empty object") != NULL);
    TEST(json_object_get_array(root_object, "empty array") != NULL);

    TEST(json_object_get_wrapping_value(root_object) == root_value);
    array = json_object_get_array(root_object, "string array");
    array_value = json_object_get_value(root_object, "string array");
    TEST(json_array_get_wrapping_value(array) == array_value);
    TEST(json_value_get_parent(array_value) == root_value);
    TEST(json_value_get_parent(root_value) == NULL);
}

void test_suite_2_no_comments(void) {
    const char *filename = "test_2.txt";
    JSON_Value *root_value = NULL;
    root_value = json_parse_file(get_file_path(filename));
    test_suite_2(root_value);
    TEST(json_value_equals(root_value, json_parse_string(json_serialize_to_string(root_value))));
    TEST(json_value_equals(root_value, json_parse_string(json_serialize_to_string_pretty(root_value))));
    json_value_free(root_value);
}

void test_suite_2_with_comments(void) {
    const char *filename = "test_2_comments.txt";
    JSON_Value *root_value = NULL;
    root_value = json_parse_file_with_comments(get_file_path(filename));
    test_suite_2(root_value);
    TEST(json_value_equals(root_value, json_parse_string(json_serialize_to_string(root_value))));
    TEST(json_value_equals(root_value, json_parse_string(json_serialize_to_string_pretty(root_value))));
    json_value_free(root_value);
}

void test_suite_3(void) {
    /* Testing valid strings */
    TEST(json_parse_string("{\"lorem\":\"ipsum\"}") != NULL);
    TEST(json_parse_string("[\"lorem\"]") != NULL);
    TEST(json_parse_string("null") != NULL);
    TEST(json_parse_string("true") != NULL);
    TEST(json_parse_string("false") != NULL);
    TEST(json_parse_string("\"string\"") != NULL);
    TEST(json_parse_string("123") != NULL);
    TEST(json_parse_string("[\"lorem\",]") != NULL);
    TEST(json_parse_string("{\"lorem\":\"ipsum\",}") != NULL);

    /* Test UTF-16 parsing */
    TEST(STREQ(json_string(json_parse_string("\"\\u0024x\"")), "$x"));
    TEST(STREQ(json_string(json_parse_string("\"\\u00A2x\"")), "¢x"));
    TEST(STREQ(json_string(json_parse_string("\"\\u20ACx\"")), "€x"));
    TEST(STREQ(json_string(json_parse_string("\"\\uD801\\uDC37x\"")), "𐐷x"));

    /* Testing invalid strings */
    g_malloc_count = 0;
    TEST(json_parse_string(NULL) == NULL);
    TEST(json_parse_string("") == NULL); /* empty string */
    TEST(json_parse_string("{lorem:ipsum}") == NULL);
    TEST(json_parse_string("{\"lorem\":\"ipsum\",]") == NULL);
    TEST(json_parse_string("{\"lorem\":\"ipsum\",,}") == NULL);
    TEST(json_parse_string("[,]") == NULL);
    TEST(json_parse_string("[,") == NULL);
    TEST(json_parse_string("[") == NULL);
    TEST(json_parse_string("]") == NULL);
    TEST(json_parse_string("{\"a\":0,\"a\":0}") == NULL); /* duplicate keys */
    TEST(json_parse_string("{:,}") == NULL);
    TEST(json_parse_string("{,}") == NULL);
    TEST(json_parse_string("{,") == NULL);
    TEST(json_parse_string("{:") == NULL);
    TEST(json_parse_string("{") == NULL);
    TEST(json_parse_string("}") == NULL);
    TEST(json_parse_string("x") == NULL);
    TEST(json_parse_string("{:\"no name\"}") == NULL);
    TEST(json_parse_string("[,\"no first value\"]") == NULL);
    TEST(json_parse_string("{\"key\"\"value\"}") == NULL);
    TEST(json_parse_string("{\"a\"}") == NULL);
    TEST(json_parse_string("[\"\\u00zz\"]") == NULL); /* invalid utf value */
    TEST(json_parse_string("[\"\\u00\"]") == NULL); /* invalid utf value */
    TEST(json_parse_string("[\"\\u\"]") == NULL); /* invalid utf value */
    TEST(json_parse_string("[\"\\\"]") == NULL); /* control character */
    TEST(json_parse_string("[\"\"\"]") == NULL); /* control character */
    TEST(json_parse_string("[\"\0\"]") == NULL); /* control character */
    TEST(json_parse_string("[\"\a\"]") == NULL); /* control character */
    TEST(json_parse_string("[\"\b\"]") == NULL); /* control character */
    TEST(json_parse_string("[\"\t\"]") == NULL); /* control character */
    TEST(json_parse_string("[\"\n\"]") == NULL); /* control character */
    TEST(json_parse_string("[\"\f\"]") == NULL); /* control character */
    TEST(json_parse_string("[\"\r\"]") == NULL); /* control character */
    TEST(json_parse_string("[0x2]") == NULL);    /* hex */
    TEST(json_parse_string("[0X2]") == NULL);    /* HEX */
    TEST(json_parse_string("[07]") == NULL);     /* octals */
    TEST(json_parse_string("[0070]") == NULL);
    TEST(json_parse_string("[07.0]") == NULL);
    TEST(json_parse_string("[-07]") == NULL);
    TEST(json_parse_string("[-007]") == NULL);
    TEST(json_parse_string("[-07.0]") == NULL);
    TEST(json_parse_string("[\"\\uDF67\\uD834\"]") == NULL); /* wrong order surrogate pair */
    TEST(json_parse_string("[1.7976931348623157e309]") == NULL);
    TEST(json_parse_string("[-1.7976931348623157e309]") == NULL);
    TEST(g_malloc_count == 0);
}

void test_suite_4(void) {
    const char *filename = "test_2.txt";
    JSON_Value *a = NULL, *a_copy = NULL;
    a = json_parse_file(get_file_path(filename));
    TEST(json_value_equals(a, a)); /* test equality test */
    a_copy = json_value_deep_copy(a);
    TEST(a_copy != NULL);
    TEST(json_value_equals(a, a_copy));
}

void test_suite_5(void) {
    double zero = 0.0; /* msvc is silly (workaround for error C2124) */

    JSON_Value *val_from_file = json_parse_file(get_file_path("test_5.txt"));

    JSON_Value *val = NULL, *val_with_parent;
    JSON_Object *obj = NULL;
    JSON_Array *interests_arr = NULL;

    JSON_Value *remove_test_val = NULL;
    JSON_Array *remove_test_arr = NULL;

    val = json_value_init_object();
    TEST(val != NULL);

    obj = json_value_get_object(val);
    TEST(obj != NULL);

    TEST(json_object_set_string(obj, "first", "John") == JSONSuccess);
    TEST(json_object_set_string(obj, "last", "Doe") == JSONSuccess);
    TEST(json_object_set_number(obj, "age", 25) == JSONSuccess);
    TEST(json_object_set_boolean(obj, "registered", 1) == JSONSuccess);

    TEST(json_object_set_value(obj, "interests", json_value_init_array()) == JSONSuccess);
    interests_arr = json_object_get_array(obj, "interests");
    TEST(interests_arr != NULL);
    TEST(json_array_append_string(interests_arr, "Writing") == JSONSuccess);
    TEST(json_array_append_string(interests_arr, "Mountain Biking") == JSONSuccess);
    TEST(json_array_replace_string(interests_arr, 0, "Reading") == JSONSuccess);

    TEST(json_object_dotset_string(obj, "favorites.color", "blue") == JSONSuccess);
    TEST(json_object_dotset_string(obj, "favorites.sport", "running") == JSONSuccess);
    TEST(json_object_dotset_string(obj, "favorites.fruit", "apple") == JSONSuccess);
    TEST(json_object_dotremove(obj, "favorites.fruit") == JSONSuccess);
    TEST(json_object_set_string(obj, "utf string", "lorem ipsum") == JSONSuccess);
    TEST(json_object_set_string(obj, "utf-8 string", "あいうえお") == JSONSuccess);
    TEST(json_object_set_string(obj, "surrogate string", "lorem𝄞ipsum𝍧lorem") == JSONSuccess);
    TEST(json_object_set_string_with_len(obj, "string with null", "abc\0def", 7) == JSONSuccess);
    TEST(json_object_set_string(obj, "windows path", "C:\\Windows\\Path") == JSONSuccess);
    TEST(json_value_equals(val_from_file, val));

    TEST(json_object_set_string(obj, NULL, "") == JSONFailure);
    TEST(json_object_set_string(obj, "last", NULL) == JSONFailure);
    TEST(json_object_set_string(obj, NULL, NULL) == JSONFailure);
    TEST(json_object_set_value(obj, NULL, NULL) == JSONFailure);

    TEST(json_object_dotset_string(obj, NULL, "") == JSONFailure);
    TEST(json_object_dotset_string(obj, "favorites.color", NULL) == JSONFailure);
    TEST(json_object_dotset_string(obj, NULL, NULL) == JSONFailure);
    TEST(json_object_dotset_value(obj, NULL, NULL) == JSONFailure);

    TEST(json_array_append_string(NULL, "lorem") == JSONFailure);
    TEST(json_array_append_value(interests_arr, NULL) == JSONFailure);
    TEST(json_array_append_value(NULL, NULL) == JSONFailure);

    TEST(json_array_remove(NULL, 0) == JSONFailure);
    TEST(json_array_replace_value(interests_arr, 0, NULL) == JSONFailure);
    TEST(json_array_replace_string(NULL, 0, "lorem") == JSONFailure);
    TEST(json_array_replace_string(interests_arr, 100, "not existing") == JSONFailure);

    TEST(json_array_append_string(json_object_get_array(obj, "interests"), NULL) == JSONFailure);

    TEST(json_array_append_string(interests_arr, "Writing") == JSONSuccess);
    TEST(json_array_remove(interests_arr, 0) == JSONSuccess);
    TEST(json_array_remove(interests_arr, 1) == JSONSuccess);
    TEST(json_array_remove(interests_arr, 0) == JSONSuccess);
    TEST(json_array_remove(interests_arr, 0) == JSONFailure); /* should be empty by now */

    val_with_parent = json_value_init_null();
    TEST(json_object_set_value(obj, "x", val_with_parent) == JSONSuccess);
    TEST(json_object_set_value(obj, "x", val_with_parent) == JSONFailure);

    val_with_parent = json_value_init_null();
    TEST(json_array_append_value(interests_arr, val_with_parent) == JSONSuccess);
    TEST(json_array_append_value(interests_arr, val_with_parent) == JSONFailure);

    val_with_parent = json_value_init_null();
    TEST(json_array_replace_value(interests_arr, 0, val_with_parent) == JSONSuccess);
    TEST(json_array_replace_value(interests_arr, 0, val_with_parent) == JSONFailure);

    TEST(json_object_remove(obj, "interests") == JSONSuccess);

    /* UTF-8 tests */
    TEST(json_object_set_string(obj, "correct string", "κόσμε") == JSONSuccess);

    TEST(json_object_set_string(obj, "boundary 1", "\xed\x9f\xbf") == JSONSuccess);
    TEST(json_object_set_string(obj, "boundary 2", "\xee\x80\x80") == JSONSuccess);
    TEST(json_object_set_string(obj, "boundary 3", "\xef\xbf\xbd") == JSONSuccess);
    TEST(json_object_set_string(obj, "boundary 4", "\xf4\x8f\xbf\xbf") == JSONSuccess);

    TEST(json_object_set_string(obj, "first continuation byte", "\x80") == JSONFailure);
    TEST(json_object_set_string(obj, "last continuation byte", "\xbf") == JSONFailure);

    TEST(json_object_set_string(obj, "impossible sequence 1", "\xfe") == JSONFailure);
    TEST(json_object_set_string(obj, "impossible sequence 2", "\xff") == JSONFailure);
    TEST(json_object_set_string(obj, "impossible sequence 3", "\xfe\xfe\xff\xff") == JSONFailure);

    TEST(json_object_set_string(obj, "overlong 1", "\xc0\xaf") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong 2", "\xc1\xbf") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong 3", "\xe0\x80\xaf") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong 4", "\xe0\x9f\xbf") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong 5", "\xf0\x80\x80\xaf") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong 6", "\xf0\x8f\xbf\xbf") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong 7", "\xf0\x8f\xbf\xbf") == JSONFailure);

    TEST(json_object_set_string(obj, "overlong null 1", "\xc0\x80") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong null 2", "\xe0\x80\x80") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong null 3", "\xf0\x80\x80\x80") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong null 4", "\xf8\x80\x80\x80\x80") == JSONFailure);
    TEST(json_object_set_string(obj, "overlong null 5", "\xfc\x80\x80\x80\x80\x80") == JSONFailure);

    TEST(json_object_set_string(obj, "single surrogate 1", "\xed\xa0\x80") == JSONFailure);
    TEST(json_object_set_string(obj, "single surrogate 2", "\xed\xaf\xbf") == JSONFailure);
    TEST(json_object_set_string(obj, "single surrogate 3", "\xed\xbf\xbf") == JSONFailure);

    /* Testing removing values from array, order of the elements should be preserved */
    remove_test_val = json_parse_string("[1, 2, 3, 4, 5]");
    remove_test_arr = json_array(remove_test_val);
    json_array_remove(remove_test_arr, 2);
    TEST(json_value_equals(remove_test_val, json_parse_string("[1, 2, 4, 5]")));
    json_array_remove(remove_test_arr, 0);
    TEST(json_value_equals(remove_test_val, json_parse_string("[2, 4, 5]")));
    json_array_remove(remove_test_arr, 2);
    TEST(json_value_equals(remove_test_val, json_parse_string("[2, 4]")));

    /* Testing nan and inf */
    TEST(json_object_set_number(obj, "num", 0.0 / zero) == JSONFailure);
    TEST(json_object_set_number(obj, "num", 1.0 / zero) == JSONFailure);
}

void test_suite_6(void) {
    const char *filename = "test_2.txt";
    JSON_Value *a = NULL;
    JSON_Value *b = NULL;
    a = json_parse_file(get_file_path(filename));
    b = json_parse_file(get_file_path(filename));
    TEST(json_value_equals(a, b));
    json_object_set_string(json_object(a), "string", "eki");
    TEST(!json_value_equals(a, b));
    a = json_value_deep_copy(b);
    TEST(json_value_equals(a, b));
    json_array_append_number(json_object_get_array(json_object(b), "string array"), 1337);
    TEST(!json_value_equals(a, b));
}

void test_suite_7(void) {
    JSON_Value *val_from_file = json_parse_file(get_file_path("test_5.txt"));
    JSON_Value *schema = json_value_init_object();
    JSON_Object *schema_obj = json_value_get_object(schema);
    JSON_Array *interests_arr = NULL;
    json_object_set_string(schema_obj, "first", "");
    json_object_set_string(schema_obj, "last", "");
    json_object_set_number(schema_obj, "age", 0);
    json_object_set_value(schema_obj, "interests", json_value_init_array());
    interests_arr = json_object_get_array(schema_obj, "interests");
    json_array_append_string(interests_arr, "");
    json_object_set_null(schema_obj, "favorites");
    TEST(json_validate(schema, val_from_file) == JSONSuccess);
    json_object_set_string(schema_obj, "age", "");
    TEST(json_validate(schema, val_from_file) == JSONFailure);
}

void test_suite_8(void) {
    const char *filename = "test_2.txt";
    const char *temp_filename = "test_2_serialized.txt";
    JSON_Value *a = NULL;
    JSON_Value *b = NULL;
    char *buf = NULL;
    size_t serialization_size = 0;
    a = json_parse_file(get_file_path(filename));
    TEST(json_serialize_to_file(a, get_file_path(temp_filename)) == JSONSuccess);
    b = json_parse_file(get_file_path(temp_filename));
    TEST(json_value_equals(a, b));
    remove(temp_filename);
    serialization_size = json_serialization_size(a);
    buf = json_serialize_to_string(a);
    TEST((strlen(buf)+1) == serialization_size);
}

void test_suite_9(void) {
    const char *filename = "test_2_pretty.txt";
    const char *temp_filename = "test_2_serialized_pretty.txt";
    char *file_contents = NULL;
    char *serialized = NULL;
    JSON_Value *a = NULL;
    JSON_Value *b = NULL;
    size_t serialization_size = 0;
    a = json_parse_file(get_file_path(filename));
    TEST(json_serialize_to_file_pretty(a, get_file_path(temp_filename)) == JSONSuccess);
    b = json_parse_file(get_file_path(temp_filename));
    TEST(json_value_equals(a, b));
    remove(temp_filename);
    serialization_size = json_serialization_size_pretty(a);
    serialized = json_serialize_to_string_pretty(a);
    TEST((strlen(serialized)+1) == serialization_size);

    file_contents = read_file(get_file_path(filename));

    TEST(STREQ(file_contents, serialized));
}

void test_suite_10(void) {
    JSON_Value *val;
    char *serialized;

    g_malloc_count = 0;

    val = json_parse_file(get_file_path("test_1_1.txt"));
    json_value_free(val);

    val = json_parse_file(get_file_path("test_1_3.txt"));
    json_value_free(val);

    val = json_parse_file(get_file_path("test_2.txt"));
    serialized = json_serialize_to_string_pretty(val);
    json_free_serialized_string(serialized);
    json_value_free(val);

    val = json_parse_file(get_file_path("test_2_pretty.txt"));
    json_value_free(val);

    TEST(g_malloc_count == 0);
}

void test_suite_11(void) {
    const char * array_with_slashes = "[\"a/b/c\"]";
    const char * array_with_escaped_slashes = "[\"a\\/b\\/c\"]";
    char *serialized = NULL;
    JSON_Value *value = json_parse_string(array_with_slashes);

    serialized = json_serialize_to_string(value);
    TEST(STREQ(array_with_escaped_slashes, serialized));

    json_set_escape_slashes(0);
    serialized = json_serialize_to_string(value);
    TEST(STREQ(array_with_slashes, serialized));

    json_set_escape_slashes(1);
    serialized = json_serialize_to_string(value);
    TEST(STREQ(array_with_escaped_slashes, serialized));
}

void test_suite_12(void) {
    static const char buf_no_prefix[] = "\xf0\x9f\x98\x80";
    static const char buf_4_byte[] = "abcd\xf0\x9f\x98\x80";
    static const char buf_3_byte[] = "ab\xe2\x82\xac";
    static const char buf_2_byte[] = "ab\xc2\xa9";
    JSON_Value *value = NULL;
    
    TEST(json_value_init_string_with_len(buf_no_prefix, 1) == NULL);
    TEST(json_value_init_string_with_len(buf_no_prefix, 2) == NULL);
    TEST(json_value_init_string_with_len(buf_no_prefix, 3) == NULL);
    TEST(json_value_init_string_with_len(buf_4_byte, 5) == NULL);
    TEST(json_value_init_string_with_len(buf_4_byte, 6) == NULL);
    TEST(json_value_init_string_with_len(buf_4_byte, 7) == NULL);
    TEST(json_value_init_string_with_len(buf_3_byte, 3) == NULL);
    TEST(json_value_init_string_with_len(buf_3_byte, 4) == NULL);
    TEST(json_value_init_string_with_len(buf_2_byte, 3) == NULL);

    value = json_value_init_string_with_len(buf_no_prefix, 4);
    TEST(value != NULL && json_value_get_string_len(value) == 4);
    json_value_free(value);
    value = json_value_init_string_with_len(buf_4_byte, 8);
    TEST(value != NULL && json_value_get_string_len(value) == 8);
    json_value_free(value);
    value = json_value_init_string_with_len(buf_3_byte, 5);
    TEST(value != NULL && json_value_get_string_len(value) == 5);
    json_value_free(value);
    value = json_value_init_string_with_len(buf_2_byte, 4);
    TEST(value != NULL && json_value_get_string_len(value) == 4);
    json_value_free(value);
}

void test_memory_leaks(void) {
    g_malloc_count = 0;

    TEST(json_object_set_string(NULL, "lorem", "ipsum") == JSONFailure);
    TEST(json_object_set_number(NULL, "lorem", 42) == JSONFailure);
    TEST(json_object_set_boolean(NULL, "lorem", 0) == JSONFailure);
    TEST(json_object_set_null(NULL, "lorem") == JSONFailure);

    TEST(json_parse_string("{\"\\u0000\"") == NULL);

    TEST(g_malloc_count == 0);
}

void test_failing_allocations(void) {
    const char *filename = "test_2.txt";
    JSON_Value *root_value = NULL;
    JSON_Object *root_object = NULL;
    int i = 0;
    int n = 0;
    char key_val_buf[32];

    json_set_allocation_functions(failing_malloc, failing_free);

    printf("Testing failing allocations: ");

    while (1) {
/*        printf("Failing at allocation %d\n", n); */
        g_failing_alloc.allocation_to_fail = n;
        g_failing_alloc.alloc_count = 0;
        g_failing_alloc.total_count = 0;
        g_failing_alloc.has_failed = 0;
        g_failing_alloc.should_fail = 1;
        n++;

        root_value = json_parse_file(get_file_path(filename));
        if (g_failing_alloc.has_failed) {
            if (root_value) {
                printf("Allocation has failed but parsing succeeded after allocation %d\n", n - 1);
                g_tests_failed++;
                return;
            }
        }

        if (root_value) {
            root_object = json_object(root_value);
            for (i = 0; i < 64; i++) {
                sprintf(key_val_buf, "%d", i);
                json_object_set_string(root_object, key_val_buf, key_val_buf);
            }

            for (i = 0; i < 64; i++) {
                sprintf(key_val_buf, "%d", i);
                json_object_set_string(root_object, key_val_buf, key_val_buf);
            }

            json_object_dotset_number(root_object, "ala.ma.kota", 123);
            json_object_dotremove(root_object, "ala.ma.kota");
        }

        json_value_free(root_value);

        if (g_failing_alloc.alloc_count != 0) {
            printf("Leak after failing allocation %d\n", n - 1);
            g_tests_failed++;
            return;
        }

        if (!g_failing_alloc.has_failed) {
            break;
        }
    }

    json_set_allocation_functions(counted_malloc, counted_free);
    printf("OK (tested %d failing allocations)\n", n - 1);
    g_tests_passed++;
}

void test_custom_number_format(void) {
    g_malloc_count = 0;
    {
        char *serialized = NULL;
        JSON_Value *val = json_value_init_number(0.6);
        json_set_float_serialization_format("%.1f");
        serialized = json_serialize_to_string(val);
        json_set_float_serialization_format(NULL);
        TEST(STREQ(serialized, "0.6"));
        json_free_serialized_string(serialized);
        json_value_free(val);
    }
    TEST(g_malloc_count == 0);
}

static int custom_serialization_func_called = 0;
static int custom_serialization_func(double num, char *buf) {
    char num_buf[32];
    custom_serialization_func_called = 1;
    if (buf == NULL)
        buf = num_buf;
    return sprintf(buf, "%.1f", num);
}

void test_custom_number_serialization_function(void) {
    g_malloc_count = 0;
    {
        /* We just test that custom_serialization_func() gets called, not it's performance */
        char *serialized = NULL;
        JSON_Value *val = json_value_init_number(0.6);
        json_set_number_serialization_function(custom_serialization_func);
        serialized = json_serialize_to_string(val);
        TEST(STREQ(serialized, "0.6"));
        TEST(custom_serialization_func_called);
        json_set_number_serialization_function(NULL);
        json_free_serialized_string(serialized);
        json_value_free(val);
    }
    TEST(g_malloc_count == 0);
}

void test_object_clear(void) {
    g_malloc_count = 0;
    {
        JSON_Value *val = json_value_init_object();
        JSON_Object *obj = json_value_get_object(val);
        json_object_set_string(obj, "foo", "bar");
        json_object_clear(obj);
        TEST(json_object_get_value(obj, "foo") == NULL);
        json_value_free(val);
    }
    TEST(g_malloc_count == 0);
}

void print_commits_info(const char *username, const char *repo) {
    JSON_Value *root_value;
    JSON_Array *commits;
    JSON_Object *commit;
    size_t i;

    char curl_command[512];
    char cleanup_command[256];
    char output_filename[] = "commits.json";

    /* it ain't pretty, but it's not a libcurl tutorial */
    sprintf(curl_command,
        "curl -s \"https://api.github.com/repos/%s/%s/commits\" > %s",
        username, repo, output_filename);
    sprintf(cleanup_command, "rm -f %s", output_filename);
    system(curl_command);

    /* parsing json and validating output */
    root_value = json_parse_file(get_file_path(output_filename));
    if (json_value_get_type(root_value) != JSONArray) {
        system(cleanup_command);
        return;
    }

    /* getting array from root value and printing commit info */
    commits = json_value_get_array(root_value);
    printf("%-10.10s %-10.10s %s\n", "Date", "SHA", "Author");
    for (i = 0; i < json_array_get_count(commits); i++) {
        commit = json_array_get_object(commits, i);
        printf("%.10s %.10s %s\n",
               json_object_dotget_string(commit, "commit.author.date"),
               json_object_get_string(commit, "sha"),
               json_object_dotget_string(commit, "commit.author.name"));
    }

    /* cleanup code */
    json_value_free(root_value);
    system(cleanup_command);
}

void persistence_example(void) {
    JSON_Value *schema = json_parse_string("{\"name\":\"\"}");
    JSON_Value *user_data = json_parse_file(get_file_path("user_data.json"));
    char buf[256];
    const char *name = NULL;
    if (user_data == NULL || json_validate(schema, user_data) != JSONSuccess) {
        puts("Enter your name:");
        scanf("%s", buf);
        user_data = json_value_init_object();
        json_object_set_string(json_object(user_data), "name", buf);
        json_serialize_to_file(user_data, "user_data.json");
    }
    name = json_object_get_string(json_object(user_data), "name");
    printf("Hello, %s.", name);
    json_value_free(schema);
    json_value_free(user_data);
    return;
}

void serialization_example(void) {
    JSON_Value *root_value = json_value_init_object();
    JSON_Object *root_object = json_value_get_object(root_value);
    char *serialized_string = NULL;
    json_object_set_string(root_object, "name", "John Smith");
    json_object_set_number(root_object, "age", 25);
    json_object_dotset_string(root_object, "address.city", "Cupertino");
    json_object_dotset_value(root_object, "contact.emails",
                             json_parse_string("[\"email@example.com\", \"email2@example.com\"]"));
    serialized_string = json_serialize_to_string_pretty(root_value);
    puts(serialized_string);
    json_free_serialized_string(serialized_string);
    json_value_free(root_value);
}

static char * read_file(const char * file_path) {
    FILE *fp = NULL;
    size_t size_to_read = 0;
    size_t size_read = 0;
    long pos;
    char *file_contents;
    fp = fopen(file_path, "r");
    if (!fp) {
        assert(0);
        return NULL;
    }
    fseek(fp, 0L, SEEK_END);
    pos = ftell(fp);
    if (pos < 0) {
        fclose(fp);
        assert(0);
        return NULL;
    }
    size_to_read = pos;
    rewind(fp);
    file_contents = (char*)malloc(sizeof(char) * (size_to_read + 1));
    if (!file_contents) {
        fclose(fp);
        assert(0);
        return NULL;
    }
    size_read = fread(file_contents, 1, size_to_read, fp);
    if (size_read == 0 || ferror(fp)) {
        fclose(fp);
        free(file_contents);
        assert(0);
        return NULL;
    }
    fclose(fp);
    file_contents[size_read] = '\0';
    return file_contents;
}

const char* get_file_path(const char *filename) {
    static char path_buf[2048] = { 0 };
    memset(path_buf, 0, sizeof(path_buf));
    sprintf(path_buf, "%s/%s", g_tests_path, filename);
    return path_buf;
}

static void *counted_malloc(size_t size) {
    void *res = malloc(size);
    if (res != NULL) {
        g_malloc_count++;
    }
    return res;
}

static void counted_free(void *ptr) {
    if (ptr != NULL) {
        g_malloc_count--;
    }
    free(ptr);
}

static void *failing_malloc(size_t size) {
    void *res = NULL;
    if (g_failing_alloc.should_fail && g_failing_alloc.total_count >= g_failing_alloc.allocation_to_fail) {
        g_failing_alloc.has_failed = 1;
        return NULL;
    }
    res = malloc(size);
    if (res != NULL) {
        g_failing_alloc.total_count++;
        g_failing_alloc.alloc_count++;
    }
    return res;
}

static void failing_free(void *ptr) {
    if (ptr != NULL) {
        g_failing_alloc.alloc_count--;
    }
    free(ptr);
}

void test_deep_copy_types(void) {
    const char *inputs[] = {
        "null", "false", "true", "0", "-42.5", "42.5",
        "\"\"", "\"a\"", "\"a\\u0000b\"", "\"\\u00e9\"", "[]", "{}"
    };
    const JSON_Value_Type types[] = {
        JSONNull, JSONBoolean, JSONBoolean, JSONNumber, JSONNumber, JSONNumber,
        JSONString, JSONString, JSONString, JSONString, JSONArray, JSONObject
    };
    const char *strings[] = { "", "a", "a\0b", "\xc3\xa9" };
    const size_t lengths[] = { 0, 1, 3, 2 };
    const double numbers[] = { 0.0, -42.5, 42.5 };
    size_t i;

    g_malloc_count = 0;
    TEST(json_value_deep_copy(NULL) == NULL);
    for (i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++) {
        JSON_Value *source = json_parse_string(inputs[i]);
        JSON_Value *copy = json_value_deep_copy(source);
        TEST(source != NULL);
        TEST(copy != NULL && copy != source);
        TEST(json_value_get_type(copy) == types[i]);
        TEST(json_value_equals(source, copy));
        TEST(json_value_get_parent(copy) == NULL);
        if (types[i] == JSONString) {
            TEST(json_value_get_string(copy) != json_value_get_string(source));
        }
        json_value_free(source);
        /* Explicit oracles still apply after the source has been freed. */
        if (types[i] == JSONBoolean) {
            TEST(json_value_get_boolean(copy) == (i == 2 ? 1 : 0));
        } else if (types[i] == JSONNumber) {
            TEST(DBL_EQ(json_value_get_number(copy), numbers[i - 3]));
        } else if (types[i] == JSONString) {
            const char *str = json_value_get_string(copy);
            TEST(json_value_get_string_len(copy) == lengths[i - 6]);
            TEST(str != NULL && json_value_get_string_len(copy) == lengths[i - 6] &&
                 memcmp(str, strings[i - 6], lengths[i - 6] + 1) == 0);
        } else if (types[i] == JSONArray) {
            TEST(json_array_get_count(json_array(copy)) == 0);
            TEST(json_array_append_null(json_array(copy)) == JSONSuccess);
            TEST(json_array_get_count(json_array(copy)) == 1);
        } else if (types[i] == JSONObject) {
            TEST(json_object_get_count(json_object(copy)) == 0);
            TEST(json_object_set_null(json_object(copy), "") == JSONSuccess);
            TEST(json_object_has_value_of_type(json_object(copy), "", JSONNull));
        }
        json_value_free(copy);
        TEST(g_malloc_count == 0);
    }
}

void test_deep_copy_nested(void) {
    char input[256] = "";
    JSON_Value *source, *copy, *source_node, *copy_node;
    size_t i;

    g_malloc_count = 0;
    /* Sixteen object/array pairs: 32 container levels above the leaf. */
    for (i = 0; i < 16; i++) {
        strcat(input, "{\"child\":[");
    }
    strcat(input, "{\"value\":7}");
    for (i = 0; i < 16; i++) {
        strcat(input, "]}");
    }
    source = json_parse_string(input);
    copy = json_value_deep_copy(source);
    TEST(source != NULL);
    TEST(copy != NULL && copy != source);
    TEST(json_value_equals(source, copy));
    TEST(json_value_get_parent(copy) == NULL);
    source_node = source;
    copy_node = copy;
    for (i = 0; i < 16; i++) {
        JSON_Value *source_array = json_object_get_value(json_object(source_node), "child");
        JSON_Value *copy_array = json_object_get_value(json_object(copy_node), "child");
        JSON_Value *copy_child = json_array_get_value(json_array(copy_array), 0);
        TEST(json_value_get_type(copy_node) == JSONObject);
        TEST(json_object_get_count(json_object(copy_node)) == 1);
        TEST(copy_array != NULL && copy_array != source_array);
        TEST(json_value_get_type(copy_array) == JSONArray);
        TEST(json_array_get_count(json_array(copy_array)) == 1);
        TEST(json_value_get_parent(copy_array) == copy_node);
        TEST(copy_child != NULL && json_value_get_parent(copy_child) == copy_array);
        source_node = json_array_get_value(json_array(source_array), 0);
        copy_node = copy_child;
        TEST(copy_node != NULL && copy_node != source_node);
    }
    TEST(DBL_EQ(json_object_get_number(json_object(copy_node), "value"), 7.0));
    TEST(json_object_set_number(json_object(copy_node), "value", 99.0) == JSONSuccess);
    TEST(DBL_EQ(json_object_get_number(json_object(source_node), "value"), 7.0));
    TEST(DBL_EQ(json_object_get_number(json_object(copy_node), "value"), 99.0));
    json_value_free(source);
    TEST(DBL_EQ(json_object_get_number(json_object(copy_node), "value"), 99.0));
    json_value_free(copy);
    TEST(g_malloc_count == 0);
}

void test_deep_copy_independence(void) {
    const char *input = "{\"\":\"a\\u0000b\",\"items\":[{\"name\":\"old\"},true,null,2],\"meta\":{\"keep\":1}}";
    JSON_Value *source, *copy, *expected, *subtree;
    JSON_Array *source_items, *copy_items;

    g_malloc_count = 0;
    source = json_parse_string(input);
    expected = json_parse_string(input);
    copy = json_value_deep_copy(source);
    source_items = json_object_get_array(json_object(source), "items");
    copy_items = json_object_get_array(json_object(copy), "items");
    TEST(source != NULL && expected != NULL);
    TEST(copy != NULL && copy != source);
    TEST(json_value_equals(copy, expected));
    TEST(source_items != NULL && copy_items != NULL && source_items != copy_items);
    TEST(json_object_set_string(json_array_get_object(copy_items, 0), "name", "copy") == JSONSuccess);
    TEST(json_array_replace_boolean(copy_items, 1, 0) == JSONSuccess);
    TEST(json_array_append_number(copy_items, 9) == JSONSuccess);
    TEST(json_object_remove(json_object(copy), "meta") == JSONSuccess);
    TEST(json_object_set_string(json_object(copy), "", "changed") == JSONSuccess);
    TEST(json_value_equals(source, expected));
    json_value_free(expected);
    expected = json_parse_string("{\"\":\"changed\",\"items\":[{\"name\":\"copy\"},false,null,2,9]}");
    TEST(expected != NULL && json_value_equals(copy, expected));

    /* Copy a non-root value: its parent must not be inherited. */
    subtree = json_value_deep_copy(json_array_get_value(source_items, 0));
    TEST(subtree != NULL && subtree != json_array_get_value(source_items, 0));
    TEST(json_value_get_parent(subtree) == NULL);
    TEST(json_object_set_string(json_array_get_object(source_items, 0), "name", "source") == JSONSuccess);
    TEST(json_array_clear(source_items) == JSONSuccess);
    TEST(json_object_dotset_number(json_object(source), "meta.keep", 3) == JSONSuccess);
    TEST(json_value_equals(copy, expected));
    json_value_free(source);
    TEST(json_value_equals(copy, expected));
    TEST(STREQ(json_object_get_string(json_object(subtree), "name"), "old"));
    TEST(json_array_append_value(copy_items, subtree) == JSONSuccess);
    if (json_value_get_parent(subtree) == NULL) {
        json_value_free(subtree);
    } else {
        TEST(json_value_get_parent(subtree) == json_array_get_wrapping_value(copy_items));
        TEST(STREQ(json_object_get_string(json_array_get_object(copy_items, 5), "name"), "old"));
    }
    json_value_free(expected);
    json_value_free(copy);
    TEST(g_malloc_count == 0);
}

void test_value_accessors(void) {
    g_malloc_count = 0;
    {
        JSON_Value *root = json_parse_string(
            "[null, false, true, 0, -42.5, 42.5, \"\", \"a\","
            " \"a\\u0000b\", \"\\u00e9\", [], {}]");
        JSON_Array *array = json_value_get_array(root);
        const JSON_Value_Type types[] = {
            JSONNull, JSONBoolean, JSONBoolean, JSONNumber, JSONNumber,
            JSONNumber, JSONString, JSONString, JSONString, JSONString,
            JSONArray, JSONObject
        };
        size_t i;

        TEST(root != NULL);
        TEST(json_array_get_count(array) == sizeof(types) / sizeof(types[0]));

        /* All JSON types, including JSON null (distinct from a NULL pointer). */
        for (i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
            TEST(json_type(json_array_get_value(array, i)) == types[i]);
        }
        TEST(json_type(NULL) == JSONError);

        /* Valid false must be distinguishable from the failure sentinel. */
        TEST(json_boolean(json_array_get_value(array, 1)) == 0);
        TEST(json_boolean(json_array_get_value(array, 2)) == 1);
        TEST(json_boolean(json_array_get_value(array, 3)) == -1);
        TEST(json_boolean(json_array_get_value(array, 0)) == -1);
        TEST(json_boolean(NULL) == -1);

        /* Zero, negative and positive fractions; no boolean conversion. */
        TEST(DBL_EQ(json_number(json_array_get_value(array, 3)), 0.0));
        TEST(DBL_EQ(json_number(json_array_get_value(array, 4)), -42.5));
        TEST(DBL_EQ(json_number(json_array_get_value(array, 5)), 42.5));
        TEST(DBL_EQ(json_number(json_array_get_value(array, 2)), 0.0));
        TEST(DBL_EQ(json_number(json_array_get_value(array, 0)), 0.0));
        TEST(DBL_EQ(json_number(NULL), 0.0));

        /* Byte lengths exclude the terminator but include embedded NUL. */
        TEST(json_string_len(json_array_get_value(array, 6)) == 0);
        TEST(json_string_len(json_array_get_value(array, 7)) == 1);
        TEST(json_string_len(json_array_get_value(array, 8)) == 3);
        TEST(json_string_len(json_array_get_value(array, 9)) == 2);
        TEST(json_string_len(json_array_get_value(array, 2)) == 0);
        TEST(json_string_len(json_array_get_value(array, 0)) == 0);
        TEST(json_string_len(NULL) == 0);

        json_value_free(root);
    }
    TEST(g_malloc_count == 0);
}

void test_object_dotget_apis(void) {
    g_malloc_count = 0;
    {
        JSON_Value *root = json_parse_string(
            "{\"top\": \"x\", \"outer\": {\"inner\": {\"id\": 42},"
            " \"empty_object\": {}, \"text\": \"hello\", \"empty\": \"\","
            " \"embedded\": \"a\\u0000b\", \"utf8\": \"\\u00e9\","
            " \"number\": 7, \"null\": null, \"array\": []}}");
        JSON_Object *object = json_value_get_object(root);
        JSON_Object *outer = json_object_get_object(object, "outer");
        JSON_Object *inner = json_object_get_object(outer, "inner");
        JSON_Object *result = NULL;
        const char *missing_paths[] = {
            "missing", "outer.missing", "missing.child",
            "outer.number.child", "outer.null.child", "outer.array.child", ""
        };
        size_t i;

        TEST(object != NULL);
        TEST(outer != NULL);
        TEST(inner != NULL);

        /* Return the stored object, not a copy or a different ancestor. */
        TEST(json_object_dotget_object(object, "outer") == outer);
        result = json_object_dotget_object(object, "outer.inner");
        TEST(result != NULL && result == inner);
        TEST(DBL_EQ(json_object_get_number(result, "id"), 42.0));
        result = json_object_dotget_object(object, "outer.empty_object");
        TEST(result != NULL);
        TEST(json_object_get_count(result) == 0);
        TEST(json_object_dotget_object(object, "outer.text") == NULL);
        TEST(json_object_dotget_object(object, "outer.null") == NULL);
        TEST(json_object_dotget_object(object, "outer.array") == NULL);

        /* A zero length alone cannot distinguish an empty string from failure. */
        TEST(STREQ(json_object_dotget_string(object, "outer.empty"), ""));
        TEST(json_object_dotget_string_len(object, "outer.empty") == 0);
        TEST(json_object_dotget_string_len(object, "top") == 1);
        TEST(json_object_dotget_string_len(object, "outer.text") == 5);
        TEST(json_object_dotget_string_len(object, "outer.embedded") == 3);
        TEST(json_object_dotget_string_len(object, "outer.utf8") == 2);
        TEST(json_object_dotget_string_len(object, "outer.inner") == 0);
        TEST(json_object_dotget_string_len(object, "outer.number") == 0);
        TEST(json_object_dotget_string_len(object, "outer.null") == 0);

        /* Missing keys and non-object intermediate nodes cannot be traversed. */
        for (i = 0; i < sizeof(missing_paths) / sizeof(missing_paths[0]); i++) {
            TEST(json_object_dotget_object(object, missing_paths[i]) == NULL);
            TEST(json_object_dotget_string_len(object, missing_paths[i]) == 0);
        }
        TEST(json_object_dotget_object(NULL, "outer") == NULL);
        TEST(json_object_dotget_object(NULL, "outer.inner") == NULL);
        TEST(json_object_dotget_string_len(NULL, "top") == 0);
        TEST(json_object_dotget_string_len(NULL, "outer.text") == 0);

        json_value_free(root);
    }
    TEST(g_malloc_count == 0);
}

void test_object_dotset_apis(void) {
    g_malloc_count = 0;
    {
        JSON_Value *root = json_value_init_object();
        JSON_Object *object = json_value_get_object(root);
        JSON_Object *nested = NULL;
        char embedded[] = {'a', '\0', 'b'};
        const char *stored = NULL;

        TEST(object != NULL);

        /* Each wrapper creates missing ancestors, then replaces a value. */
        TEST(json_object_dotset_boolean(object, "flags.inner.enabled", 1) == JSONSuccess);
        TEST(json_object_dotget_boolean(object, "flags.inner.enabled") == 1);
        TEST(json_object_dotset_boolean(object, "flags.inner.enabled", 0) == JSONSuccess);
        TEST(json_object_dotget_boolean(object, "flags.inner.enabled") == 0);
        TEST(json_object_dotset_null(object, "nullable.inner.value") == JSONSuccess);
        TEST(json_value_get_type(json_object_dotget_value(object, "nullable.inner.value")) == JSONNull);
        TEST(json_object_dotset_null(object, "flags.inner.enabled") == JSONSuccess);
        TEST(json_value_get_type(json_object_dotget_value(object, "flags.inner.enabled")) == JSONNull);
        TEST(json_object_dotset_boolean(object, "nullable.inner.value", 1) == JSONSuccess);
        TEST(json_object_dotget_boolean(object, "nullable.inner.value") == 1);

        TEST(json_object_dotset_string_with_len(object, "strings.inner.value", "abcdef", 3) == JSONSuccess);
        TEST(STREQ(json_object_dotget_string(object, "strings.inner.value"), "abc"));
        TEST(json_object_dotget_string_len(object, "strings.inner.value") == 3);
        TEST(json_object_dotset_string_with_len(object, "strings.inner.value", embedded, sizeof(embedded)) == JSONSuccess);
        embedded[0] = 'z'; /* The setter must copy the caller's bytes. */
        stored = json_object_dotget_string(object, "strings.inner.value");
        TEST(json_object_dotget_string_len(object, "strings.inner.value") == 3);
        TEST(stored != NULL && json_object_dotget_string_len(object, "strings.inner.value") == 3 &&
            memcmp(stored, "a\0b", 3) == 0);
        TEST(json_object_dotset_string_with_len(object, "strings.inner.empty", "ignored", 0) == JSONSuccess);
        TEST(STREQ(json_object_dotget_string(object, "strings.inner.empty"), ""));
        TEST(json_object_dotget_string_len(object, "strings.inner.empty") == 0);
        TEST(json_object_dotset_string_with_len(object, "strings.inner.utf8", "\xc3\xa9", 2) == JSONSuccess);
        TEST(STREQ(json_object_dotget_string(object, "strings.inner.utf8"), "\xc3\xa9"));
        TEST(json_object_dotget_string_len(object, "strings.inner.utf8") == 2);

        /* Replacing an object must free its descendants without adding a key. */
        nested = json_object_dotget_object(object, "strings.inner");
        TEST(json_object_get_count(nested) == 3);
        TEST(json_object_dotset_string_with_len(object, "strings.inner", "x", 1) == JSONSuccess);
        TEST(STREQ(json_object_dotget_string(object, "strings.inner"), "x"));
        TEST(json_object_get_count(json_object_get_object(object, "strings")) == 1);

        /* No-dot paths also work; an empty name is a valid JSON object key. */
        TEST(json_object_dotset_boolean(object, "direct", 1) == JSONSuccess);
        TEST(json_object_get_boolean(object, "direct") == 1);
        TEST(json_object_dotset_null(object, "direct") == JSONSuccess);
        TEST(json_value_get_type(json_object_get_value(object, "direct")) == JSONNull);
        TEST(json_object_dotset_string_with_len(object, "", "x", 1) == JSONSuccess);
        TEST(STREQ(json_object_get_string(object, ""), "x"));
        TEST(json_object_get_count(object) == 5);
        json_value_free(root);
    }
    {
        const char *fixture = "{\"keep\": \"original\", \"blocked\": 7, \"nested\": {\"keep\": true}}";
        JSON_Value *root = json_parse_string(fixture);
        JSON_Value *expected = json_parse_string(fixture);
        JSON_Object *object = json_value_get_object(root);

        TEST(object != NULL && expected != NULL);
        /* DotSet rejects a non-object ancestor instead of replacing it. */
        TEST(json_object_dotset_boolean(object, "blocked.child", 1) == JSONFailure);
        TEST(json_value_equals(root, expected));
        TEST(json_object_dotset_null(object, "blocked.child") == JSONFailure);
        TEST(json_value_equals(root, expected));
        TEST(json_object_dotset_string_with_len(object, "blocked.child", "x", 1) == JSONFailure);
        TEST(json_value_equals(root, expected));

        TEST(json_object_dotset_boolean(NULL, "a.b", 1) == JSONFailure);
        TEST(json_object_dotset_null(NULL, "a.b") == JSONFailure);
        TEST(json_object_dotset_string_with_len(NULL, "a.b", "x", 1) == JSONFailure);
        TEST(json_object_dotset_boolean(object, NULL, 1) == JSONFailure);
        TEST(json_value_equals(root, expected));
        TEST(json_object_dotset_null(object, NULL) == JSONFailure);
        TEST(json_value_equals(root, expected));
        TEST(json_object_dotset_string_with_len(object, NULL, "x", 1) == JSONFailure);
        TEST(json_value_equals(root, expected));

        /* Invalid strings neither replace old values nor create ancestors. */
        TEST(json_object_dotset_string_with_len(object, "keep", NULL, 0) == JSONFailure);
        TEST(json_value_equals(root, expected));
        TEST(json_object_dotset_string_with_len(object, "nested.keep", "\xff", 1) == JSONFailure);
        TEST(json_value_equals(root, expected));
        TEST(json_object_dotset_string_with_len(object, "new.branch.value", "\xc3\xa9", 1) == JSONFailure);
        TEST(json_value_equals(root, expected));

        json_value_free(expected);
        json_value_free(root);
    }
    TEST(g_malloc_count == 0);
}

void test_array_apis(void) {
    g_malloc_count = 0;

/* ---- json_array_append_null / boolean / string_with_len ---- */
    {
        JSON_Value *root = json_value_init_array();
        JSON_Array *arr = json_value_get_array(root);
        const char embedded[] = {'a', '\0', 'b'};

        /* invalid partition: NULL array */
        TEST(json_array_append_null(NULL) == JSONFailure);
        TEST(json_array_append_boolean(NULL, 1) == JSONFailure);
        TEST(json_array_append_string_with_len(NULL, "abc", 3) == JSONFailure);

        /* boundary: append to empty array (count 0 -> 1) */
        TEST(json_array_get_count(arr) == 0);
        TEST(json_array_append_null(arr) == JSONSuccess);
        TEST(json_array_get_count(arr) == 1);
        TEST(json_value_get_type(json_array_get_value(arr, 0)) == JSONNull);

        TEST(json_array_append_boolean(arr, 1) == JSONSuccess);
        TEST(json_array_append_boolean(arr, 0) == JSONSuccess);
        TEST(json_array_get_boolean(arr, 1) == 1);
        TEST(json_array_get_boolean(arr, 2) == 0);

        /* string_with_len: len 0, normal, embedded '\0' */
        TEST(json_array_append_string_with_len(arr, "", 0) == JSONSuccess);
        TEST(json_array_append_string_with_len(arr, "hello world", 5) == JSONSuccess);
        TEST(json_array_append_string_with_len(arr, embedded, 3) == JSONSuccess);
        TEST(json_array_get_string_len(arr, 3) == 0);
        TEST(STREQ(json_array_get_string(arr, 4), "hello"));
        TEST(json_array_get_string_len(arr, 4) == 5);
        TEST(json_array_get_string_len(arr, 5) == 3);
        TEST(json_array_get_string(arr, 5) != NULL && json_array_get_string_len(arr, 5) == 3 &&
            memcmp(json_array_get_string(arr, 5), embedded, 3) == 0);

        /* invalid partition: NULL string, invalid UTF-8 -> array unchanged */
        TEST(json_array_append_string_with_len(arr, NULL, 3) == JSONFailure);
        TEST(json_array_append_string_with_len(arr, "\xff\xfe", 2) == JSONFailure);
        TEST(json_array_get_count(arr) == 6);

        json_value_free(root);
    }

    /* ---- json_array_replace_null / boolean / number / string_with_len ---- */
    {
        JSON_Value *root = json_parse_string("[1, 2, 3]");
        JSON_Array *arr = json_value_get_array(root);
        JSON_Value *empty_root = json_value_init_array();
        JSON_Array *empty = json_value_get_array(empty_root);

        /* boundary: ix = 0 (first) and ix = count-1 (last) -> success */
        TEST(json_array_replace_null(arr, 0) == JSONSuccess);
        TEST(json_value_get_type(json_array_get_value(arr, 0)) == JSONNull);
        TEST(json_array_replace_boolean(arr, 2, 1) == JSONSuccess);
        TEST(json_array_get_boolean(arr, 2) == 1);
        TEST(json_array_replace_number(arr, 1, 42.5) == JSONSuccess);
        TEST(DBL_EQ(json_array_get_number(arr, 1), 42.5));
        TEST(json_array_replace_string_with_len(arr, 1, "abcdef", 3) == JSONSuccess);
        TEST(STREQ(json_array_get_string(arr, 1), "abc"));
        TEST(json_array_get_string_len(arr, 1) == 3);

        /* boundary: ix = count and ix = SIZE_MAX -> failure */
        TEST(json_array_replace_null(arr, 3) == JSONFailure);
        TEST(json_array_replace_boolean(arr, 3, 0) == JSONFailure);
        TEST(json_array_replace_number(arr, 3, 1.0) == JSONFailure);
        TEST(json_array_replace_string_with_len(arr, 3, "x", 1) == JSONFailure);
        TEST(json_array_replace_number(arr, (size_t)-1, 1.0) == JSONFailure);
        TEST(json_array_get_count(arr) == 3);

        /* invalid partition: NULL array, empty array, bad string */
        TEST(json_array_replace_null(NULL, 0) == JSONFailure);
        TEST(json_array_replace_boolean(NULL, 0, 1) == JSONFailure);
        TEST(json_array_replace_number(NULL, 0, 1.0) == JSONFailure);
        TEST(json_array_replace_null(empty, 0) == JSONFailure);
        TEST(json_array_replace_string_with_len(arr, 0, NULL, 1) == JSONFailure);
        TEST(json_array_replace_string_with_len(arr, 0, "\xff", 1) == JSONFailure);
        TEST(json_value_get_type(json_array_get_value(arr, 0)) == JSONNull);

        json_value_free(empty_root);
        json_value_free(root);
    }

        /* ---- json_array_get_boolean / array / object / string_len ---- */
    {
        JSON_Value *root = json_parse_string("[true, [1], {\"k\": 1}, \"str\", 5]");
        JSON_Array *arr = json_value_get_array(root);

        /* valid partition: matching type */
        TEST(json_array_get_boolean(arr, 0) == 1);
        TEST(json_array_get_count(json_array_get_array(arr, 1)) == 1);
        TEST(DBL_EQ(json_object_get_number(json_array_get_object(arr, 2), "k"), 1.0));
        TEST(json_array_get_string_len(arr, 3) == 3);

        /* invalid partition: type mismatch */
        TEST(json_array_get_boolean(arr, 4) == -1);
        TEST(json_array_get_array(arr, 0) == NULL);
        TEST(json_array_get_object(arr, 1) == NULL);
        TEST(json_array_get_string_len(arr, 4) == 0);

        /* boundary: index = count, and NULL array */
        TEST(json_array_get_boolean(arr, 5) == -1);
        TEST(json_array_get_array(arr, 5) == NULL);
        TEST(json_array_get_object(arr, 5) == NULL);
        TEST(json_array_get_string_len(arr, 5) == 0);
        TEST(json_array_get_boolean(NULL, 0) == -1);
        TEST(json_array_get_array(NULL, 0) == NULL);

        json_value_free(root);
    }

       /* ---- json_array_clear ---- */
    {
        JSON_Value *root = json_parse_string("[1, \"a\", [2, 3], {\"k\": [4]}]");
        JSON_Array *arr = json_value_get_array(root);
        JSON_Value *empty_root = json_value_init_array();

        TEST(json_array_clear(NULL) == JSONFailure);
        TEST(json_array_clear(json_value_get_array(empty_root)) == JSONSuccess);
        TEST(json_array_get_count(json_value_get_array(empty_root)) == 0);

        /* nested values must be freed (checked by g_malloc_count below) */
        TEST(json_array_clear(arr) == JSONSuccess);
        TEST(json_array_get_count(arr) == 0);
        TEST(json_array_get_value(arr, 0) == NULL);

        /* array is still usable after clear */
        TEST(json_array_append_number(arr, 7) == JSONSuccess);
        TEST(json_array_get_count(arr) == 1);

        json_value_free(empty_root);
        json_value_free(root);
    }

    /* no memory leaks in any of the above */
    TEST(g_malloc_count == 0);
}

void test_serialize_string_escapes(void) {
    g_malloc_count = 0;

    /* ---- all control characters 0x00-0x1f (must be escaped) ---- */
    {
        char input[32];
        char expected[256];
        char *pos = expected;
        char *serialized = NULL;
        JSON_Value *val = NULL;
        JSON_Value *parsed = NULL;
        int i;

        for (i = 0; i < 32; i++) {
            input[i] = (char)i;
        }
        *pos++ = '\"';
        for (i = 0; i < 32; i++) {
            switch (i) {
                case '\b': strcpy(pos, "\\b"); break;
                case '\t': strcpy(pos, "\\t"); break;
                case '\n': strcpy(pos, "\\n"); break;
                case '\f': strcpy(pos, "\\f"); break;
                case '\r': strcpy(pos, "\\r"); break;
                default:   sprintf(pos, "\\u%04x", i); break;
            }
            pos += strlen(pos);
        }
        strcpy(pos, "\"");

        val = json_value_init_string_with_len(input, 32);
        TEST(val != NULL);
        serialized = json_serialize_to_string(val);
        TEST(serialized != NULL && strcmp(serialized, expected) == 0);
        TEST(json_serialization_size(val) == strlen(expected) + 1);

        /* round trip: parse(serialize(x)) == x */
        parsed = json_parse_string(serialized);
        TEST(parsed != NULL);
        TEST(json_value_get_string_len(parsed) == 32);
        TEST(json_value_get_string(parsed) != NULL && json_value_get_string_len(parsed) == 32 &&
            memcmp(json_value_get_string(parsed), input, 32) == 0);
        TEST(json_value_equals(val, parsed));

        json_free_serialized_string(serialized);
        json_value_free(parsed);
        json_value_free(val);
    }

    /* ---- boundary: 0x1f (last escaped) vs 0x20 (first printable) ---- */
    {
        char *serialized = NULL;
        JSON_Value *val = json_value_init_string_with_len("\x1f\x20", 2);
        serialized = json_serialize_to_string(val);
        TEST(STREQ(serialized, "\"\\u001f \""));
        json_free_serialized_string(serialized);
        json_value_free(val);
    }

    /* ---- boundary: 0x7f (DEL) is not escaped by JSON ---- */
    {
        char *serialized = NULL;
        JSON_Value *val = json_value_init_string("a\x7f" "b");
        serialized = json_serialize_to_string(val);
        TEST(STREQ(serialized, "\"a\x7f" "b\""));
        json_free_serialized_string(serialized);
        json_value_free(val);
    }

    /* ---- control characters inside an object, pretty serialization ---- */
    {
        char *serialized = NULL;
        JSON_Value *root = json_value_init_object();
        JSON_Object *obj = json_value_get_object(root);
        TEST(json_object_set_string(obj, "k\x01", "v\x1e") == JSONSuccess);
        serialized = json_serialize_to_string_pretty(root);
        TEST(STREQ(serialized, "{\n    \"k\\u0001\": \"v\\u001e\"\n}"));
        json_free_serialized_string(serialized);
        json_value_free(root);
    }

    /* ---- serialization into a buffer that is too small ---- */
    {
        char small_buf[4];
        JSON_Value *val = json_value_init_string("\x01\x02");
        /* needs 15 bytes: "\u0001\u0002" + '\0' */
        TEST(json_serialize_to_buffer(val, small_buf, sizeof(small_buf)) == JSONFailure);
        json_value_free(val);
    }

    TEST(g_malloc_count == 0);
}
