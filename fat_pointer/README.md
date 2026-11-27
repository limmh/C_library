# Fat Pointer API

A bounds-checked pointer wrapper for C.

## Overview

The Fat Pointer API provides a safer abstraction over raw C pointers by encapsulating:

- **Pointer to data**: The actual memory address
- **Capacity**: Maximum number of elements allowed
- **Size/Length**: Current number of valid elements
- **Element size**: Number of bytes per element

This enables bounds checking, range validation, and safer element access while maintaining a non-owning reference to external data.

## Key Features

- **Bounds checking**: Validates array access operations
- **Non-owning**: References external data without taking ownership
- **Support for contiguous data**: Works with any contiguous data type (arrays, buffers, etc.)
- **Error handling**: Explicit error codes for most operations
- **Debug support**: File and line number tracking for error reporting
- **No allocation**: Zero dynamic memory overhead
- **Customizable**: Each fat pointer can use its own error reporter and exception handler, with user data (see [Interface](#interface-error-reporter-exception-handler-and-user-data))

## Quick Start

```c
#include "fat_pointer.h"
#include "sizeof_array.h"
#include <stdio.h>

int main(void) {
    int buffer[100] = {0};
    int initial_size = 10;
    int new_values[] = {1, 2, 3};

    /* Create fat pointer (non-owning reference) */
    fat_pointer_type(int) ptr = fat_pointer_create(
        int,              /* Element type    */
        buffer,           /* Underlying data */
        100,              /* Capacity        */
        initial_size      /* Initial size    */
    );

    /* Access elements safely */
    fat_pointer_element(int, ptr, 0) = 42;

    /* Add more elements */
    fat_pointer_append_elements(int, ptr, new_values, sizeof_array(new_values));

    /* Query information */
    printf("Size: %zu\n", fat_pointer_size(ptr));
    printf("Capacity: %zu\n", fat_pointer_capacity(ptr));

    /* Clean up (optional) */
    fat_pointer_destroy(ptr);

    return 0;
}
```

---

## Error Handling

### Error Codes

```c
typedef enum fat_pointer_error_type {
    fat_pointer_error_none,                             // Success
    fat_pointer_error_null_pointer_exception,           // Null pointer passed
    fat_pointer_error_no_pointer,                       // Internal pointer issue
    fat_pointer_error_incorrect_capacity,               // Capacity mismatch
    fat_pointer_error_incorrect_element_size,           // Element size mismatch
    fat_pointer_error_index_out_of_range,               // Index out of bounds
    fat_pointer_error_element_size_mismatch,            // Type mismatch
    fat_pointer_error_addition_overflow_detected,       // Overflow in addition
    fat_pointer_error_multiplication_overflow_detected, // Overflow in multiplication
    fat_pointer_error_no_source_elements,               // Source buffer empty
    fat_pointer_error_no_enough_capacity,               // Insufficient capacity
    fat_pointer_error_too_many_elements_to_remove       // Remove count exceeds size
} fat_pointer_error_type;
```

### Interface: Error Reporter, Exception Handler and User Data

How errors are reported and handled is decided by an interface (`fat_pointer_interface_type`),
which is stored in every fat pointer (and in every copy of it). There are no global handlers,
so different parts of a program can use different policies, and a test can own its own context.

```c
typedef struct fat_pointer_interface_type {
    fat_pointer_exception_handler_type exception_handler;    /* optional, can be NULL */
    fat_pointer_error_reporting_handler_type error_reporter; /* optional, can be NULL */
    void *user_data;                                         /* optional, can be NULL */
} fat_pointer_interface_type;
```

Both handlers receive a `const fat_pointer_debug_info_type *` (valid only during the call), which contains
the error, the file name and line number of the caller, two additional values (`info_1` and `info_2`,
documented in `fat_pointer.h`) and the `user_data` of the interface.

```c
#include "fat_pointer.h"
#include <stdio.h>

typedef struct my_context_type {
    int number_of_errors;
} my_context_type;

static void my_error_reporter(const fat_pointer_debug_info_type *info) {
    my_context_type *context = (my_context_type*) info->user_data;
    context->number_of_errors++;
    fprintf(stderr, "Error in %s at line %d: %d\n",
        info->file_name, info->line_number, (int) info->error);
}

int main(void) {
    int buffer[4] = {0};
    my_context_type context = {0};
    fat_pointer_interface_type iface = {0}; /* no exception handler */
    iface.error_reporter = &my_error_reporter;
    iface.user_data = &context;

    /* The interface must have a longer lifetime than the fat pointer and its copies. */
    fat_pointer_type(int) fatptr = fat_pointer_create_with_interface(
        int, buffer, sizeof_array(buffer), 0U, iface
    );

    /* ... use the fat pointer ... */

    fat_pointer_destroy(fatptr); /* optional */
    return 0;
}
```

Rules:
- When an error is detected, the error reporter is called first and then the exception handler. A handler which is `NULL` is skipped.
- `fat_pointer_create` and `immutable_fat_pointer_create` use the default interface (`fat_pointer_default_interface()`):
  the default error reporter (`fat_pointer_default_error_reporter`, which writes to `stdout`), no exception handler and no user data.
  A fat pointer which has no interface (for example, one initialized with zeros) also uses the default interface.
- Functions which return an error code (adding, removing and resizing elements) return the code after the handlers return.
- Functions which have no valid value to return (creating a fat pointer and accessing an element)
  terminate the program (`exit(EXIT_FAILURE)`) if the exception handler returns or if there is none.
  An exception handler may leave the function by other means, e.g. `longjmp`.
- `fat_pointer_set_report_handler` and `fat_pointer_set_exception_handler` no longer exist.

### Exception Handler

```c
static void my_exception_handler(const fat_pointer_debug_info_type *info) {
    fprintf(stderr, "Fat pointer exception: %d\n", (int) info->error);
    exit(1);
}
```

An interface with this handler is used in the same way as above (`iface.exception_handler = &my_exception_handler;`).

---

## Usage Examples

### Example 1: Dynamic Array Wrapper

```c
#include "fat_pointer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    /* Allocate buffer */
    size_t i = 0;
    fat_pointer_type(int) fatptr = {0};
    int *buffer = malloc(sizeof(int) * 100);

    if (buffer == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    /* Create fat pointer (non-owning) */
    fatptr = fat_pointer_create(
        int, buffer, 100, 0
    );

    /* Add elements */
    for (i = 0; i < 10; ++i) {
        fat_pointer_append_element(int, fatptr, (int)i * 10);
    }

    /* Access elements */
    for (i = 0; i < fat_pointer_size(fatptr); ++i) {
        printf("%d ", fat_pointer_element(int, fatptr, i));
    }
    printf("\n");

    /* Clean up */
    fat_pointer_destroy(fatptr); /* safer, fat pointer is invalidated */
    free(buffer);

    return 0;
}
```

---

### Example 2: Stack-Based Buffer

```c
#include "fat_pointer.h"
#include "sizeof_array.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    /* read-only strings */
    const char *hello = "Hello";
    const char *world = "World";

    /* Stack-allocated buffer */
    char buffer[1024] = {0};
    
    /* Create fat pointer */
    fat_pointer_type(char) str = fat_pointer_create(
        char, buffer, sizeof_array(buffer), 0
    );
    
    /* Build string via fat pointer */
    fat_pointer_append_elements(char, str, hello, strlen(hello));
    fat_pointer_append_element(char, str, (char)' ');
    fat_pointer_append_elements(char, str, world, strlen(world));

    /* Print the string to the screen */
    printf("%s\n", &fat_pointer_element(char, str, 0U));

    fat_pointer_destroy(str);
    return 0;
}
```

---

### Example 3: Struct Array

```c
#include "fat_pointer.h"
#include "sizeof_array.h"
#include <stdio.h>

typedef struct person_type {
    int id;
    char name[32];
} person_type;

int main(void) {
    size_t i = 0;
    person_type people[50] = {{0, {0}}};
    person_type alice = {1, "Alice"};
    person_type bob = {2, "Bob"};

    /* Create fat pointer */
    fat_pointer_type(person_type) roster = fat_pointer_create(
        person_type, people, sizeof_array(people), 0
    );

    /* Add people */
    fat_pointer_append_element(person_type, roster, alice);
    fat_pointer_append_element(person_type, roster, bob);

    /* Access */
    for (i = 0, size = fat_pointer_size(roster); i < size; ++i) {
        person_type *p = fat_pointer_element_ptr(person_type, roster, i);
        printf("%d: %s\n", p->id, p->name);
    }

    fat_pointer_destroy(roster); /* optional */
    return 0;
}
```

---

### Example 4: Error Handling

```c
#include "fat_pointer.h"
#include "sizeof_array.h"
#include <stdio.h>

int main(void) {
    int buffer[10] = {0};
    fat_pointer_type(int) fatptr = fat_pointer_create(
        int, buffer, sizeof_array(buffer), sizeof_array(buffer)
    );

    /* Try to append an element */
    fat_pointer_error_type error = fat_pointer_append_element(int, fatptr, 42);
    if (error != fat_pointer_error_none) {
        printf("Operation failed with error: %d\n", error); 
        switch (error) {
        case fat_pointer_error_no_enough_capacity:
            printf("Buffer is full\n");
            break;
        default:
            printf("Another error\n");
        }
    }
    
    fat_pointer_destroy(fatptr); /* optional */
    return 0;
}
```

---

## Performance

- **Memory overhead**: 20 bytes (32-bit systems) or 40 bytes (64-bit systems) per fat pointer
- **Access time**: O(1) for all operations
- **Creation time**: O(1)
- **Element access**: Direct memory access, no indirection
- **Bounds checking**: Minimal overhead

---

## Limitations

- **Non-owning**: Caller must manage underlying data lifetime
- **Fixed capacity**: Cannot exceed initial capacity
- **Type safety**: Runtime check of element size
- **No reallocation**: Cannot grow beyond capacity
- **Manual management**: User handles allocation and deallocation for arrays being referenced

---

## Use Cases

**Suitable for:**
- Wrapping stack-allocated buffers with bounds checking
- Non-owning array references
- Safer iteration over contiguous data
- Temporary array views
- Checked element access without dynamic allocation

**Not suitable for:**
- Owning data collections
- Dynamic sizing beyond capacity
- Ownership transfer
- Long-term data storage

---

## License

MIT License
