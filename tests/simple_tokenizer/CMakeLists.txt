if (NOT DEFINED LIBRARY_C_STANDARD)
	message("LIBRARY_C_STANDARD was not defined for simple_tokenizer.")
	set(LIBRARY_C_STANDARD "90")
	message("LIBRARY_C_STANDARD is defined as ${LIBRARY_C_STANDARD}.")
endif()

add_executable(
	simple_tokenizer_tests
	"${CMAKE_CURRENT_SOURCE_DIR}/simple_tokenizer_tests.c"
)
set_target_properties(
	simple_tokenizer_tests PROPERTIES
	C_STANDARD ${LIBRARY_C_STANDARD}
	C_STANDARD_REQUIRED YES
	C_EXTENSIONS NO
)
target_include_directories(
	simple_tokenizer_tests PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/../../simple_tokenizer"
	"${CMAKE_CURRENT_SOURCE_DIR}/../../includes"
	"${CMAKE_CURRENT_SOURCE_DIR}/../../unit_testing")
target_link_libraries(
	simple_tokenizer_tests
	simple_tokenizer
	unit_testing
)
add_test(
	NAME simple_tokenizer_tests
	COMMAND $<TARGET_FILE:simple_tokenizer_tests>
)
set_tests_properties(
	simple_tokenizer_tests
	PROPERTIES
	WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
	LABELS "unit"
	TIMEOUT 1
)
