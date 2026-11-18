#ifndef SAFER_C_LIBRARY_TICK_COUNT_H
#define SAFER_C_LIBRARY_TICK_COUNT_H

#include "Boolean_type.h"
#include "fixed_width_integer_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief tick count errors */
typedef enum tick_count_error_type {
	tick_count_error_none = 0,
	tick_count_error_tick_count_cannot_be_retrieved,
	tick_count_error_resolution_cannot_be_retrieved,
	tick_count_error_resolution_is_invalid,
	tick_count_error_frequency_is_invalid,
	tick_count_error_integer_addition_overflow_occurred,
	tick_count_error_integer_subtraction_overflow_occurred,
	tick_count_error_integer_multiplication_overflow_occurred
} tick_count_error_type;

/**
 * @brief tick count error information
 * Errors and debug info:
 * 1. tick_count_error_none: no debug info
 * 2. tick_count_error_tick_count_cannot_be_retrieved: info_1 == 0, info_2 == 0
 * 3. tick_count_error_resolution_cannot_be_retrieved: info_1 == 0, info_2 == 0
 * 4. tick_count_error_resolution_is_invalid: info_1 == resolution, info_2 == 0
 * 5. tick_count_error_frequency_is_invalid: info_1 == frequency, info_2 == 0
 * 6. tick_count_error_integer_addition_overflow_occurred: info_1 == operand_1, info_2 == operand 2
 * 7. tick_count_error_integer_subtraction_overflow_occurred: info_1 == operand 1, info_2 == operand 2
 * 8. tick_count_error_integer_multiplication_overflow_occurred: info_1 == operand 1, info_2 == operand 2
 */
typedef struct tick_count_error_info_type {
	void *user_data; /* optional, can be NULL */
	const char *source_file;
	int64_t internal_error;
	int64_t info_1;
	int64_t info_2;
	int line_number;
	tick_count_error_type error;
} tick_count_error_info_type;

/** @brief tick count error handler */
typedef void (*tick_count_error_handler_type)(const tick_count_error_info_type* error_info);

/** @brief tick count configuration */
typedef struct tick_count_config_type {
	void *user_data; /* optional, can be NULL */
	tick_count_error_handler_type error_handler; /* optional, can be NULL */
	bool integer_overflow_checks_enabled;
} tick_count_config_type;

/** @brief tick count interval */
typedef struct tick_count_interval_type {
	int64_t frequency; /* the same as ticks per second */
	int64_t start_count;
	int64_t end_count;
} tick_count_interval_type;

/**
 * @brief Returns the current tick count with the specified configuration.
 * The tick count is OS specific and should not be used as time in applications directly.
 * The difference between two tick count values can be used to determine the elapsed time.
 * @param [in] config The tick count configuration
 * @return int64_t
 */
int64_t tick_count_now_with_config(tick_count_config_type config);

/**
 * @brief Returns the tick count per second, i.e. frequency, with the specified configuration.
 * The value is also OS specific.
 * @param [in] config The tick count configuration
 * @return int64_t
 */
int64_t tick_count_per_second_with_config(tick_count_config_type config);

/**
 * @brief Returns the time difference between two tick count values in microseconds with the specified configuration and interval.
 * @param [in] config The tick count configuration
 * @param [in] interval The tick count interval
 * @return int64_t
 */
int64_t tick_count_difference_in_microseconds_with_config(tick_count_config_type config, tick_count_interval_type interval);

/**
 * @brief Returns the time difference between two tick count values in milliseconds with the specified configuration and interval.
 * @param [in] config The tick count configuration
 * @param [in] interval The tick count interval
 * @return int64_t
 */
int64_t tick_count_difference_in_milliseconds_with_config(tick_count_config_type config, tick_count_interval_type interval);

/**
 * @brief Returns the time difference between two tick count values in seconds with the specified configuration and interval.
 * @param [in] config The tick count configuration
 * @param [in] interval The tick count interval
 * @return int64_t
 */
int64_t tick_count_difference_in_seconds_with_config(tick_count_config_type config, tick_count_interval_type interval);

/**
 * @brief Returns the current tick count (without any error handling).
 * The tick count is OS specific and should not be used as time in applications directly.
 * The difference between two tick count values can be used to determine the elapsed time.
 * @return int64_t
 */
int64_t tick_count_now(void);

/**
 * @brief Returns the tick count per second, i.e. frequency (without any error handling).
 * The value is also OS specific.
 * @return int64_t
 */
int64_t tick_count_per_second(void);

/**
 * @brief Returns the time difference between two tick count values in microseconds (without any error handling).
 * @param [in] start_count The starting tick count
 * @param [in] end_count The final tick count
 * @param [in] ticks_per_second The number of ticks per second (frequency)
 * @return int64_t
 */
int64_t tick_count_difference_in_microseconds(int64_t start_count, int64_t end_count, int64_t ticks_per_second);

/**
 * @brief Returns the time difference between two tick count values in milliseconds (without any error handling).
 * @param [in] start_count The starting tick count
 * @param [in] end_count The final tick count
 * @param [in] ticks_per_second The number of ticks per second (frequency)
 * @return int64_t
 */
int64_t tick_count_difference_in_milliseconds(int64_t start_count, int64_t end_count, int64_t ticks_per_second);

/**
 * @brief Returns the time difference between two tick count values in seconds (without any error handling).
 * @param [in] start_count The starting tick count
 * @param [in] end_count The final tick count
 * @param [in] ticks_per_second The number of ticks per second (frequency)
 * @return int64_t
 */
int64_t tick_count_difference_in_seconds(int64_t start_count, int64_t end_count, int64_t ticks_per_second);

#ifdef __cplusplus
}
#endif

#endif
