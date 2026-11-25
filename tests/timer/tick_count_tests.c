#include "tick_count.h"
#include "unit_testing.h"
#include "alternative_operators.h"
#include "sizeof_array.h"
#include <string.h>

/* Each test owns a context and passes it to the error handler through config.user_data. */
typedef struct tick_count_test_context_type {
	tick_count_error_info_type first_error; /* a copy, because the error info is valid only during the call */
	int number_of_errors;
} tick_count_test_context_type;

static void tick_count_test_error_handler(const tick_count_error_info_type *error_info)
{
	tick_count_test_context_type *context = NULL;
	if (error_info == NULL) {
		return;
	}
	context = (tick_count_test_context_type*) error_info->user_data;
	if (context != NULL) {
		if (context->number_of_errors == 0) {
			context->first_error = *error_info;
		}
		++context->number_of_errors;
	}
}

static tick_count_config_type tick_count_test_config(tick_count_test_context_type *context, bool overflow_checks_enabled)
{
	tick_count_config_type config = {0};
	memset(context, 0, sizeof(*context));
	config.user_data = context;
	config.error_handler = &tick_count_test_error_handler;
	config.integer_overflow_checks_enabled = overflow_checks_enabled;
	return config;
}

static tick_count_interval_type tick_count_test_interval(int64_t frequency, int64_t start_count, int64_t end_count)
{
	tick_count_interval_type interval = {0};
	interval.frequency = frequency;
	interval.start_count = start_count;
	interval.end_count = end_count;
	return interval;
}

TEST(tick_count_differences_of_valid_intervals, "Differences are converted correctly")
{
	/* 1 kHz: 1 tick == 1 ms */
	ASSERT_INT64_EQUAL(tick_count_difference_in_seconds(100, 2600, 1000), 2);
	ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds(100, 2600, 1000), 2500);
	ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds(100, 2600, 1000), 2500000);

	/* 10 MHz: a typical Windows performance counter frequency */
	ASSERT_INT64_EQUAL(tick_count_difference_in_seconds(0, 25000000, 10000000), 2);
	ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds(0, 25000000, 10000000), 2500);
	ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds(0, 25000000, 10000000), 2500000);

	/* 1 GHz: 1 tick == 1 ns */
	{
		const int64_t frequency = 1000000000;
		const int64_t end_count = frequency * 3 + 5;
		ASSERT_INT64_EQUAL(tick_count_difference_in_seconds(5, end_count, frequency), 3);
		ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds(5, end_count, frequency), 3000);
		ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds(5, end_count, frequency), 3000000);
	}

	/* an empty interval */
	ASSERT_INT64_EQUAL(tick_count_difference_in_seconds(77, 77, 1000), 0);
	ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds(77, 77, 1000), 0);
	ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds(77, 77, 1000), 0);
}

TEST(tick_count_differences_of_negative_intervals, "A decreasing count gives a negative difference")
{
	ASSERT_INT64_EQUAL(tick_count_difference_in_seconds(2600, 100, 1000), -2);
	ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds(2600, 100, 1000), -2500);
	ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds(2600, 100, 1000), -2500000);
}

TEST(tick_count_differences_are_truncated, "Results are truncated towards zero")
{
	/* 1 tick at 3 Hz is 1/3 s */
	ASSERT_INT64_EQUAL(tick_count_difference_in_seconds(0, 1, 3), 0);
	ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds(0, 1, 3), 333);
	ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds(0, 1, 3), 333333);

	/* 2 s + 6/7 s */
	ASSERT_INT64_EQUAL(tick_count_difference_in_seconds(0, 20, 7), 2);
	ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds(0, 20, 7), 2857);
	ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds(0, 20, 7), 2857142);

	/* negative values are truncated towards zero as well */
	ASSERT_INT64_EQUAL(tick_count_difference_in_seconds(20, 0, 7), -2);
	ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds(20, 0, 7), -2857);
	ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds(20, 0, 7), -2857142);
}

TEST(tick_count_valid_intervals_report_no_errors, "No error is reported for valid input")
{
	int i = 0;
	for (i = 0; i < 2; ++i) {
		const bool checks_enabled = (i == 1);
		tick_count_test_context_type context;
		const tick_count_config_type config = tick_count_test_config(&context, checks_enabled);
		const tick_count_interval_type interval = tick_count_test_interval(1000, 100, 2600);
		ASSERT_INT64_EQUAL(tick_count_difference_in_seconds_with_config(config, interval), 2);
		ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds_with_config(config, interval), 2500);
		ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds_with_config(config, interval), 2500000);
		ASSERT_INT_EQUAL(context.number_of_errors, 0);
	}
}

TEST(tick_count_invalid_frequency_is_reported, "Zero and negative frequencies are reported")
{
	const int64_t frequencies[] = {0, -1, INT64_MIN};
	size_t index = 0U;
	int i = 0;
	for (index = 0U; index < SIZEOF_ARRAY(frequencies); ++index) {
		for (i = 0; i < 2; ++i) {
			const bool checks_enabled = (i == 1);
			const int64_t frequency = frequencies[index];
			tick_count_test_context_type context;
			const tick_count_config_type config = tick_count_test_config(&context, checks_enabled);
			const tick_count_interval_type interval = tick_count_test_interval(frequency, 10, 20);

			ASSERT_INT64_EQUAL(tick_count_difference_in_seconds_with_config(config, interval), 0);
			ASSERT_INT_EQUAL(context.number_of_errors, 1);
			ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_frequency_is_invalid);
			ASSERT_INT64_EQUAL(context.first_error.info_1, frequency);
			ASSERT(context.first_error.user_data == &context);
			ASSERT(context.first_error.source_file != NULL);
			ASSERT(strstr(context.first_error.source_file, "tick_count.c") != NULL);
			ASSERT(context.first_error.line_number > 0);

			tick_count_test_config(&context, checks_enabled);
			ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds_with_config(config, interval), 0);
			ASSERT_INT_EQUAL(context.number_of_errors, 1);
			ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_frequency_is_invalid);
			ASSERT_INT64_EQUAL(context.first_error.info_1, frequency);

			tick_count_test_config(&context, checks_enabled);
			ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds_with_config(config, interval), 0);
			ASSERT_INT_EQUAL(context.number_of_errors, 1);
			ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_frequency_is_invalid);
			ASSERT_INT64_EQUAL(context.first_error.info_1, frequency);
		}
	}
}

TEST(tick_count_invalid_frequency_without_handler, "The plain functions return 0 for an invalid frequency")
{
	const tick_count_config_type config = {0};
	const tick_count_interval_type interval = tick_count_test_interval(0, 10, 20);
	ASSERT_INT64_EQUAL(tick_count_difference_in_seconds(10, 20, 0), 0);
	ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds(10, 20, 0), 0);
	ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds(10, 20, 0), 0);
	ASSERT_INT64_EQUAL(tick_count_difference_in_seconds_with_config(config, interval), 0);
	ASSERT_INT64_EQUAL(tick_count_difference_in_milliseconds_with_config(config, interval), 0);
	ASSERT_INT64_EQUAL(tick_count_difference_in_microseconds_with_config(config, interval), 0);
}

TEST(tick_count_subtraction_overflow_is_reported, "Overflow of end_count - start_count is reported when checks are enabled")
{
	const int64_t start_count = -1;
	const int64_t end_count = INT64_MAX;
	const tick_count_interval_type interval = tick_count_test_interval(1000, start_count, end_count);
	tick_count_test_context_type context;
	tick_count_config_type config = tick_count_test_config(&context, true);

	tick_count_difference_in_seconds_with_config(config, interval);
	ASSERT_INT_EQUAL(context.number_of_errors, 1);
	ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_integer_subtraction_overflow_occurred);
	ASSERT_INT64_EQUAL(context.first_error.info_1, end_count);
	ASSERT_INT64_EQUAL(context.first_error.info_2, start_count);
	ASSERT(context.first_error.user_data == &context);

	/* Later steps may report additional errors, so only the first error is checked. */
	config = tick_count_test_config(&context, true);
	tick_count_difference_in_milliseconds_with_config(config, interval);
	ASSERT(context.number_of_errors >= 1);
	ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_integer_subtraction_overflow_occurred);
	ASSERT_INT64_EQUAL(context.first_error.info_1, end_count);
	ASSERT_INT64_EQUAL(context.first_error.info_2, start_count);

	config = tick_count_test_config(&context, true);
	tick_count_difference_in_microseconds_with_config(config, interval);
	ASSERT(context.number_of_errors >= 1);
	ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_integer_subtraction_overflow_occurred);
	ASSERT_INT64_EQUAL(context.first_error.info_1, end_count);
	ASSERT_INT64_EQUAL(context.first_error.info_2, start_count);
}

TEST(tick_count_whole_seconds_multiplication_overflow_is_reported, "Overflow of whole seconds to a smaller unit is reported")
{
	tick_count_test_context_type context;
	tick_count_config_type config = tick_count_test_config(&context, true);
	const int64_t milliseconds_limit = INT64_MAX / 1000 + 1;
	const int64_t microseconds_limit = INT64_MAX / 1000000 + 1;

	/* At 1 Hz, whole seconds == ticks. */
	tick_count_difference_in_milliseconds_with_config(config, tick_count_test_interval(1, 0, milliseconds_limit));
	ASSERT_INT_EQUAL(context.number_of_errors, 1);
	ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_integer_multiplication_overflow_occurred);
	ASSERT_INT64_EQUAL(context.first_error.info_1, milliseconds_limit);
	ASSERT_INT64_EQUAL(context.first_error.info_2, 1000);

	config = tick_count_test_config(&context, true);
	tick_count_difference_in_microseconds_with_config(config, tick_count_test_interval(1, 0, microseconds_limit));
	ASSERT_INT_EQUAL(context.number_of_errors, 1);
	ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_integer_multiplication_overflow_occurred);
	ASSERT_INT64_EQUAL(context.first_error.info_1, microseconds_limit);
	ASSERT_INT64_EQUAL(context.first_error.info_2, 1000000);

	/* The largest values which still fit are not reported. */
	config = tick_count_test_config(&context, true);
	ASSERT_INT64_EQUAL(
		tick_count_difference_in_milliseconds_with_config(config, tick_count_test_interval(1, 0, milliseconds_limit - 1)),
		(milliseconds_limit - 1) * 1000
	);
	ASSERT_INT64_EQUAL(
		tick_count_difference_in_microseconds_with_config(config, tick_count_test_interval(1, 0, microseconds_limit - 1)),
		(microseconds_limit - 1) * 1000000
	);
	ASSERT_INT_EQUAL(context.number_of_errors, 0);
}

TEST(tick_count_remaining_ticks_multiplication_overflow_is_reported, "Overflow of remaining ticks to a smaller unit is reported")
{
	tick_count_test_context_type context;
	tick_count_config_type config = tick_count_test_config(&context, true);
	const int64_t frequency = INT64_MAX;
	const int64_t remaining_ticks = INT64_MAX - 1;

	/* whole seconds == 0, remaining ticks == end_count */
	tick_count_difference_in_milliseconds_with_config(config, tick_count_test_interval(frequency, 0, remaining_ticks));
	ASSERT_INT_EQUAL(context.number_of_errors, 1);
	ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_integer_multiplication_overflow_occurred);
	ASSERT_INT64_EQUAL(context.first_error.info_1, remaining_ticks);
	ASSERT_INT64_EQUAL(context.first_error.info_2, 1000);

	config = tick_count_test_config(&context, true);
	tick_count_difference_in_microseconds_with_config(config, tick_count_test_interval(frequency, 0, remaining_ticks));
	ASSERT_INT_EQUAL(context.number_of_errors, 1);
	ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_integer_multiplication_overflow_occurred);
	ASSERT_INT64_EQUAL(context.first_error.info_1, remaining_ticks);
	ASSERT_INT64_EQUAL(context.first_error.info_2, 1000000);
}

TEST(tick_count_addition_overflow_is_reported, "Overflow of the sum of the two parts is reported")
{
	tick_count_test_context_type context;
	tick_count_config_type config = tick_count_test_config(&context, true);
	const int64_t frequency = 7;
	const int64_t remaining_ticks = 6;

	{
		/* The whole seconds fit, but adding the fraction of a second does not. */
		const int64_t whole_seconds = INT64_MAX / 1000;
		const int64_t end_count = whole_seconds * frequency + remaining_ticks;
		tick_count_difference_in_milliseconds_with_config(config, tick_count_test_interval(frequency, 0, end_count));
		ASSERT_INT_EQUAL(context.number_of_errors, 1);
		ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_integer_addition_overflow_occurred);
		ASSERT_INT64_EQUAL(context.first_error.info_1, whole_seconds * 1000);
		ASSERT_INT64_EQUAL(context.first_error.info_2, (remaining_ticks * 1000) / frequency);
	}

	{
		const int64_t whole_seconds = INT64_MAX / 1000000;
		const int64_t end_count = whole_seconds * frequency + remaining_ticks;
		config = tick_count_test_config(&context, true);
		tick_count_difference_in_microseconds_with_config(config, tick_count_test_interval(frequency, 0, end_count));
		ASSERT_INT_EQUAL(context.number_of_errors, 1);
		ASSERT_INT_EQUAL((int) context.first_error.error, (int) tick_count_error_integer_addition_overflow_occurred);
		ASSERT_INT64_EQUAL(context.first_error.info_1, whole_seconds * 1000000);
		ASSERT_INT64_EQUAL(context.first_error.info_2, (remaining_ticks * 1000000) / frequency);
	}
}

TEST(tick_count_system_tick_count_is_consistent, "The system tick count and frequency are usable")
{
	tick_count_test_context_type context;
	const tick_count_config_type config = tick_count_test_config(&context, true);
	const int64_t frequency = tick_count_per_second();
	const int64_t first_count = tick_count_now();
	const int64_t second_count = tick_count_now();
	int64_t microseconds = 0, milliseconds = 0, seconds = 0;

	ASSERT_INT64_GREATER(frequency, 0);
	ASSERT_INT64_GREATER_OR_EQUAL(second_count, first_count);

	ASSERT_INT64_EQUAL(tick_count_per_second_with_config(config), frequency);
	ASSERT_INT64_GREATER_OR_EQUAL(tick_count_now_with_config(config), second_count);
	ASSERT_INT_EQUAL(context.number_of_errors, 0);

	microseconds = tick_count_difference_in_microseconds(first_count, second_count, frequency);
	milliseconds = tick_count_difference_in_milliseconds(first_count, second_count, frequency);
	seconds = tick_count_difference_in_seconds(first_count, second_count, frequency);
	ASSERT_INT64_GREATER_OR_EQUAL(microseconds, 0);
	ASSERT_INT64_GREATER_OR_EQUAL(milliseconds, 0);
	ASSERT_INT64_GREATER_OR_EQUAL(seconds, 0);
	ASSERT_INT64_LESS_OR_EQUAL(milliseconds, microseconds / 1000 + 1);
	ASSERT_INT64_LESS_OR_EQUAL(seconds, milliseconds / 1000 + 1);
}

int main(void)
{
	DEFINE_LIST_OF_TESTS(tests) {
		tick_count_differences_of_valid_intervals,
		tick_count_differences_of_negative_intervals,
		tick_count_differences_are_truncated,
		tick_count_valid_intervals_report_no_errors,
		tick_count_invalid_frequency_is_reported,
		tick_count_invalid_frequency_without_handler,
		tick_count_subtraction_overflow_is_reported,
		tick_count_whole_seconds_multiplication_overflow_is_reported,
		tick_count_remaining_ticks_multiplication_overflow_is_reported,
		tick_count_addition_overflow_is_reported,
		tick_count_system_tick_count_is_consistent
	};
	PRINT_FILE_NAME();
	RUN_TESTS(tests);
	PRINT_TEST_STATISTICS(tests);
	return TEST_RESULT_ERROR_CODE;
}
