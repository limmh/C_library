#include "integer_to_string.h"
#include "dynamic_string.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	if (argc < 2) {
		return 0;
	}

	const int32_t base = 10;
	const char *prefix = "parameter";
	i32string_type i32string = {0};
	const size_t prefix_length = strlen(prefix);
	dynamic_string_type dyn_str = dynamic_string_create("", 0U);

	for (int index = 1; index < argc; ++index) {
		if (index > 1) {
			dynamic_string_append(dyn_str, "\n", 1U);
		}

		i32string = i32_to_i32string((int32_t) index, base, (uint32_t) int_to_string_option_default);
		dynamic_string_append(dyn_str, prefix, prefix_length);
		dynamic_string_append(dyn_str, " ", 1U);
		dynamic_string_append(dyn_str, i32string.content, strlen(i32string.content));
		dynamic_string_append(dyn_str, ": ", 2U);
		assert(argv[index] != NULL);
		dynamic_string_append(dyn_str, argv[index], strlen(argv[index]));
	}

	assert(dynamic_string_char(dyn_str, 0U) == prefix[0]);
	printf("%s\n", dynamic_string_cstring(dyn_str));
	dynamic_string_delete(dyn_str);

	return 0;
}
