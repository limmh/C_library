#include "tick_count.h"
#include "inline_or_static.h"

#include <assert.h>
#include <stdio.h>

static void error_handler(const tick_count_error_info_type *error_info) {
	assert(error_info != NULL);
	assert(error_info->source_file != NULL);
	printf("Source file: %s (line %d)\n", error_info->source_file, error_info->line_number);
	printf("Error code: %d\n", (int) error_info->error);
	printf("Internal error code: %lld\n", (long long) error_info->internal_error);
	switch (error_info->error) {
	case tick_count_error_none:
		printf("No error.\n");
		break;
	case tick_count_error_tick_count_cannot_be_retrieved:
		printf("Tick count cannot be obtained.\n");
		break;
	case tick_count_error_resolution_cannot_be_retrieved:
		printf("Clock or counter resolution cannot be obtained.\n");
		break;
	case tick_count_error_resolution_is_invalid:
		printf("Clock or counter resolution (%lld) is invalid.\n", (long long) error_info->info_1);
		break;
	case tick_count_error_frequency_is_invalid:
		printf("Clock or counter frequency (%lld) is invalid.\n", (long long) error_info->info_1);
		break;
	case tick_count_error_integer_addition_overflow_occurred:
		printf("Integer addition overflow: %lld + %lld\n", (long long) error_info->info_1, (long long) error_info->info_2);
		break;
	case tick_count_error_integer_subtraction_overflow_occurred:
		printf("Integer subtraction overflow: %lld - %lld\n", (long long) error_info->info_1, (long long) error_info->info_2);
		break;
	case tick_count_error_integer_multiplication_overflow_occurred:
		printf("Integer multiplication overflow: %lld * %lld\n", (long long) error_info->info_1, (long long) error_info->info_2);
		break;
	default:
		break;
	}
}

INLINE_OR_STATIC void test_code(void)
{
	volatile long i = 0;
	for (i = 0; i < 1000000000L; ++i);
	printf("Final value: %ld\n", i);
}

INLINE_OR_STATIC void run_test_1(void)
{
	int64_t start = 0, end = 0;
	const int64_t ticks_per_sec = tick_count_per_second();

	start = tick_count_now();
	test_code();
	end = tick_count_now();

	printf("ticks per second = %lld\n", (long long) ticks_per_sec);
	printf("start tick = %lld\n", (long long) start);
	printf("end tick = %lld\n", (long long) end);
	printf("duration (seconds) = %lld\n", (long long) tick_count_difference_in_seconds(start, end, ticks_per_sec));
	printf("duration (milliseconds) = %lld\n", (long long) tick_count_difference_in_milliseconds(start, end, ticks_per_sec));
	printf("duration (microseconds) = %lld\n", (long long) tick_count_difference_in_microseconds(start, end, ticks_per_sec));
}

INLINE_OR_STATIC void run_test_2(void)
{
    tick_count_config_type config = {0};
    tick_count_interval_type interval = {0};
    config.user_data = NULL;
    config.error_handler = error_handler;
    config.integer_overflow_checks_enabled = true;
	interval.frequency = tick_count_per_second_with_config(config);

	interval.start_count = tick_count_now_with_config(config);
	test_code();
	interval.end_count = tick_count_now_with_config(config);

	printf("ticks per second = %lld\n", (long long) interval.frequency);
	printf("start tick = %lld\n", (long long) interval.start_count);
	printf("end tick = %lld\n", (long long) interval.end_count);
	printf("duration (seconds) = %lld\n", (long long) tick_count_difference_in_seconds_with_config(config, interval));
	printf("duration (milliseconds) = %lld\n", (long long) tick_count_difference_in_milliseconds_with_config(config, interval));
	printf("duration (microseconds) = %lld\n", (long long) tick_count_difference_in_microseconds_with_config(config, interval));
}

int main(void)
{
	printf("Test without integer overflow checks\n");
	run_test_1();
	printf("-----\n");
	printf("Test with integer overflow checks\n");
	run_test_2();
	return 0;
}
