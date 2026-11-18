#include "tick_count.h"
#include "alternative_operators.h"
#include "inline_or_static.h"
#include "safer_fixed_width_integers.h"

#include <assert.h>

#if defined(_WIN32) or defined(WIN32) or defined(_WIN64) or defined(WIN64)
#define TICK_COUNT_WINDOWS_BUILD 1
#else
#define TICK_COUNT_WINDOWS_BUILD 0
#endif

#if not TICK_COUNT_WINDOWS_BUILD
#include <time.h>
#include <errno.h>

#ifdef CLOCK_MONOTONIC
#define CLOCK_SOURCE CLOCK_MONOTONIC
#else
#define CLOCK_SOURCE CLOCK_REALTIME
#pragma message("CLOCK_REALTIME is used because CLOCK_MONOTONIC is not defined.")
#endif

#else
#include <Windows.h>
#endif

#define PREVIOUS_LINE (__LINE__ - 1)
#define NEXT_LINE (__LINE__ + 1)

INLINE_OR_STATIC void tick_count_handle_error(
	const tick_count_config_type *config,
	const tick_count_error_info_type *error_info
) {
	assert(config != NULL);
	assert(error_info != NULL);
	assert(error_info->source_file != NULL);
	if (config != NULL and error_info != NULL and config->error_handler != NULL) {
		config->error_handler(error_info);
	}
}

int64_t tick_count_now_with_config(tick_count_config_type config)
{
	int64_t tick_count = 0;
	tick_count_error_info_type error_info = {0};
#if not TICK_COUNT_WINDOWS_BUILD
	int error_code = 0;
	int64_t resolution = 0;
	const int64_t second_to_nanosecond = 1000000000L;
	struct timespec ts = {0}, res = {0};
	bool should_continue = true;
	const bool overflow_checks_enabled = config.integer_overflow_checks_enabled;
	error_info.user_data = config.user_data;
	error_info.source_file = __FILE__;
	error_info.internal_error = 0;
	error_info.info_1 = 0;
	error_info.info_2 = 0;
	error_info.error = tick_count_error_none;
	error_info.line_number = NEXT_LINE;
	error_code = clock_gettime(CLOCK_SOURCE, &ts);
	if (error_code != 0) {
		should_continue = false;
		error_info.error = tick_count_error_tick_count_cannot_be_retrieved;
		error_info.internal_error = (int64_t) errno;
		tick_count_handle_error(&config, &error_info);
	}
	
	if (should_continue) {
		error_info.line_number = NEXT_LINE;
		error_code = clock_getres(CLOCK_SOURCE, &res);
		if (error_code != 0) {
			should_continue = false;
			error_info.error = tick_count_error_resolution_cannot_be_retrieved;
			error_info.internal_error = (int64_t) errno;
			tick_count_handle_error(&config, &error_info);
		}
	}

	if (should_continue) {
		if (not overflow_checks_enabled) {
			resolution = (int64_t) res.tv_sec * second_to_nanosecond + res.tv_nsec;
			error_info.line_number = PREVIOUS_LINE;
		} else {
			int64_t operand_1 = (int64_t) res.tv_sec;
			int64_t operand_2 = second_to_nanosecond;
			i64_result_type result = safer_i64_multiply(operand_1, operand_2);
			error_info.line_number = PREVIOUS_LINE;
			if (result.error == integer_operation_error_none) {
				operand_1 = result.value;
				operand_2 = (int64_t) res.tv_nsec;
				result = safer_i64_add(operand_1, operand_2);
				error_info.line_number = PREVIOUS_LINE;
				if (result.error != integer_operation_error_none) {
					error_info.error = tick_count_error_integer_addition_overflow_occurred;
					error_info.info_1 = operand_1;
					error_info.info_2 = operand_2;
					tick_count_handle_error(&config, &error_info);
				}
			} else {
				error_info.error = tick_count_error_integer_multiplication_overflow_occurred;
				error_info.info_1 = operand_1;
				error_info.info_2 = operand_2;
				tick_count_handle_error(&config, &error_info);
			}
			resolution = result.value;
			error_info.line_number = PREVIOUS_LINE;
		}

		if (resolution <= 0 or resolution > second_to_nanosecond) {
			should_continue = false;
			error_info.error = tick_count_error_resolution_is_invalid;
			error_info.info_1 = resolution;
			tick_count_handle_error(&config, &error_info);
		}
	}

	if (should_continue) {
		if (not overflow_checks_enabled) {
			tick_count = ((int64_t) ts.tv_sec * second_to_nanosecond + ts.tv_nsec) / resolution;
			error_info.line_number = PREVIOUS_LINE;
		} else {
			int64_t operand_1 = (int64_t) ts.tv_sec;
			int64_t operand_2 = second_to_nanosecond;
			i64_result_type result = safer_i64_multiply(operand_1, operand_2);
			error_info.line_number = PREVIOUS_LINE;
			if (result.error == integer_operation_error_none) {
				operand_1 = result.value;
				operand_2 = (int64_t) ts.tv_nsec;
				result = safer_i64_add(operand_1, operand_2);
				error_info.line_number = PREVIOUS_LINE;
				if (result.error != integer_operation_error_none) {
					error_info.error = tick_count_error_integer_addition_overflow_occurred;
					error_info.info_1 = operand_1;
					error_info.info_2 = operand_2;
					tick_count_handle_error(&config, &error_info);
				}
			} else {
				error_info.error = tick_count_error_integer_multiplication_overflow_occurred;
				error_info.info_1 = operand_1;
				error_info.info_2 = operand_2;
				tick_count_handle_error(&config, &error_info);
			}
			tick_count = result.value / resolution;
		}
	}
#else
	LARGE_INTEGER large_integer = {0};
	BOOL success = FALSE;
	error_info.user_data = config.user_data;
	error_info.source_file = __FILE__;
	error_info.internal_error = 0;
	error_info.info_1 = 0;
	error_info.info_2 = 0;
	error_info.error = tick_count_error_none;
	error_info.line_number = NEXT_LINE;
	success = QueryPerformanceCounter(&large_integer);
	if (not success) {
		large_integer.QuadPart = 0;
		error_info.error = tick_count_error_tick_count_cannot_be_retrieved;
		error_info.internal_error = (int64_t) GetLastError();
		tick_count_handle_error(&config, &error_info);
	}
	tick_count = (int64_t) large_integer.QuadPart;
#endif
	return tick_count;
}

int64_t tick_count_per_second_with_config(tick_count_config_type config)
{
	int64_t ticks_per_second = 0;
	tick_count_error_info_type error_info = {0};
#if not TICK_COUNT_WINDOWS_BUILD
	int64_t error_code = 0, resolution = 0;
	const int64_t second_to_nanosecond = 1000000000L;
	struct timespec res = {0};
	bool should_continue = true;
	const bool overflow_checks_enabled = config.integer_overflow_checks_enabled;
	error_info.user_data = config.user_data;
	error_info.source_file = __FILE__;
	error_info.internal_error = 0;
	error_info.info_1 = 0;
	error_info.info_2 = 0;
	error_info.error = tick_count_error_none;
	error_info.line_number = NEXT_LINE;
	error_code = clock_getres(CLOCK_SOURCE, &res);
	if (error_code != 0) {
		should_continue = false;
		error_info.error = tick_count_error_resolution_cannot_be_retrieved;
		error_info.internal_error = (int64_t) errno;
		tick_count_handle_error(&config, &error_info);
	}

	if (should_continue) {
		if (not overflow_checks_enabled) {
			resolution = (int64_t) res.tv_sec * second_to_nanosecond + res.tv_nsec;
		} else {
			int64_t operand_1 = (int64_t) res.tv_sec;
			int64_t operand_2 = second_to_nanosecond;
			i64_result_type result = safer_i64_multiply(operand_1, operand_2);
			error_info.line_number = PREVIOUS_LINE;
			if (result.error == integer_operation_error_none) {
				operand_1 = result.value;
				operand_2 = (int64_t) res.tv_nsec;
				result = safer_i64_add(operand_1, operand_2);
				error_info.line_number = PREVIOUS_LINE;
				if (result.error != integer_operation_error_none) {
					error_info.error = tick_count_error_integer_addition_overflow_occurred;
					error_info.info_1 = operand_1;
					error_info.info_2 = operand_2;
					tick_count_handle_error(&config, &error_info);
				}
			} else {
				error_info.error = tick_count_error_integer_multiplication_overflow_occurred;
				error_info.info_1 = operand_1;
				error_info.info_2 = operand_2;
				tick_count_handle_error(&config, &error_info);
			}
			resolution = result.value;
			error_info.line_number = PREVIOUS_LINE;
		}

		if (resolution <= 0 or resolution > second_to_nanosecond) {
			error_info.error = tick_count_error_resolution_is_invalid;
			error_info.info_1 = resolution;
			tick_count_handle_error(&config, &error_info);
		}
	}

	ticks_per_second = (resolution > 0 and resolution < second_to_nanosecond) ? (second_to_nanosecond / resolution) : 1;
#else
	LARGE_INTEGER large_integer = {0};
	BOOL success = FALSE;
	error_info.user_data = config.user_data;
	error_info.source_file = __FILE__;
	error_info.internal_error = 0;
	error_info.info_1 = 0;
	error_info.info_2 = 0;
	error_info.error = tick_count_error_none;
	error_info.line_number = NEXT_LINE;
	success = QueryPerformanceFrequency(&large_integer);
	if (not success) {
		large_integer.QuadPart = 1;
		error_info.error = tick_count_error_resolution_cannot_be_retrieved;
		error_info.internal_error = (int64_t) GetLastError();
		tick_count_handle_error(&config, &error_info);
	} else if (large_integer.QuadPart <= 0) {
		const int64_t frequency = (int64_t) large_integer.QuadPart;
		large_integer.QuadPart = 1;
		error_info.error = tick_count_error_frequency_is_invalid;
		error_info.info_1 = frequency;
		tick_count_handle_error(&config, &error_info);
	}
	ticks_per_second = (int64_t) large_integer.QuadPart;
#endif
	assert(ticks_per_second > 0);
	return ticks_per_second;
}

int64_t tick_count_difference_in_microseconds_with_config(tick_count_config_type config, tick_count_interval_type interval)
{
	const int64_t second_to_microsecond = 1000000L;
	int64_t difference = 0, whole_seconds = 0, remaining_ticks = 0, time_difference = 0;
	tick_count_error_info_type error_info = {0};
	const bool overflow_checks_enabled = config.integer_overflow_checks_enabled;
	error_info.user_data = config.user_data;
	error_info.source_file = __FILE__;
	error_info.internal_error = 0;
	error_info.info_1 = 0;
	error_info.info_2 = 0;
	error_info.error = tick_count_error_none;
	error_info.line_number = NEXT_LINE;
	if (interval.frequency > 0) {
		if (not overflow_checks_enabled) {
			difference = interval.end_count - interval.start_count;
		} else {
			i64_result_type result = safer_i64_minus(interval.end_count, interval.start_count);
			error_info.line_number = PREVIOUS_LINE;
			if (result.error != integer_operation_error_none) {
				error_info.error = tick_count_error_integer_subtraction_overflow_occurred;
				error_info.info_1 = interval.end_count;
				error_info.info_2 = interval.start_count;
				tick_count_handle_error(&config, &error_info);
			}
			difference = result.value;
		}

		whole_seconds = difference / interval.frequency;
		remaining_ticks = difference % interval.frequency;

		if (not overflow_checks_enabled) {
			time_difference = whole_seconds * second_to_microsecond + (remaining_ticks * second_to_microsecond) / interval.frequency;
		} else {
			i64_result_type result = safer_i64_multiply(whole_seconds, second_to_microsecond);
			error_info.line_number = PREVIOUS_LINE;
			if (result.error == integer_operation_error_none) {
				const int64_t first_part = result.value;
				error_info.line_number = NEXT_LINE;
				result = safer_i64_multiply(remaining_ticks, second_to_microsecond);
				if (result.error == integer_operation_error_none) {
					const int64_t second_part = result.value / interval.frequency;
					error_info.line_number = NEXT_LINE;
					result = safer_i64_add(first_part, second_part);
					if (result.error != integer_operation_error_none) {
						error_info.error = tick_count_error_integer_addition_overflow_occurred;
						error_info.info_1 = first_part;
						error_info.info_2 = second_part;
						tick_count_handle_error(&config, &error_info);
					}
				} else {
					error_info.error = tick_count_error_integer_multiplication_overflow_occurred;
					error_info.info_1 = remaining_ticks;
					error_info.info_2 = second_to_microsecond;
					tick_count_handle_error(&config, &error_info);
				}
			} else {
				error_info.error = tick_count_error_integer_multiplication_overflow_occurred;
				error_info.info_1 = whole_seconds;
				error_info.info_2 = second_to_microsecond;
				tick_count_handle_error(&config, &error_info);
			}
			time_difference = result.value;
		}
	} else {
		error_info.error = tick_count_error_frequency_is_invalid;
		error_info.info_1 = interval.frequency;
		tick_count_handle_error(&config, &error_info);
	}
	return time_difference;
}

int64_t tick_count_difference_in_milliseconds_with_config(tick_count_config_type config, tick_count_interval_type interval)
{
	const int64_t second_to_millisecond = 1000;
	int64_t difference = 0, whole_seconds = 0, remaining_ticks = 0, time_difference = 0;
	tick_count_error_info_type error_info = {0};
	const bool overflow_checks_enabled = config.integer_overflow_checks_enabled;
	error_info.user_data = config.user_data;
	error_info.source_file = __FILE__;
	error_info.internal_error = 0;
	error_info.info_1 = 0;
	error_info.info_2 = 0;
	error_info.error = tick_count_error_none;
	error_info.line_number = NEXT_LINE;
	if (interval.frequency > 0) {
		if (not overflow_checks_enabled) {
			difference = interval.end_count - interval.start_count;
		} else {
			i64_result_type result = safer_i64_minus(interval.end_count, interval.start_count);
			error_info.line_number = PREVIOUS_LINE;
			if (result.error != integer_operation_error_none) {
				error_info.error = tick_count_error_integer_subtraction_overflow_occurred;
				error_info.info_1 = interval.end_count;
				error_info.info_2 = interval.start_count;
				tick_count_handle_error(&config, &error_info);
			}
			difference = result.value;
		}

		whole_seconds = difference / interval.frequency;
		remaining_ticks = difference % interval.frequency;

		if (not overflow_checks_enabled) {
			time_difference = whole_seconds * second_to_millisecond + (remaining_ticks * second_to_millisecond) / interval.frequency;
		} else {
			i64_result_type result = safer_i64_multiply(whole_seconds, second_to_millisecond);
			error_info.line_number = PREVIOUS_LINE;
			if (result.error == integer_operation_error_none) {
				const int64_t first_part = result.value;
				error_info.line_number = NEXT_LINE;
				result = safer_i64_multiply(remaining_ticks, second_to_millisecond);
				if (result.error == integer_operation_error_none) {
					const int64_t second_part = result.value / interval.frequency;
					error_info.line_number = NEXT_LINE;
					result = safer_i64_add(first_part, second_part);
					if (result.error != integer_operation_error_none) {
						error_info.error = tick_count_error_integer_addition_overflow_occurred;
						error_info.info_1 = first_part;
						error_info.info_2 = second_part;
						tick_count_handle_error(&config, &error_info);
					}
				} else {
					error_info.error = tick_count_error_integer_multiplication_overflow_occurred;
					error_info.info_1 = remaining_ticks;
					error_info.info_2 = second_to_millisecond;
					tick_count_handle_error(&config, &error_info);
				}
			} else {
				error_info.error = tick_count_error_integer_multiplication_overflow_occurred;
				error_info.info_1 = whole_seconds;
				error_info.info_2 = second_to_millisecond;
				tick_count_handle_error(&config, &error_info);
			}
			time_difference = result.value;
		}
	} else {
		error_info.error = tick_count_error_frequency_is_invalid;
		error_info.info_1 = interval.frequency;
		tick_count_handle_error(&config, &error_info);
	}
	return time_difference;
}

int64_t tick_count_difference_in_seconds_with_config(tick_count_config_type config, tick_count_interval_type interval)
{
	int64_t difference = 0, time_difference = 0;
	tick_count_error_info_type error_info = {0};
	const bool overflow_checks_enabled = config.integer_overflow_checks_enabled;
	error_info.user_data = config.user_data;
	error_info.source_file = __FILE__;
	error_info.internal_error = 0;
	error_info.info_1 = 0;
	error_info.info_2 = 0;
	error_info.error = tick_count_error_none;
	error_info.line_number = NEXT_LINE;
	if (interval.frequency > 0) {
		if (not overflow_checks_enabled) {
			difference = interval.end_count - interval.start_count;
		} else {
			i64_result_type result = safer_i64_minus(interval.end_count, interval.start_count);
			error_info.line_number = PREVIOUS_LINE;
			if (result.error != integer_operation_error_none) {
				error_info.error = tick_count_error_integer_subtraction_overflow_occurred;
				error_info.info_1 = interval.end_count;
				error_info.info_2 = interval.start_count;
				tick_count_handle_error(&config, &error_info);
			}
			difference = result.value;
		}
		time_difference = difference / interval.frequency;
	} else {
		error_info.error = tick_count_error_frequency_is_invalid;
		error_info.info_1 = interval.frequency;
		tick_count_handle_error(&config, &error_info);
	}
	return time_difference;
}

int64_t tick_count_now(void)
{
	const tick_count_config_type config = {0};
	return tick_count_now_with_config(config);
}

int64_t tick_count_per_second(void)
{
	const tick_count_config_type config = {0};
	return tick_count_per_second_with_config(config);
}

int64_t tick_count_difference_in_microseconds(int64_t start_count, int64_t end_count, int64_t ticks_per_second)
{
	const tick_count_config_type config = {0};
	tick_count_interval_type interval = {0};
	interval.frequency = ticks_per_second;
	interval.start_count = start_count;
	interval.end_count = end_count;
	return tick_count_difference_in_microseconds_with_config(config, interval);
}

int64_t tick_count_difference_in_milliseconds(int64_t start_count, int64_t end_count, int64_t ticks_per_second)
{
	const tick_count_config_type config = {0};
	tick_count_interval_type interval = {0};
	interval.frequency = ticks_per_second;
	interval.start_count = start_count;
	interval.end_count = end_count;
	return tick_count_difference_in_milliseconds_with_config(config, interval);
}

int64_t tick_count_difference_in_seconds(int64_t start_count, int64_t end_count, int64_t ticks_per_second)
{
	const tick_count_config_type config = {0};
	tick_count_interval_type interval = {0};
	interval.frequency = ticks_per_second;
	interval.start_count = start_count;
	interval.end_count = end_count;
	return tick_count_difference_in_seconds_with_config(config, interval);
}
