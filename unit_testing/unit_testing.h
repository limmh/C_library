#ifndef SAFER_C_LIBRARY_UNIT_TESTING_H
#define SAFER_C_LIBRARY_UNIT_TESTING_H

#include "Boolean_type.h"
#include "macro_concatenate.h"
#include "macro_stringify.h"
#include "sizeof_array.h"

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Overall test data */
typedef struct testing_library_data_type
{
	size_t number_of_false_assertions;
	size_t number_of_true_assertions;
	bool should_print_true_assertions;
} testing_library_data_type;

/** @brief Individual test case data */
typedef struct testing_library_test_type
{
	void(*func_ptr)(void);
	const char *id;
	const char *name_or_description;
	size_t run_count;
	size_t sequence_number;
	size_t number_of_false_assertions;
	size_t number_of_true_assertions;
} testing_library_test_type;

/** @brief Test result */
typedef enum testing_library_test_result_type
{
	test_result_test_passes = 0,
	test_result_test_fails = 1,
	test_result_test_has_no_assertion = 2
} testing_library_test_result_type;

/** @brief Test statistics */
typedef struct testing_library_test_statistics_type {
	size_t number_of_duplicate_tests;
	size_t number_of_failed_tests;
	size_t number_of_passed_tests;
	size_t number_of_tests_without_assertion;
	size_t number_of_false_assertions;
	size_t number_of_true_assertions;
} testing_library_test_statistics_type;

/**
 * @brief Sets the file pointer
 * @param [in] pfile File pointer
 */
void testing_library_set_file(FILE *pfile);

/**
 * @brief Gets the file pointer
 * @return FILE * file pointer
 */
FILE *testing_library_get_file(void);

/**
 * @brief Sets the text for passed status
 * @param [in] text Null-terminated string
 */
void testing_library_set_test_status_passed_text(const char *text);

/**
 * @brief Sets the text for failed status
 * @param [in] text Null-terminated string
 */
void testing_library_set_test_status_failed_text(const char *text);

/**
 * @brief Sets the text for no-assertion warning status
 * @param [in] text Null-terminated string
 */
void testing_library_set_test_without_assertion_warning_text(const char *text);

/**
 * @brief Asserts a condition and prints a message if the condition is false
 * @param [in] line_number The line at which the condition is defined
 * @param [in] condition Condition to check (true or false)
 * @param [in] message Null-terminated message string to be displayed when condition is false
 * @param [in, out] pdata A pointer to test data
 */
void testing_library_assert(int line_number, bool condition, const char *message, testing_library_data_type *pdata);

/**
 * @brief Runs a test
 * @param [in] sequence_number Sequence number of test
 * @param [in, out] ptest A pointer to test
 * @param [in, out] pdata A pointer to test data
 */
void testing_library_run_test(size_t sequence_number, testing_library_test_type *ptest, testing_library_data_type *pdata);

/**
 * @brief Runs tests
 * @param [in, out] ptests A pointer to tests (tests: array of pointers to tests)
 * @param [in] number_of_tests Number of tests to run
 * @param [in, out] pdata A pointer to test data
 */
void testing_library_run_tests(testing_library_test_type * const *ptests, size_t number_of_tests, testing_library_data_type *pdata);

/**
 * @brief Evaluates test result
 * @param [in] ptest A pointer to test
 * @return testing_library_test_result_type Test result
 */
testing_library_test_result_type testing_library_evaluate_test_result(const testing_library_test_type *ptest);

/**
 * @brief Determines test statistics
 * @param [in] ptests A pointer to tests
 * @param [in] number_of_tests Number of tests
 * @return testing_library_test_statistics_type Test statistics
 */
testing_library_test_statistics_type testing_library_determine_test_statistics(const testing_library_test_type * const *ptests, size_t number_of_tests);

/**
 * @brief Prints test statistics
 * @param [in] pstat A pointer to test statistics instance
 */
void testing_library_print_test_statistics(const testing_library_test_statistics_type *pstat);

/**
 * @brief Prints the file name
 * @param [in] file_name Null-terminate file name or file path
 */
void testing_library_print_file_name(const char *file_name);

/**
 * @brief Prints the values of two signed integers
 * @param [in] LHS Integer on the left side of a comparison
 * @param [in] RHS Integer on the right side of a comparison
 */
void testing_library_print_LHS_and_RHS_as_signed_integers(int LHS, int RHS);

/**
 * @brief Prints the values of two unsigned integers
 * @param [in] LHS Integer on the left side of a comparison
 * @param [in] RHS Integer on the right side of a comparison
 */
void testing_library_print_LHS_and_RHS_as_unsigned_integers(unsigned int LHS, unsigned int RHS);

/**
 * @brief Prints the values of two signed long integers
 * @param [in] LHS Integer on the left side of a comparison
 * @param [in] RHS Integer on the right side of a comparison
 */
void testing_library_print_LHS_and_RHS_as_signed_long_integers(long LHS, long RHS);

/**
 * @brief Prints the values of two unsigned long integers
 * @param [in] LHS Integer on the left side of a comparison
 * @param [in] RHS Integer on the right side of a comparison
 */
void testing_library_print_LHS_and_RHS_as_unsigned_long_integers(unsigned long LHS, unsigned long RHS);

/**
 * @brief Prints the values of two strings
 * @param [in] LHS Null-terminated string on the left side of a comparison
 * @param [in] RHS Null-terminated string on the right side of a comparison
 */
void testing_library_print_LHS_and_RHS_as_strings(const char *LHS, const char *RHS);

/**
 * @brief Compares whether two strings are equal or identical
 * @param [in] LHS Null-terminated string on the left side of a comparison
 * @param [in] RHS Null-terminated string on the right side of a comparison
 * @return bool true if both strings are the same, otherwise false
 */
bool testing_library_strings_are_equal(const char *LHS, const char *RHS);

/**
 * @brief Compares whether two strings are not equal
 * @param [in] LHS Null-terminated string on the left side of a comparison
 * @param [in] RHS Null-terminated string on the right side of a comparison
 * @return bool true if both strings are not the same, otherwise false
 */
bool testing_library_strings_are_not_equal(const char *LHS, const char *RHS);

#ifndef UNIT_TESTING_LIBRARY_BUILD_LIBRARY

#include "static_assert.h"
#include "fixed_width_integer_types.h"
#include "inline_or_static.h"
#include <limits.h>

static testing_library_data_type testing_library_data = {
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
	.number_of_false_assertions = 0U,
	.number_of_true_assertions = 0U,
	.should_print_true_assertions = false
#else
	0U, 0U, false
#endif
};

/* Use these macros instead of the functions above */
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#define TEST(test, test_name_or_description) \
	static void test##_function(void); \
	static testing_library_test_type test##_data = { \
		.func_ptr = &test##_function, \
		.id = #test, \
		.name_or_description = (test_name_or_description != NULL) ? (test_name_or_description ) : "", \
		.run_count = 0U, \
		.sequence_number = 0U, \
		.number_of_false_assertions = 0U, \
		.number_of_true_assertions = 0U \
	}; \
	static testing_library_test_type * const test = &test##_data; \
	void test##_function(void)
#else
#define TEST(test, test_name_or_description) \
	static void test##_function(void); \
	static testing_library_test_type test##_data = { \
		&test##_function, \
		#test, \
		(test_name_or_description != NULL) ? (test_name_or_description) : "",\
		0U, 0U, 0U, 0U}; \
	static testing_library_test_type * const test = &test##_data; \
	void test##_function(void)
#endif

#define TEST_FUNCTION(test)                   (*((test)->func_ptr))
#define TEST_ID(test)                         (const char * const) ((test)->id)
#define TEST_NAME_OR_DESCRIPTION(test)        (const char * const) ((test)->name_or_description)
#define TEST_NUMBER_OF_FALSE_ASSERTIONS(test) (const size_t) ((test)->number_of_false_assertions)
#define TEST_NUMBER_OF_TRUE_ASSERTIONS(test)  (const size_t) ((test)->number_of_true_assertions)

#define ASSERT(condition) testing_library_assert(__LINE__, condition, SAFER_C_LIBRARY_STRINGIFY(condition), &testing_library_data)

#define TOTAL_NUMBER_OF_FALSE_ASSERTIONS (testing_library_data.number_of_false_assertions)
#define TOTAL_NUMBER_OF_TRUE_ASSERTIONS (testing_library_data.number_of_true_assertions)

/* Error codes: 0 - test success, other values: test failure */
#define TEST_RESULT_ERROR_CODE \
	((TOTAL_NUMBER_OF_FALSE_ASSERTIONS != 0) ? ((int) TOTAL_NUMBER_OF_FALSE_ASSERTIONS) : ((TOTAL_NUMBER_OF_TRUE_ASSERTIONS < 1) ? -1 : 0))

#define COMPARE_USING_OPERATOR(DATA_TYPE, LHS, OPERATOR, RHS, PRINT_FUNCTION) \
	do { \
		DATA_TYPE const SAFER_C_LIBRARY_CONCATENATE(unit_testing_lhs_var_, __LINE__) = (DATA_TYPE) (LHS); \
		DATA_TYPE const SAFER_C_LIBRARY_CONCATENATE(unit_testing_rhs_var_, __LINE__) = (DATA_TYPE) (RHS); \
		const bool SAFER_C_LIBRARY_CONCATENATE(unit_testing_result_, __LINE__) = \
			(SAFER_C_LIBRARY_CONCATENATE(unit_testing_lhs_var_, __LINE__) OPERATOR \
			SAFER_C_LIBRARY_CONCATENATE(unit_testing_rhs_var_, __LINE__)); \
		testing_library_assert(__LINE__, SAFER_C_LIBRARY_CONCATENATE(unit_testing_result_, __LINE__), \
			SAFER_C_LIBRARY_STRINGIFY(LHS OPERATOR RHS), &testing_library_data); \
		if (!SAFER_C_LIBRARY_CONCATENATE(unit_testing_result_, __LINE__)) { \
			(void) PRINT_FUNCTION(SAFER_C_LIBRARY_CONCATENATE(unit_testing_lhs_var_, __LINE__), SAFER_C_LIBRARY_CONCATENATE(unit_testing_rhs_var_, __LINE__)); \
		} \
	} while (false)

#define COMPARE_USING_FUNCTION(DATA_TYPE, COMPARISON_FUNCTION, LHS, RHS, PRINT_FUNCTION) \
	do { \
		DATA_TYPE const SAFER_C_LIBRARY_CONCATENATE(unit_testing_lhs_var_, __LINE__) = (DATA_TYPE) (LHS); \
		DATA_TYPE const SAFER_C_LIBRARY_CONCATENATE(unit_testing_rhs_var_, __LINE__) = (DATA_TYPE) (RHS); \
		const bool SAFER_C_LIBRARY_CONCATENATE(unit_testing_result_, __LINE__) = (bool) COMPARISON_FUNCTION(SAFER_C_LIBRARY_CONCATENATE(unit_testing_lhs_var_, __LINE__), SAFER_C_LIBRARY_CONCATENATE(unit_testing_rhs_var_, __LINE__)); \
		testing_library_assert(__LINE__, SAFER_C_LIBRARY_CONCATENATE(unit_testing_result_, __LINE__), SAFER_C_LIBRARY_STRINGIFY(COMPARISON_FUNCTION(LHS, RHS)), &testing_library_data); \
		if (!SAFER_C_LIBRARY_CONCATENATE(unit_testing_result_, __LINE__)) { \
			(void) PRINT_FUNCTION(SAFER_C_LIBRARY_CONCATENATE(unit_testing_lhs_var_, __LINE__), SAFER_C_LIBRARY_CONCATENATE(unit_testing_rhs_var_, __LINE__)); \
		} \
	} while (false)

#define SET_OUTPUT_FILE(FILE_POINTER) testing_library_set_file(FILE_POINTER)

#define SET_TEST_SUCCESS_STATUS_TEXT(TEXT) testing_library_set_test_status_passed_text(TEXT)
#define SET_TEST_FAILURE_STATUS_TEXT(TEXT) testing_library_set_test_status_failed_text(TEXT)
#define SET_NO_ASSERTION_WARNING_TEXT(TEXT) testing_library_set_test_without_assertion_warning_text(TEXT)

#define SHOULD_PRINT_TRUE_ASSERTIONS() testing_library_data.should_print_true_assertions = true
#define SHOULD_NOT_PRINT_TRUE_ASSERTIONS() testing_library_data.should_print_true_assertions = false

#define DEFINE_LIST_OF_TESTS(TEST_LIST) testing_library_test_type * const TEST_LIST[] = 

#define RUN_TEST(test) testing_library_run_test(0U, test, &testing_library_data)
#define RUN_TESTS(list_of_tests) testing_library_run_tests(&list_of_tests[0], SIZEOF_ARRAY(list_of_tests), &testing_library_data)

#define PRINT_FILE_NAME() testing_library_print_file_name(__FILE__)

#define PRINT_TEST_STATISTICS(list_of_tests) \
	do { \
		const testing_library_test_statistics_type SAFER_C_LIBRARY_CONCATENATE(unit_testing_stats_, __LINE__) = \
			testing_library_determine_test_statistics( \
			(const testing_library_test_type * const *)&list_of_tests[0], SIZEOF_ARRAY(list_of_tests)); \
		testing_library_print_test_statistics(&SAFER_C_LIBRARY_CONCATENATE(unit_testing_stats_, __LINE__)); \
	} while (false)

/* for comparison of signed integers */
#define COMPARE_INT(LHS, OPERATOR, RHS) \
	COMPARE_USING_OPERATOR(int, LHS, OPERATOR, RHS, testing_library_print_LHS_and_RHS_as_signed_integers)
#define ASSERT_INT_EQUAL(LHS, RHS)            COMPARE_INT(LHS, ==, RHS)
#define ASSERT_INT_NOT_EQUAL(LHS, RHS)        COMPARE_INT(LHS, !=, RHS)
#define ASSERT_INT_GREATER(LHS, RHS)          COMPARE_INT(LHS, >, RHS)
#define ASSERT_INT_GREATER_OR_EQUAL(LHS, RHS) COMPARE_INT(LHS, >=, RHS)
#define ASSERT_INT_LESS(LHS, RHS)             COMPARE_INT(LHS, <, RHS)
#define ASSERT_INT_LESS_OR_EQUAL(LHS, RHS)    COMPARE_INT(LHS, <=, RHS)

/* for comparison of unsigned integers */
#define COMPARE_UINT(LHS, OPERATOR, RHS) \
	COMPARE_USING_OPERATOR(unsigned int, LHS, OPERATOR, RHS, testing_library_print_LHS_and_RHS_as_unsigned_integers)
#define ASSERT_UINT_EQUAL(LHS, RHS)            COMPARE_UINT(LHS, ==, RHS)
#define ASSERT_UINT_NOT_EQUAL(LHS, RHS)        COMPARE_UINT(LHS, !=, RHS)
#define ASSERT_UINT_GREATER(LHS, RHS)          COMPARE_UINT(LHS, >, RHS)
#define ASSERT_UINT_GREATER_OR_EQUAL(LHS, RHS) COMPARE_UINT(LHS, >=, RHS)
#define ASSERT_UINT_LESS(LHS, RHS)             COMPARE_UINT(LHS, <, RHS)
#define ASSERT_UINT_LESS_OR_EQUAL(LHS, RHS)    COMPARE_UINT(LHS, <=, RHS)

/* for comparison of signed long integers */
#define COMPARE_LONG(LHS, OPERATOR, RHS) \
	COMPARE_USING_OPERATOR(long, LHS, OPERATOR, RHS, testing_library_print_LHS_and_RHS_as_signed_long_integers)
#define ASSERT_LONG_EQUAL(LHS, RHS)            COMPARE_LONG(LHS, ==, RHS)
#define ASSERT_LONG_NOT_EQUAL(LHS, RHS)        COMPARE_LONG(LHS, !=, RHS)
#define ASSERT_LONG_GREATER(LHS, RHS)          COMPARE_LONG(LHS, >, RHS)
#define ASSERT_LONG_GREATER_OR_EQUAL(LHS, RHS) COMPARE_LONG(LHS, >=, RHS)
#define ASSERT_LONG_LESS(LHS, RHS)             COMPARE_LONG(LHS, <, RHS)
#define ASSERT_LONG_LESS_OR_EQUAL(LHS, RHS)    COMPARE_LONG(LHS, <=, RHS)

/* for comparison of unsigned long integers */
#define COMPARE_ULONG(LHS, OPERATOR, RHS) \
	COMPARE_USING_OPERATOR(unsigned long, LHS, OPERATOR, RHS, testing_library_print_LHS_and_RHS_as_unsigned_long_integers)
#define ASSERT_ULONG_EQUAL(LHS, RHS)            COMPARE_ULONG(LHS, ==, RHS)
#define ASSERT_ULONG_NOT_EQUAL(LHS, RHS)        COMPARE_ULONG(LHS, !=, RHS)
#define ASSERT_ULONG_GREATER(LHS, RHS)          COMPARE_ULONG(LHS, >, RHS)
#define ASSERT_ULONG_GREATER_OR_EQUAL(LHS, RHS) COMPARE_ULONG(LHS, >=, RHS)
#define ASSERT_ULONG_LESS(LHS, RHS)             COMPARE_ULONG(LHS, <, RHS)
#define ASSERT_ULONG_LESS_OR_EQUAL(LHS, RHS)    COMPARE_ULONG(LHS, <=, RHS)

/* for comparison of default integers */
#define ASSERT_EQUAL(LHS, RHS)            ASSERT_INT_EQUAL(LHS, RHS)
#define ASSERT_NOT_EQUAL(LHS, RHS)        ASSERT_INT_NOT_EQUAL(LHS, RHS)
#define ASSERT_GREATER(LHS, RHS)          ASSERT_INT_GREATER(LHS, RHS)
#define ASSERT_GREATER_OR_EQUAL(LHS, RHS) ASSERT_INT_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_LESS(LHS, RHS)             ASSERT_INT_LESS(LHS, RHS)
#define ASSERT_LESS_OR_EQUAL(LHS, RHS)    ASSERT_INT_LESS_OR_EQUAL(LHS, RHS)

/* for comparison of long long integers */
#if defined(LLONG_MAX) && defined(LLONG_MIN)
INLINE_OR_STATIC void testing_library_print_LHS_and_RHS_as_signed_long_long_integers(long long lhs, long long rhs)
{
	FILE *fp = testing_library_get_file();
	fprintf(fp, "LHS == %lld, RHS == %lld\n", lhs, rhs);
}
#define COMPARE_LLONG(LHS, OPERATOR, RHS) \
	COMPARE_USING_OPERATOR(long long, LHS, OPERATOR, RHS, testing_library_print_LHS_and_RHS_as_signed_long_long_integers)
#define ASSERT_LLONG_EQUAL(LHS, RHS)            COMPARE_LLONG(LHS, ==, RHS)
#define ASSERT_LLONG_NOT_EQUAL(LHS, RHS)        COMPARE_LLONG(LHS, !=, RHS)
#define ASSERT_LLONG_GREATER(LHS, RHS)          COMPARE_LLONG(LHS, >, RHS)
#define ASSERT_LLONG_GREATER_OR_EQUAL(LHS, RHS) COMPARE_LLONG(LHS, >=, RHS)
#define ASSERT_LLONG_LESS(LHS, RHS)             COMPARE_LLONG(LHS, <, RHS)
#define ASSERT_LLONG_LESS_OR_EQUAL(LHS, RHS)    COMPARE_LLONG(LHS, <=, RHS)
#else
#pragma message("unit_testing: long long type is not supported.")
#endif /* LLONG_MAX and LLONG_MIN */

/* for comparison of unsigned long long integers */
#if defined(ULLONG_MAX)
INLINE_OR_STATIC void testing_library_print_LHS_and_RHS_as_unsigned_long_long_integers(unsigned long long lhs, unsigned long long rhs)
{
	FILE *fp = testing_library_get_file();
	fprintf(fp, "LHS == %llu, RHS == %llu\n", lhs, rhs);
}
#define COMPARE_ULLONG(LHS, OPERATOR, RHS) \
	COMPARE_USING_OPERATOR(unsigned long long, LHS, OPERATOR, RHS, testing_library_print_LHS_and_RHS_as_unsigned_long_long_integers)
#define ASSERT_ULLONG_EQUAL(LHS, RHS)            COMPARE_ULLONG(LHS, ==, RHS)
#define ASSERT_ULLONG_NOT_EQUAL(LHS, RHS)        COMPARE_ULLONG(LHS, !=, RHS)
#define ASSERT_ULLONG_GREATER(LHS, RHS)          COMPARE_ULLONG(LHS, >, RHS)
#define ASSERT_ULLONG_GREATER_OR_EQUAL(LHS, RHS) COMPARE_ULLONG(LHS, >=, RHS)
#define ASSERT_ULLONG_LESS(LHS, RHS)             COMPARE_ULLONG(LHS, <, RHS)
#define ASSERT_ULLONG_LESS_OR_EQUAL(LHS, RHS)    COMPARE_ULLONG(LHS, <=, RHS)
#else
#pragma message("unit_testing: unsigned long long type is not supported.")
#endif /* ULLONG_MAX */

#if (INT_MIN < INT8_MIN) && (INT_MAX > INT8_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(int) > sizeof(int8_t), "The size of int shall be larger than the size of int8_t.");
#define ASSERT_INT8_EQUAL(LHS, RHS)            ASSERT_INT_EQUAL(LHS, RHS)
#define ASSERT_INT8_NOT_EQUAL(LHS, RHS)        ASSERT_INT_NOT_EQUAL(LHS, RHS)
#define ASSERT_INT8_GREATER(LHS, RHS)          ASSERT_INT_GREATER(LHS, RHS)
#define ASSERT_INT8_GREATER_OR_EQUAL(LHS, RHS) ASSERT_INT_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_INT8_LESS(LHS, RHS)             ASSERT_INT_LESS(LHS, RHS)
#define ASSERT_INT8_LESS_OR_EQUAL(LHS, RHS)    ASSERT_INT_LESS_OR_EQUAL(LHS, RHS)
#else
#pragma message("unit_testing: Test assertions are not supported for int8_t.")
#endif

#if (UINT_MAX > UINT8_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(unsigned int) > sizeof(uint8_t), "The size of unsigned int shall be larger the size of uint8_t.");
#define ASSERT_UINT8_EQUAL(LHS, RHS)            ASSERT_UINT_EQUAL(LHS, RHS)
#define ASSERT_UINT8_NOT_EQUAL(LHS, RHS)        ASSERT_UINT_NOT_EQUAL(LHS, RHS)
#define ASSERT_UINT8_GREATER(LHS, RHS)          ASSERT_UINT_GREATER(LHS, RHS)
#define ASSERT_UINT8_GREATER_OR_EQUAL(LHS, RHS) ASSERT_UINT_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_UINT8_LESS(LHS, RHS)             ASSERT_UINT_LESS(LHS, RHS)
#define ASSERT_UINT8_LESS_OR_EQUAL(LHS, RHS)    ASSERT_UINT_LESS_OR_EQUAL(LHS, RHS)
#else
#pragma message("unit_testing: Test assertions are not supported for uint8_t.")
#endif

#if (INT_MIN <= INT16_MIN) && (INT_MAX >= INT16_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(int) >= sizeof(int16_t), "The size of int shall be at least the size of int16_t.");
#define ASSERT_INT16_EQUAL(LHS, RHS)            ASSERT_INT_EQUAL(LHS, RHS)
#define ASSERT_INT16_NOT_EQUAL(LHS, RHS)        ASSERT_INT_NOT_EQUAL(LHS, RHS)
#define ASSERT_INT16_GREATER(LHS, RHS)          ASSERT_INT_GREATER(LHS, RHS)
#define ASSERT_INT16_GREATER_OR_EQUAL(LHS, RHS) ASSERT_INT_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_INT16_LESS(LHS, RHS)             ASSERT_INT_LESS(LHS, RHS)
#define ASSERT_INT16_LESS_OR_EQUAL(LHS, RHS)    ASSERT_INT_LESS_OR_EQUAL(LHS, RHS)
#else
#pragma message("unit_testing: Test assertions are not supported for int16_t.")
#endif

#if (UINT_MAX >= UINT16_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(unsigned int) >= sizeof(uint16_t), "The size of unsigned int shall be at least the size of uint16_t.");
#define ASSERT_UINT16_EQUAL(LHS, RHS)            ASSERT_UINT_EQUAL(LHS, RHS)
#define ASSERT_UINT16_NOT_EQUAL(LHS, RHS)        ASSERT_UINT_NOT_EQUAL(LHS, RHS)
#define ASSERT_UINT16_GREATER(LHS, RHS)          ASSERT_UINT_GREATER(LHS, RHS)
#define ASSERT_UINT16_GREATER_OR_EQUAL(LHS, RHS) ASSERT_UINT_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_UINT16_LESS(LHS, RHS)             ASSERT_UINT_LESS(LHS, RHS)
#define ASSERT_UINT16_LESS_OR_EQUAL(LHS, RHS)    ASSERT_UINT_LESS_OR_EQUAL(LHS, RHS)
#else 
#pragma message("unit_testing: Test assertions are not supported for uint16_t.")
#endif

#if (INT_MIN <= INT32_MIN) && (INT_MAX >= INT32_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(int) >= sizeof(int32_t), "The size of int shall be at least the size of int32_t.");
#define ASSERT_INT32_EQUAL(LHS, RHS)            ASSERT_INT_EQUAL(LHS, RHS)
#define ASSERT_INT32_NOT_EQUAL(LHS, RHS)        ASSERT_INT_NOT_EQUAL(LHS, RHS)
#define ASSERT_INT32_GREATER(LHS, RHS)          ASSERT_INT_GREATER(LHS, RHS)
#define ASSERT_INT32_GREATER_OR_EQUAL(LHS, RHS) ASSERT_INT_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_INT32_LESS(LHS, RHS)             ASSERT_INT_LESS(LHS, RHS)
#define ASSERT_INT32_LESS_OR_EQUAL(LHS, RHS)    ASSERT_INT_LESS_OR_EQUAL(LHS, RHS)
#elif (LONG_MIN <= INT32_MIN) && (LONG_MAX >= INT32_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(long) >= sizeof(int32_t), "The size of long int shall be at least the size of int32_t.");
#define ASSERT_INT32_EQUAL(LHS, RHS)            ASSERT_LONG_EQUAL(LHS, RHS)
#define ASSERT_INT32_NOT_EQUAL(LHS, RHS)        ASSERT_LONG_NOT_EQUAL(LHS, RHS)
#define ASSERT_INT32_GREATER(LHS, RHS)          ASSERT_LONG_GREATER(LHS, RHS)
#define ASSERT_INT32_GREATER_OR_EQUAL(LHS, RHS) ASSERT_LONG_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_INT32_LESS(LHS, RHS)             ASSERT_LONG_LESS(LHS, RHS)
#define ASSERT_INT32_LESS_OR_EQUAL(LHS, RHS)    ASSERT_LONG_LESS_OR_EQUAL(LHS, RHS)
#else
#pragma message("unit_testing: Test assertions are not supported for int32_t.")
#endif

#if (UINT_MAX >= UINT32_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(unsigned int) >= sizeof(uint32_t), "The size of unsigned int shall be at least the size of uint32_t.");
#define ASSERT_UINT32_EQUAL(LHS, RHS)            ASSERT_UINT_EQUAL(LHS, RHS)
#define ASSERT_UINT32_NOT_EQUAL(LHS, RHS)        ASSERT_UINT_NOT_EQUAL(LHS, RHS)
#define ASSERT_UINT32_GREATER(LHS, RHS)          ASSERT_UINT_GREATER(LHS, RHS)
#define ASSERT_UINT32_GREATER_OR_EQUAL(LHS, RHS) ASSERT_UINT_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_UINT32_LESS(LHS, RHS)             ASSERT_UINT_LESS(LHS, RHS)
#define ASSERT_UINT32_LESS_OR_EQUAL(LHS, RHS)    ASSERT_UINT_LESS_OR_EQUAL(LHS, RHS)
#elif (ULONG_MAX >= UINT32_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(unsigned long) >= sizeof(uint32_t), "The size of unsigned long int shall be at least the size of uint32_t.");
#define ASSERT_UINT32_EQUAL(LHS, RHS)            ASSERT_ULONG_EQUAL(LHS, RHS)
#define ASSERT_UINT32_NOT_EQUAL(LHS, RHS)        ASSERT_ULONG_NOT_EQUAL(LHS, RHS)
#define ASSERT_UINT32_GREATER(LHS, RHS)          ASSERT_ULONG_GREATER(LHS, RHS)
#define ASSERT_UINT32_GREATER_OR_EQUAL(LHS, RHS) ASSERT_ULONG_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_UINT32_LESS(LHS, RHS)             ASSERT_ULONG_LESS(LHS, RHS)
#define ASSERT_UINT32_LESS_OR_EQUAL(LHS, RHS)    ASSERT_ULONG_LESS_OR_EQUAL(LHS, RHS)
#else
#pragma message("unit_testing: Test assertions are not supported for uint32_t.")
#endif

#if defined(INT64_MIN) && defined(INT64_MAX)
#if (LONG_MIN <= INT64_MIN) && (LONG_MAX >= INT64_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(long) >= sizeof(int64_t), "The size of long int shall be at least the sizeof int64_t.");
#define ASSERT_INT64_EQUAL(LHS, RHS)            ASSERT_LONG_EQUAL(LHS, RHS)
#define ASSERT_INT64_NOT_EQUAL(LHS, RHS)        ASSERT_LONG_NOT_EQUAL(LHS, RHS)
#define ASSERT_INT64_GREATER(LHS, RHS)          ASSERT_LONG_GREATER(LHS, RHS)
#define ASSERT_INT64_GREATER_OR_EQUAL(LHS, RHS) ASSERT_LONG_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_INT64_LESS(LHS, RHS)             ASSERT_LONG_LESS(LHS, RHS)
#define ASSERT_INT64_LESS_OR_EQUAL(LHS, RHS)    ASSERT_LONG_LESS_OR_EQUAL(LHS, RHS)
#elif defined(LLONG_MIN) && (LLONG_MIN <= INT64_MIN) && defined(LLONG_MAX) && (LLONG_MAX >= INT64_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(long long) >= sizeof(int64_t), "The size of long long int shall be at least the size of int64_t.");
#define ASSERT_INT64_EQUAL(LHS, RHS)            ASSERT_LLONG_EQUAL(LHS, RHS)
#define ASSERT_INT64_NOT_EQUAL(LHS, RHS)        ASSERT_LLONG_NOT_EQUAL(LHS, RHS)
#define ASSERT_INT64_GREATER(LHS, RHS)          ASSERT_LLONG_GREATER(LHS, RHS)
#define ASSERT_INT64_GREATER_OR_EQUAL(LHS, RHS) ASSERT_LLONG_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_INT64_LESS(LHS, RHS)             ASSERT_LLONG_LESS(LHS, RHS)
#define ASSERT_INT64_LESS_OR_EQUAL(LHS, RHS)    ASSERT_LLONG_LESS_OR_EQUAL(LHS, RHS)
#else
#pragma message("unit_testing: Test assertions are not supported for int64_t.")
#endif
#endif /* INT64_MIN and INT64_MAX defined */

#if defined(UINT64_MAX)
#if (ULONG_MAX >= UINT64_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(unsigned long) >= sizeof(uint64_t), "The size of unsigned long int shall be at least the size of uint64_t.");
#define ASSERT_UINT64_EQUAL(LHS, RHS)            ASSERT_ULONG_EQUAL(LHS, RHS)
#define ASSERT_UINT64_NOT_EQUAL(LHS, RHS)        ASSERT_ULONG_NOT_EQUAL(LHS, RHS)
#define ASSERT_UINT64_GREATER(LHS, RHS)          ASSERT_ULONG_GREATER(LHS, RHS)
#define ASSERT_UINT64_GREATER_OR_EQUAL(LHS, RHS) ASSERT_ULONG_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_UINT64_LESS(LHS, RHS)             ASSERT_ULONG_LESS(LHS, RHS)
#define ASSERT_UINT64_LESS_OR_EQUAL(LHS, RHS)    ASSERT_ULONG_LESS_OR_EQUAL(LHS, RHS)
#elif defined(ULLONG_MAX) && (ULLONG_MAX >= UINT64_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(unsigned long long) >= sizeof(uint64_t), "The size of unsigned long long int shall be at least the size of uint64_t.");
#define ASSERT_UINT64_EQUAL(LHS, RHS)            ASSERT_ULLONG_EQUAL(LHS, RHS)
#define ASSERT_UINT64_NOT_EQUAL(LHS, RHS)        ASSERT_ULLONG_NOT_EQUAL(LHS, RHS)
#define ASSERT_UINT64_GREATER(LHS, RHS)          ASSERT_ULLONG_GREATER(LHS, RHS)
#define ASSERT_UINT64_GREATER_OR_EQUAL(LHS, RHS) ASSERT_ULLONG_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_UINT64_LESS(LHS, RHS)             ASSERT_ULLONG_LESS(LHS, RHS)
#define ASSERT_UINT64_LESS_OR_EQUAL(LHS, RHS)    ASSERT_ULLONG_LESS_OR_EQUAL(LHS, RHS)
#else
#pragma message("unit_testing: Test assertions are not supported for uint64_t.")
#endif
#endif /* UINT64_MAX defined */

#if (PTRDIFF_MIN == INT64_MIN) && (PTRDIFF_MAX == INT64_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(ptrdiff_t) == sizeof(int64_t), "The size of ptrdiff_t shall be equal to the size of int64_t.");
#define ASSERT_PTRDIFF_EQUAL(LHS, RHS)            ASSERT_INT64_EQUAL(LHS, RHS)
#define ASSERT_PTRDIFF_NOT_EQUAL(LHS, RHS)        ASSERT_INT64_NOT_EQUAL(LHS, RHS)
#define ASSERT_PTRDIFF_GREATER(LHS, RHS)          ASSERT_INT64_GREATER(LHS, RHS)
#define ASSERT_PTRDIFF_GREATER_OR_EQUAL(LHS, RHS) ASSERT_INT64_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_PTRDIFF_LESS(LHS, RHS)             ASSERT_INT64_LESS(LHS, RHS)
#define ASSERT_PTRDIFF_LESS_OR_EQUAL(LHS, RHS)    ASSERT_INT64_LESS_OR_EQUAL(LHS, RHS)
#elif (PTRDIFF_MIN == INT32_MIN) && (PTRDIFF_MAX == INT32_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(ptrdiff_t) == sizeof(int32_t), "The size of ptrdiff_t shall be equal to the size of int32_t.");
#define ASSERT_PTRDIFF_EQUAL(LHS, RHS)            ASSERT_INT32_EQUAL(LHS, RHS)
#define ASSERT_PTRDIFF_NOT_EQUAL(LHS, RHS)        ASSERT_INT32_NOT_EQUAL(LHS, RHS)
#define ASSERT_PTRDIFF_GREATER(LHS, RHS)          ASSERT_INT32_GREATER(LHS, RHS)
#define ASSERT_PTRDIFF_GREATER_OR_EQUAL(LHS, RHS) ASSERT_INT32_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_PTRDIFF_LESS(LHS, RHS)             ASSERT_INT32_LESS(LHS, RHS)
#define ASSERT_PTRDIFF_LESS_OR_EQUAL(LHS, RHS)    ASSERT_INT32_LESS_OR_EQUAL(LHS, RHS)
#elif (PTRDIFF_MIN == INT16_MIN) && (PTRDIFF_MAX == INT16_MAX)
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(ptrdiff_t) == sizeof(int16_t), "The size of ptrdiff_t shall be equal to the size of int16_t.");
#define ASSERT_PTRDIFF_EQUAL(LHS, RHS)            ASSERT_INT16_EQUAL(LHS, RHS)
#define ASSERT_PTRDIFF_NOT_EQUAL(LHS, RHS)        ASSERT_INT16_NOT_EQUAL(LHS, RHS)
#define ASSERT_PTRDIFF_GREATER(LHS, RHS)          ASSERT_INT16_GREATER(LHS, RHS)
#define ASSERT_PTRDIFF_GREATER_OR_EQUAL(LHS, RHS) ASSERT_INT16_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_PTRDIFF_LESS(LHS, RHS)             ASSERT_INT16_LESS(LHS, RHS)
#define ASSERT_PTRDIFF_LESS_OR_EQUAL(LHS, RHS)    ASSERT_INT16_LESS_OR_EQUAL(LHS, RHS)
#else
#pragma message("unit_testing: Test assertions are not supported for ptrdiff_t.")
#endif

#if SIZE_MAX == UINT64_MAX
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(size_t) == sizeof(uint64_t), "The size of size_t shall be equal to the size of uint64_t.");
#define ASSERT_SIZE_EQUAL(LHS, RHS)            ASSERT_UINT64_EQUAL(LHS, RHS)
#define ASSERT_SIZE_NOT_EQUAL(LHS, RHS)        ASSERT_UINT64_NOT_EQUAL(LHS, RHS)
#define ASSERT_SIZE_GREATER(LHS, RHS)          ASSERT_UINT64_GREATER(LHS, RHS)
#define ASSERT_SIZE_GREATER_OR_EQUAL(LHS, RHS) ASSERT_UINT64_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_SIZE_LESS(LHS, RHS)             ASSERT_UINT64_LESS(LHS, RHS)
#define ASSERT_SIZE_LESS_OR_EQUAL(LHS, RHS)    ASSERT_UINT64_LESS_OR_EQUAL(LHS, RHS)
#elif SIZE_MAX == UINT32_MAX
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(size_t) == sizeof(uint32_t), "The size of size_t shall be equal to the size of uint32_t.");
#define ASSERT_SIZE_EQUAL(LHS, RHS)            ASSERT_UINT32_EQUAL(LHS, RHS)
#define ASSERT_SIZE_NOT_EQUAL(LHS, RHS)        ASSERT_UINT32_NOT_EQUAL(LHS, RHS)
#define ASSERT_SIZE_GREATER(LHS, RHS)          ASSERT_UINT32_GREATER(LHS, RHS)
#define ASSERT_SIZE_GREATER_OR_EQUAL(LHS, RHS) ASSERT_UINT32_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_SIZE_LESS(LHS, RHS)             ASSERT_UINT32_LESS(LHS, RHS)
#define ASSERT_SIZE_LESS_OR_EQUAL(LHS, RHS)    ASSERT_UINT32_LESS_OR_EQUAL(LHS, RHS)
#elif SIZE_MAX == UINT16_MAX
SAFER_C_LIBRARY_STATIC_ASSERT(sizeof(size_t) == sizeof(uint16_t), "The size of size_t shall be equal to the size of uint16_t.");
#define ASSERT_SIZE_EQUAL(LHS, RHS)            ASSERT_UINT16_EQUAL(LHS, RHS)
#define ASSERT_SIZE_NOT_EQUAL(LHS, RHS)        ASSERT_UINT16_NOT_EQUAL(LHS, RHS)
#define ASSERT_SIZE_GREATER(LHS, RHS)          ASSERT_UINT16_GREATER(LHS, RHS)
#define ASSERT_SIZE_GREATER_OR_EQUAL(LHS, RHS) ASSERT_UINT16_GREATER_OR_EQUAL(LHS, RHS)
#define ASSERT_SIZE_LESS(LHS, RHS)             ASSERT_UINT16_LESS(LHS, RHS)
#define ASSERT_SIZE_LESS_OR_EQUAL(LHS, RHS)    ASSERT_UINT16_LESS_OR_EQUAL(LHS, RHS)
#else
#pragma message("unit_testing: Test assertions are not supported for size_t.")
#endif

#define ASSERT_STRING_EQUAL(LHS, RHS) \
	COMPARE_USING_FUNCTION(const char*, testing_library_strings_are_equal, LHS, RHS, testing_library_print_LHS_and_RHS_as_strings)
#define ASSERT_STRING_NOT_EQUAL(LHS, RHS) \
	COMPARE_USING_FUNCTION(const char*, testing_library_strings_are_not_equal, LHS, RHS, testing_library_print_LHS_and_RHS_as_strings)

#endif /* UNIT_TESTING_LIBRARY_BUILD_LIBRARY */

#ifdef __cplusplus
}
#endif

#endif
