if (NOT DEFINED LIBRARY_C_STANDARD)
	message("LIBRARY_C_STANDARD is not defined.")
	set(LIBRARY_C_STANDARD "90")
	message("LIBRARY_C_STANDARD is defined as ${LIBRARY_C_STANDARD}.")
endif()

add_library(
	io STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/keyboard_input.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/keyboard_input.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/sleep.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/sleep.h"
)
set_target_properties(
	io PROPERTIES
	C_STANDARD ${LIBRARY_C_STANDARD}
	C_STANDARD_REQUIRED YES
	C_EXTENSIONS YES
)
target_include_directories(
	io PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/../includes"
)
