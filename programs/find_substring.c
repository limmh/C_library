#include "dynamic_array.h"
#include "inline_or_static.h"
#include "string_reference.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

INLINE_OR_STATIC void print_byte_pattern(const void *byte_pattern, size_t length)
{
	assert(byte_pattern != NULL);
	const unsigned char *bytes = (unsigned char*) byte_pattern;
	for (size_t i = 0U; i < length; ++i)
		printf("%02x ", bytes[i]);
}

int main(int argc, char **argv)
{
	if (argc != 3) {
		fprintf(stderr, "Usage: %s \"string\" \"substring pattern\"\n", argv[0]);
		return 1;
	}

	const_stringref_type stringref = string_to_const_stringref(argv[1], strlen(argv[1]));
	const_stringref_type partial_stringref = stringref;
	const_stringref_type substringref = string_to_const_stringref(argv[2], strlen(argv[2]));

	if (substringref.length == 0U) {
		fprintf(stderr, "The substring pattern must not be empty.\n");
		return 2;
	}

	size_t last_index = 0U;
	dynamic_array_type(size_t) indices = dynamic_array_create(size_t, 0U);

	for (;;) {
		const size_t index = const_stringref_find_first(partial_stringref, substringref);
		if (index != stringref_invalid_index()) {
			partial_stringref.string += (index + 1U);
			partial_stringref.length -= (index + 1U);
			last_index += index;
			dynamic_array_append_element(size_t, indices, last_index);
			++last_index;
		} else {
			break;
		}
	}

	printf("String in bytes:\n");
	print_byte_pattern(stringref.string, stringref.length);
	printf("\n");
	printf("Substring pattern in bytes:\n");
	print_byte_pattern(substringref.string, substringref.length);
	printf("\n");

	const size_t number_of_matches = dynamic_array_size(indices);
	if (number_of_matches == 0U) {
		printf("No instances found.\n");
	} else if (number_of_matches == 1U) {
		printf("Found %zu instance at byte position %zu.\n",
			number_of_matches, dynamic_array_element(size_t, indices, 0U) + 1U);
	} else {
		printf("Found %zu instances at byte positions ", number_of_matches);
		for (size_t i = 0U; i < number_of_matches; ++i) {
			const size_t position = dynamic_array_element(size_t, indices, i) + 1U;
			if ((i + 1) == number_of_matches) {
				printf(" and %zu.", position);
			} else if (i > 0U) {
				printf(", %zu", position);
			} else {
				printf("%zu", position);
			}
		}
		printf("\n");
	}

	dynamic_array_delete(indices);
	return 0;
}
