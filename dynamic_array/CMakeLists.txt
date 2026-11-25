if (NOT DEFINED LIBRARY_C_STANDARD)
	message("LIBRARY_C_STANDARD is not defined for dynamic_array.")
	set(LIBRARY_C_STANDARD "90")
	message("LIBRARY_C_STANDARD is defined as ${LIBRARY_C_STANDARD}.")
endif()

# library 1
add_library(
	dynamic_array STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array_interface_impl.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array_interface.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_string.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_string.h"
)
target_compile_options(
	dynamic_array PRIVATE
	-DNDEBUG
)
set_target_properties(
	dynamic_array PROPERTIES
	C_STANDARD ${LIBRARY_C_STANDARD}
	C_STANDARD_REQUIRED YES
	C_EXTENSIONS NO
)
target_include_directories(
	dynamic_array PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/../includes"
	"${CMAKE_CURRENT_SOURCE_DIR}/../safer_integer"
)
target_link_libraries(
	dynamic_array
	safer_integer
)

# library 2
add_library(
	dynamic_array_debug STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array_interface_impl.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array_interface.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_string.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_string.h"
)
target_compile_options(
	dynamic_array_debug PRIVATE
	-DDYNAMIC_ARRAY_NO_RUNTIME_CHECKS
)
set_target_properties(
	dynamic_array_debug PROPERTIES
	C_STANDARD ${LIBRARY_C_STANDARD}
	C_STANDARD_REQUIRED YES
	C_EXTENSIONS NO
)
target_include_directories(
	dynamic_array_debug PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/../includes"
	"${CMAKE_CURRENT_SOURCE_DIR}/../safer_integer"
)
target_link_libraries(
	dynamic_array_debug
	safer_integer
)

# library 3
add_library(
	dynamic_array_unsafe STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array_interface_impl.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array_interface.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_string.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_string.h"
)
target_compile_options(
	dynamic_array_unsafe PRIVATE
	-DNDEBUG
	-DDYNAMIC_ARRAY_NO_RUNTIME_CHECKS
)
set_target_properties(
	dynamic_array_unsafe PROPERTIES
	C_STANDARD ${LIBRARY_C_STANDARD}
	C_STANDARD_REQUIRED YES
	C_EXTENSIONS NO
)
target_include_directories(
	dynamic_array_unsafe PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/../includes"
	"${CMAKE_CURRENT_SOURCE_DIR}/../safer_integer"
)
target_link_libraries(
	dynamic_array_unsafe
	safer_integer
)

# helper library
add_library(
	static_pool STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/static_pool.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/static_pool.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array_interface_impl.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_array_interface.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_string.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/dynamic_string.h"
)
set_target_properties(
	static_pool PROPERTIES
	C_STANDARD ${LIBRARY_C_STANDARD}
	C_STANDARD_REQUIRED YES
	C_EXTENSIONS NO
)
target_include_directories(
	static_pool PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/../includes"
)
