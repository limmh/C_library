if (NOT DEFINED LIBRARY_C_STANDARD)
	message("LIBRARY_C_STANDARD is not defined.")
	set(LIBRARY_C_STANDARD "90")
	message("LIBRARY_C_STANDARD is defined as ${LIBRARY_C_STANDARD}.")
endif()

add_library(
	conversions STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/integer_to_string.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/integer_to_string.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/string_to_integer.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/string_to_integer.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/string_to_integer_error_codes.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/string_info_type.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/string_info_type.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/char_utils.h"
)
set_target_properties(
	conversions PROPERTIES
	C_STANDARD ${LIBRARY_C_STANDARD}
	C_STANDARD_REQUIRED YES
	C_EXTENSIONS YES
)
target_include_directories(
	conversions PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/../includes"
	"${CMAKE_CURRENT_SOURCE_DIR}/../safer_integer"
)
target_link_libraries(
	conversions
	safer_integer
)
