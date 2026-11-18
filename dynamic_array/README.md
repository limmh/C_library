# Dynamic Arrays and Dynamic Strings

A generic dynamic array and dynamic string API in plain C.

## Overview

The API provides an opaque, type-agnostic dynamic array container and a dynamic string container,
supporting safe memory management, extensible error reporting, custom memory allocators, and a comprehensive set of macros for ease of use.
The API is designed for safety and correctness, suitable for user-mode applications.

## Features

- The API provides bounds checks to prevent out-of-bounds access and other runtime checks.
- Support for custom allocators.
- Customizable exception handling and error reporting or logging.

## Usage Examples

```c
#include "dynamic_array.h"
#include <stdio.h>

int main(void)
{
    size_t i = 0U, length = 0U;
    dynamic_array_type(int) integers = dynamic_array_create(int, 0);                /* Create a dynamic integer array with no elements */
    dynamic_array_append_element(int, integers, 42);                                /* Append an element */
    dynamic_array_append_element(int, integers, 1);                                 /* Append another element */
    dynamic_array_append_element(int, integers, -10);                               /* Append another element */
    for (i = 0U, length = dynamic_array_length(integers); i < length;  ++i) {
        const int value = dynamic_array_element(int, integers, i);                  /* Access an element */
        printf("%d\n", value);
    }
    dynamic_array_delete(integers);                                                 /* Clean up */
    return 0;
}
```

```c
#include "dynamic_string.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc >= 2) {
        int i = 0;
        const char *separator = ", ";
        const size_t separator_length = strlen(separator);
        dynamic_string_type str = dynamic_string_create(argv[1], strlen(argv[1]));
        for (i = 2; i < argc; ++i) {
            dynamic_string_append(str, separator, separator_length);
            dynamic_string_append(str, argv[i], strlen(argv[i]));
        }
        printf("%s\n", dynamic_string_cstring(str));
        dynamic_string_delete(str);
    }
    return 0;
}
```

## Data Types

- `dynamic_array_type(element_type)`: Opaque dynamic array type (use in variable declarations).
- `dynamic_array_interface_type`: Per-instance policy: allocator, exception handler, error reporter and an optional `user_data` pointer.
- `dynamic_array_error_type`: Enum of error codes (for error reporting and debugging).
- `dynamic_array_debug_info_type`: Carries the error code, the caller's file and line, the library's file and line, struct sizes, `info_1`, `info_2` (error-specific values) and the interface's `user_data` for diagnostics.
- `dynamic_string_type`: Opaque dynamic string type

## Function-like Macros

- Creation: `dynamic_array_create(element_type, size)`, `dynamic_array_create_with_interface(element_type, size, dynarray_interface)`, and the `_empty` and `_from_source` variants (each with a `_with_interface` form)
- Interface: `dynamic_array_get_interface(array)`
- Cleanup: `dynamic_array_delete(array)`
- Element access: `dynamic_array_element(element_type, array, index)`
- Adding/removing elements: `dynamic_array_append_element`, `dynamic_array_add_element_at_index`, `dynamic_array_remove_element_at_index`, etc.
- Resizing: `dynamic_array_resize(array, new_size)`
- Capacity and size: `dynamic_array_capacity(array)`, `dynamic_array_size(array)` (also `dynamic_array_length`)
- Diagnostics: `dynamic_array_check(array)`

Dynamic strings have a similar set of macros (`dynamic_string_create`, `dynamic_string_create_with_interface`, `dynamic_string_append`, `dynamic_string_cstring`, etc.).
Macro parameters named `array` or `dynstring` take the container variable itself, not a pointer.

## Error Handling

Error handling is configured per instance through a `dynamic_array_interface_type`. Different arrays can use different allocators, handlers and `user_data`.

```c
static void my_reporter(const dynamic_array_debug_info_type *debug_info)
{
    my_logger_type *logger = (my_logger_type*) debug_info->user_data;
    my_log(logger, debug_info->file_name, debug_info->line_number, (int) debug_info->error);
}

static my_logger_type logger;
static dynamic_array_interface_type dynarray_interface;      /* must outlive every array which uses it */

int main(void) {
    dynamic_array_type(int) numbers = {0};

    dynarray_interface = *dynamic_array_default_interface();
    dynarray_interface.error_reporter = my_reporter;
    dynarray_interface.user_data = &logger;
    numbers = dynamic_array_create_with_interface(int, 0, dynarray_interface);

   /* ... */
}
```

- Pass the interface variable itself (not a pointer) to the `_with_interface` macros. The array stores its address, so the interface must outlive the array.
- `dynamic_array_create` and the other plain macros use `dynamic_array_default_interface()`.
- When an error is detected, the error reporter is called first, then the exception handler. Either can be NULL.
- Both functions receive a `const dynamic_array_debug_info_type *`, which is valid only during the call. Copy what you need to keep.
- The default exception handler calls `exit(EXIT_FAILURE)`. If the exception handler is NULL or returns, the failing call returns to its caller, so only do this if the code can cope with a failed operation. A handler may also leave with `longjmp`.
- `info_1` and `info_2` depend on the error. See the explanation in `dynamic_array_interface.h`.
- The default reporter and exception handler can be left out of the build by defining `DYNAMIC_ARRAY_INTERFACE_NO_DEFAULT_ERROR_REPORTER_IMPLEMENTATION` and `DYNAMIC_ARRAY_INTERFACE_NO_DEFAULT_EXCEPTION_HANDLER_IMPLEMENTATION` when compiling `dynamic_array_interface_impl.c`.
- The parameter is named `dynarray_interface` because `<windows.h>` defines `interface` as a macro.

## Unit Tests

Unit tests are available. Refer to the unit tests for more examples.

## Compatibility

- C89 and newer C standards.

## License

MIT License
