if (NOT DEFINED LIBRARY_C_STANDARD)
	message("LIBRARY_C_STANDARD was not defined for safer_integer.")
	set(LIBRARY_C_STANDARD "90")
	message("LIBRARY_C_STANDARD is defined as ${LIBRARY_C_STANDARD}.")
endif()

add_library(
	safer_integer STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_fixed_width_integers.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_fixed_width_integers.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/debug_mode_integer.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/debug_mode_integer.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer_conversion.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer_conversion.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_fixed_width_integer_conversion.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_fixed_width_integer_conversion.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer_math.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer_math.h"
)
set_target_properties(
	safer_integer PROPERTIES
	C_STANDARD ${LIBRARY_C_STANDARD}
	C_STANDARD_REQUIRED YES
	C_EXTENSIONS YES
)
target_include_directories(
	safer_integer PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/../includes"
)

add_library(
	safer_integer_where_char_is_unsigned STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_fixed_width_integers.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_fixed_width_integers.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/debug_mode_integer.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/debug_mode_integer.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer_conversion.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer_conversion.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_fixed_width_integer_conversion.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_fixed_width_integer_conversion.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer_math.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/safer_integer_math.h"
)
set_target_properties(
	safer_integer_where_char_is_unsigned PROPERTIES
	C_STANDARD ${LIBRARY_C_STANDARD}
	C_STANDARD_REQUIRED YES
	C_EXTENSIONS YES
)
target_include_directories(
	safer_integer_where_char_is_unsigned PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/../includes"
	"${CMAKE_CURRENT_SOURCE_DIR}/../unit_testing"
)
if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang|AppleClang|IntelLLVM|XLClang|IBMClang")
	target_compile_options(
		safer_integer_where_char_is_unsigned PRIVATE
		"-funsigned-char"
	)
elseif(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
	target_compile_options(
		safer_integer_where_char_is_unsigned PRIVATE
		"/J"
	)
endif()
target_include_directories(
	safer_integer_where_char_is_unsigned PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/../includes"
)
