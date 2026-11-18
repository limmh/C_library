#ifndef SAFER_C_LIBRARY_FAT_POINTER_H
#define SAFER_C_LIBRARY_FAT_POINTER_H

#include <assert.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @brief opaque fat pointer */
typedef struct fat_pointer_type_
{
	size_t do_not_access_directly[5];
} fat_pointer_type_;

/** @brief For type annotation, 'element_type' is the type of each element being referenced */
#define fat_pointer_type(element_type) fat_pointer_type_

/** @brief opaque fat pointer for immutable data */
typedef struct immutable_fat_pointer_type_
{
	size_t do_not_access_directly[5];
} immutable_fat_pointer_type_;

/** @brief For type annotation, 'element_type' is the type of each element being referenced */
#define immutable_fat_pointer_type(element_type) immutable_fat_pointer_type_

/** @brief Error codes */
typedef enum fat_pointer_error_type
{
	fat_pointer_error_none = 0,
	fat_pointer_error_null_pointer_exception,
	fat_pointer_error_no_pointer,
	fat_pointer_error_incorrect_capacity,
	fat_pointer_error_incorrect_element_size,
	fat_pointer_error_index_out_of_range,
	fat_pointer_error_element_size_mismatch,
	fat_pointer_error_addition_overflow_detected,
	fat_pointer_error_multiplication_overflow_detected,
	fat_pointer_error_no_source_elements,
	fat_pointer_error_no_enough_capacity,
	fat_pointer_error_too_many_elements_to_remove
} fat_pointer_error_type;

/**
 * @brief Debug info
 *
 * Errors and additional debug info:
 * 1.  fat_pointer_error_none: no additional info (info_1 == 0, info_2 == 0)
 * 2.  fat_pointer_error_null_pointer_exception: no additional info
 * 3.  fat_pointer_error_no_pointer: no additional info
 * 4.  fat_pointer_error_incorrect_capacity: info_1 == capacity, info_2 == number of valid elements
 * 5.  fat_pointer_error_incorrect_element_size: info_1 == element size
 * 6.  fat_pointer_error_index_out_of_range: info_1 == index, info_2 == number of valid elements
 * 7.  fat_pointer_error_element_size_mismatch: info_1 == internal element size, info_2 == external element size
 * 8.  fat_pointer_error_addition_overflow_detected: info_1 == operand 1, info_2 == operand 2
 * 9.  fat_pointer_error_multiplication_overflow_detected: info_1 == operand 1, info_2 == operand 2
 * 10. fat_pointer_error_no_source_elements: no additional info
 * 11. fat_pointer_error_no_enough_capacity: info_1 == final number of elements, info_2 == capacity
 * 12. fat_pointer_error_too_many_elements_to_remove: info_1 == number of elements to remove, info_2 == number of elements available
 */
typedef struct fat_pointer_debug_info_type
{
	void *user_data; /* optional, can be NULL (the user data of the interface) */
	const char *file_name; /* source file which called the function */
	size_t info_1;
	size_t info_2;
	int line_number; /* line number in the source file which called the function */
	fat_pointer_error_type error;
} fat_pointer_debug_info_type;

/**
 * @brief Error reporting handler type
 * @param [in] debug_info Debug information (the pointer is valid only during the call)
 */
typedef void (*fat_pointer_error_reporting_handler_type)(const fat_pointer_debug_info_type *debug_info);

/**
 * @brief Exception handler type
 * @param [in] debug_info Debug information (the pointer is valid only during the call)
 */
typedef void (*fat_pointer_exception_handler_type)(const fat_pointer_debug_info_type *debug_info);

/**
 * @brief Fat pointer interface type
 *
 * An interface decides how the errors detected by the fat pointers which refer to it are reported and handled.
 * When an error is detected, the error reporter is called first and then the exception handler.
 * Functions which have no valid value to return (creating a fat pointer and accessing an element)
 * terminate the program if the exception handler returns or if there is no exception handler.
 * A handler may leave the function by other means, e.g. longjmp.
 *
 * The interface MUST have a longer lifetime than every fat pointer (including copies) which refers to it.
 */
typedef struct fat_pointer_interface_type
{
	fat_pointer_exception_handler_type exception_handler; /* optional, can be NULL */
	fat_pointer_error_reporting_handler_type error_reporter; /* optional, can be NULL */
	void *user_data; /* optional, can be NULL, passed to the handlers via the debug info */
} fat_pointer_interface_type;

/**
 * @brief The default error reporting function, which writes a description of the error to stdout
 * @param [in] debug_info Debug information
 */
void fat_pointer_default_error_reporter(const fat_pointer_debug_info_type *debug_info);

/**
 * @brief Returns the default fat pointer interface (default error reporter, no exception handler, no user data)
 * @return const fat_pointer_interface_type * A pointer to the default interface object
 */
const fat_pointer_interface_type *fat_pointer_default_interface(void);

/**
 * @brief Creates an opaque fat pointer from a non-owning pointer and other parameters.
 * @param [in] ptr The non-owning pointer (MUST NOT be NULL)
 * @param [in] capacity The maximum number of elements allowed (MUST NOT exceed the actual number of elements)
 * @param [in] initial_size The initial length (MUST NOT exceed the capacity)
 * @param [in] element_size The size of each element (MUST NOT be zero)
 * @param [in] fatptr_interface The interface used by the fat pointer. If it is NULL, the default interface is used.
 *             The interface MUST have a longer lifetime than the fat pointer.
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return fat_pointer_type_ An opaque fat pointer of type fat_pointer_type_.
 */
fat_pointer_type_
fat_pointer_create_(void *ptr, size_t capacity, size_t initial_size, size_t element_size, const fat_pointer_interface_type *fatptr_interface, const char *file_name, int line_number);

/**
 * @brief Macro to create an opaque fat pointer from a non-owning pointer and other parameters
 * @param [in] type Type of each element
 * @param [in] ptr The non-owning pointer (MUST NOT be NULL)
 * @param [in] capacity The maximum number of elements allowed (MUST NOT exceed the actual number of elements)
 * @param [in] initial_length The initial length (MUST NOT exceed the capacity)
 * @return fat_pointer_type_ An opaque fat pointer of type fat_pointer_type_.
 */
#define fat_pointer_create(type, ptr, capacity, initial_length) \
	( assert(sizeof(type) == sizeof(*(ptr))), fat_pointer_create_(ptr, capacity, initial_length, sizeof(type), fat_pointer_default_interface(), __FILE__, __LINE__) )

/**
 * @brief Macro to create an opaque fat pointer which uses a custom interface
 * @param [in] type Type of each element
 * @param [in] ptr The non-owning pointer (MUST NOT be NULL)
 * @param [in] capacity The maximum number of elements allowed (MUST NOT exceed the actual number of elements)
 * @param [in] initial_length The initial length (MUST NOT exceed the capacity)
 * @param [in] fatptr_interface An instance of fat pointer interface (NOT a pointer), which MUST have a longer lifetime than the fat pointer
 * @return fat_pointer_type_ An opaque fat pointer of type fat_pointer_type_.
 */
#define fat_pointer_create_with_interface(type, ptr, capacity, initial_length, fatptr_interface) \
	( assert(sizeof(type) == sizeof(*(ptr))), fat_pointer_create_(ptr, capacity, initial_length, sizeof(type), &(fatptr_interface), __FILE__, __LINE__) )

/**
 * @brief Creates an opaque fat pointer from a non-owning pointer and other parameters.
 * @param [in] ptr The non-owning pointer (MUST NOT be NULL)
 * @param [in] capacity The maximum number of elements allowed (MUST NOT exceed the actual number of elements)
 * @param [in] initial_size The initial length (MUST NOT exceed the capacity)
 * @param [in] element_size The size of each element (MUST NOT be zero)
 * @param [in] fatptr_interface The interface used by the fat pointer. If it is NULL, the default interface is used.
 *             The interface MUST have a longer lifetime than the fat pointer.
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return immutable_fat_pointer_type_ An immutable opaque fat pointer of type immutable_fat_pointer_type_.
 */
immutable_fat_pointer_type_
immutable_fat_pointer_create_(const void* ptr, size_t capacity, size_t initial_size, size_t element_size, const fat_pointer_interface_type *fatptr_interface, const char* file_name, int line_number);

/**
 * @brief Macro to create an immutable opaque fat pointer from a non-owning pointer and other parameters
 * @param [in] type Type of each element
 * @param [in] ptr The non-owning pointer (MUST NOT be NULL)
 * @param [in] capacity The maximum number of elements allowed (MUST NOT exceed the actual number of elements)
 * @param [in] initial_length The initial length (MUST NOT exceed the capacity)
 * @return immutable_fat_pointer_type_ An immutable opaque fat pointer of type immutable_fat_pointer_type_.
 */
#define immutable_fat_pointer_create(type, ptr, capacity, initial_length) \
	( assert(sizeof(type) == sizeof(*(ptr))), immutable_fat_pointer_create_(ptr, capacity, initial_length, sizeof(type), fat_pointer_default_interface(), __FILE__, __LINE__) )

/**
 * @brief Macro to create an immutable opaque fat pointer which uses a custom interface
 * @param [in] type Type of each element
 * @param [in] ptr The non-owning pointer (MUST NOT be NULL)
 * @param [in] capacity The maximum number of elements allowed (MUST NOT exceed the actual number of elements)
 * @param [in] initial_length The initial length (MUST NOT exceed the capacity)
 * @param [in] fatptr_interface An instance of fat pointer interface (NOT a pointer), which MUST have a longer lifetime than the fat pointer
 * @return immutable_fat_pointer_type_ An immutable opaque fat pointer of type immutable_fat_pointer_type_.
 */
#define immutable_fat_pointer_create_with_interface(type, ptr, capacity, initial_length, fatptr_interface) \
	( assert(sizeof(type) == sizeof(*(ptr))), immutable_fat_pointer_create_(ptr, capacity, initial_length, sizeof(type), &(fatptr_interface), __FILE__, __LINE__) )

/**
 * @brief Destroys a fat pointer without modifying the data it references.
 * @param [in, out] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 */
void fat_pointer_destroy_(fat_pointer_type_ *fatptr, const char *file_name, int line_number);

/**
 * @brief Macro to destroy a fat pointer without modifying the data it references
 * @param [in, out] fatptr Opaque fat pointer instance
 */
#define fat_pointer_destroy(fatptr) fat_pointer_destroy_(&(fatptr), __FILE__, __LINE__)

/**
 * @brief Destroys an immutable fat pointer without modifying the data it references.
 * @param [in, out] fatptr Opaque immutable fat pointer (MUST NOT be NULL)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 */
void immutable_fat_pointer_destroy_(immutable_fat_pointer_type_* fatptr, const char* file_name, int line_number);

/**
 * @brief Macro to destroy an immutable fat pointer without modifying the data it references
 * @param [in, out] fatptr Opaque immutable fat pointer instance
 */
#define immutable_fat_pointer_destroy(fatptr) immutable_fat_pointer_destroy_(&(fatptr), __FILE__, __LINE__)

/**
 * @brief Zeros all the valid elements referenced by a fat pointer
 * @param [in, out] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 */
void fat_pointer_zero_(fat_pointer_type_ *fatptr, const char *file_name, int line_number);

/**
 * @brief Macro to zero all the valid elements referenced by a fat pointer
 * @param [in, out] fatptr Opaque fat pointer instance
 */
#define fat_pointer_zero(fatptr) fat_pointer_zero_(&(fatptr), __FILE__, __LINE__)

/**
 * @brief Returns the maximum number of elements referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return size_t Maximum number of elements allowed
 */
size_t fat_pointer_capacity_(const fat_pointer_type_ *fatptr, const char *file_name, int line_number);

/**
 * @brief Macro to determine the maximum number of elements referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer instance
 * @return size_t Maximum number of elements allowed
 */
#define fat_pointer_capacity(fatptr) fat_pointer_capacity_(&(fatptr), __FILE__, __LINE__)

/**
 * @brief Returns the maximum number of elements referenced by an opaque immutable fat pointer
 * @param [in, out] fatptr Opaque immutable fat pointer (MUST NOT be NULL)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return size_t Maximum number of elements allowed
 */
size_t immutable_fat_pointer_capacity_(const immutable_fat_pointer_type_* fatptr, const char* file_name, int line_number);

/**
 * @brief Macro to determine the maximum number of elements referenced by an opaque immutable fat pointer
 * @param [in, out] fatptr Opaque immutable fat pointer instance
 * @return size_t Maximum number of elements allowed
 */
#define immutable_fat_pointer_capacity(fatptr) immutable_fat_pointer_capacity_(&(fatptr), __FILE__, __LINE__)

/**
 * @brief Returns the number of valid elements referenced by an opaque fat pointer
 *
 * May not be the same as the maximum number of elements
 *
 * @param [in, out] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return size_t The number of valid elements, i.e. elements in use
 */
size_t fat_pointer_size_(const fat_pointer_type_ *fatptr, const char *file_name, int line_number);

/**
 * @brief Macro to determine the number of valid elements referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer instance
 * @return size_t The number of valid elements, i.e. elements in use
 */
#define fat_pointer_size(fatptr) fat_pointer_size_(&(fatptr), __FILE__, __LINE__)

/** @brief The same as fat_pointer_size */
#define fat_pointer_length(fatptr) fat_pointer_size(fatptr)

/**
 * @brief Returns the number of valid elements referenced by an opaque immutable fat pointer
 *
 * May not be the same as the maximum mumber of elements
 *
 * @param [in, out] fatptr Opaque immutable fat pointer (MUST NOT be NULL)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return size_t The number of valid elements, i.e. elements in use
 */
size_t immutable_fat_pointer_size_(const immutable_fat_pointer_type_* fatptr, const char* file_name, int line_number);

/**
 * @brief Macro to determine the number of valid elements referenced by an opaque immutable fat pointer
 * @param [in, out] fatptr Opaque immutable fat pointer instance
 * @return size_t The number of valid elements, i.e. elements in use
 */
#define immutable_fat_pointer_size(fatptr) immutable_fat_pointer_size_(&(fatptr), __FILE__, __LINE__)

/** @brief The same as immutable_fat_pointer_size */
#define immutable_fat_pointer_length(fatptr) immutable_fat_pointer_size(fatptr)

/**
 * @brief Returns the size of each element referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return size_t The size of each element
 */
size_t fat_pointer_element_size_(const fat_pointer_type_ *fatptr, const char *file_name, int line_number);

/**
 * @brief Macro to determine the size of each element referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer instance
 * @return size_t The size of each element
 */
#define fat_pointer_element_size(fatptr) fat_pointer_element_size_(&(fatptr), __FILE__, __LINE__)

/**
 * @brief Returns the size of each element referenced by an opaque immutable fat pointer
 * @param [in, out] fatptr Opaque immutable fat pointer (MUST NOT be NULL)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return size_t The size of each element
 */
size_t immutable_fat_pointer_element_size_(const immutable_fat_pointer_type_* fatptr, const char* file_name, int line_number);

/**
 * @brief Macro to determine the size of each element referenced by an opaque immutable fat pointer
 * @param [in, out] fatptr Opaque immutable fat pointer instance
 * @return size_t The size of each element
 */
#define immutable_fat_pointer_element_size(fatptr) immutable_fat_pointer_element_size_(&(fatptr), __FILE__, __LINE__)

/**
 * @brief Returns the address of an element referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @param [in] index The index of an element (MUST NOT exceed the number of valid elements (elements in use)
 * @param [in] element_size The size of each element (MUST match the element size specified when the fat pointer was first initialized)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number : The line number of the source file at which the function is called. For debugging purpose.
 * @return void * A void pointer referring to an element referenced by the fat pointer
 *
 * Note: DO NOT call the function directly but use the provided function macros for element access.
 */
void *fat_pointer_element_ptr_(
	const fat_pointer_type_ *fatptr,
	size_t index,
	size_t element_size,
	const char *file_name,
	int line_number
);

/**
 * @brief Macro to access an element via a pointer
 * @param [in] type Type of each element
 * @param [in] fatptr Opaque fat pointer instance
 * @param [in] index Index of the element
 * @return type * Pointer to the element
 */
#define fat_pointer_element_ptr(type, fatptr, index) \
	( (type*) fat_pointer_element_ptr_(&(fatptr), index, sizeof(type), __FILE__, __LINE__) )


/**
 * @brief Macro to access the element as an lvalue, so that the element can be modified
 * @param [in] type Type of each element
 * @param [in] fatptr Opaque fat pointer instance
 * @param [in] index Index of the element
 * @return type lvalue of the element
 */
#define fat_pointer_element(type, fatptr, index) \
	(*fat_pointer_element_ptr(type, fatptr, index))

/**
 * @brief Returns the address of an element referenced by an opaque immutable fat pointer
 * @param [in, out] fatptr Opaque immutable fat pointer (MUST NOT be NULL)
 * @param [in] index The index of an element (MUST NOT exceed the number of valid elements (elements in use)
 * @param [in] element_size The size of each element (MUST match the element size specified when the fat pointer was first initialized)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number : The line number of the source file at which the function is called. For debugging purpose.
 * @return const void * A const void pointer referring to an element referenced by the fat pointer
 *
 * Note: DO NOT call the function directly but use the provided function macros for element access.
 */
const void* immutable_fat_pointer_element_ptr_(const immutable_fat_pointer_type_* fatptr, size_t index, size_t element_size, const char* file_name, int line_number);

/**
 * @brief Macro to access an element via a pointer
 * @param [in] type Type of each element
 * @param [in] fatptr Opaque immutable fat pointer instance
 * @param [in] index Index of the element
 * @return const type * Pointer to the element
 */
#define immutable_fat_pointer_element_ptr(type, fatptr, index) \
	( (const type*) immutable_fat_pointer_element_ptr_(&(fatptr), index, sizeof(type), __FILE__, __LINE__) )

/**
 * @brief Macro to access the element as a const lvalue
 * @param [in] type Type of each element
 * @param [in] fatptr Opaque immutable fat pointer instance
 * @param [in] index Index of the element
 * @return const type lvalue of the element
 */
#define immutable_fat_pointer_element(type, fatptr, index) \
	(*immutable_fat_pointer_element_ptr(type, fatptr, index))

/**
 * @brief Adds elements to the array referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @param [in] index The index to insert elements. (index + number of elements to be inserted) must not exceed the actual capacity.
 * @param [in] ptr_to_first_element A pointer to the first element in the source buffer to be copied
 * @param [in] number_of_elements The number of elements to be copied from the source buffer.
 * @param [in] element_size The size of each element (MUST match the element size specified when the fat pointer was first initialized)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return fat_pointer_error_type Error code
 *
 * Notes:
 * - DO NOT call the function directly but use the provided function macros.
 * - If there is an error, the insertion operation WILL NOT be performed.
 */
fat_pointer_error_type
fat_pointer_add_elements_at_index_(
	fat_pointer_type_ *fatptr,
	size_t index,
	const void *ptr_to_first_element,
	size_t number_of_elements,
	size_t element_size,
	const char *file_name,
	int line_number
);

/**
 * @brief Macro to add elements to the array referenced by an opaque fat pointer
 * @param [in] type Type of each element
 * @param [in, out] fatptr Opaque fat pointer instance
 * @param [in] index The index to insert elements
 * @param [in] elements A pointer to the first element in the source buffer to be copied
 * @param [in] element_count The number of elements to be copied from the source buffer
 * @return fat_pointer_error_type Error code
 */
#define fat_pointer_add_elements_at_index(type, fatptr, index, elements, element_count) \
	fat_pointer_add_elements_at_index_(&(fatptr), index, elements, element_count, sizeof((elements)[0]), __FILE__, __LINE__)

/**
 * @brief Macro to add an element to the array referenced by an opaque fat pointer
 * @param [in] type Type of each element
 * @param [in, out] fatptr Opaque fat pointer instance
 * @param [in] index The index to insert elements
 * @param [in] element An element instance
 * @return fat_pointer_error_type Error code
 */
#define fat_pointer_add_element_at_index(type, fatptr, index, element) \
	fat_pointer_add_elements_at_index_(&(fatptr), index, &(element), 1U, sizeof(element), __FILE__, __LINE__)

/**
 * @brief Macro to append elements to the array referenced by an opaque fat pointer
 * @param [in] type Type of each element
 * @param [in, out] fatptr Opaque fat pointer instance
 * @param [in] elements A pointer to the first element in the source buffer to be copied
 * @param [in] element_count The number of elements to be copied from the source buffer
 * @return fat_pointer_error_type Error code
 */
#define fat_pointer_append_elements(type, fatptr, elements, element_count) \
	fat_pointer_add_elements_at_index_(&(fatptr), fat_pointer_length(fatptr), elements, element_count, sizeof((elements)[0]), __FILE__, __LINE__)

/**
 * @brief Macro to append an element to the array referenced by an opaque fat pointer
 * @param [in] type Type of each element
 * @param [in, out] fatptr Opaque fat pointer instance
 * @param [in] element An element instance
 * @return fat_pointer_error_type Error code
 */
#define fat_pointer_append_element(type, fatptr, element) \
	fat_pointer_add_elements_at_index_(&(fatptr), fat_pointer_length(fatptr), &(element), 1U, sizeof(element), __FILE__, __LINE__)

/**
 * @brief The same as fat_pointer_append_element
 */
#define fat_pointer_push_back(type, fatptr, element)  fat_pointer_append_element(type, fatptr, element)

/**
 * @brief Removes elements from the array referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @param [in] index The index of the first element to be removed (MUST NOT exceed the number of valid elements)
 * @param [out] output_buffer A pointer to the first element of the destination buffer (Optional, can be NULL)
 * @param [in] number_of_elements The number of elements to be removed
 *             (MUST NOT exceed the number of elements between index and the final element or the maximum number of elements of the output buffer)
 * @param [in] element_size The size of each element (MUST match the element size specified when the fat pointer was first initialized)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number The line number of the source file at which the function is called. For debugging purpose.
 * @return fat_pointer_error_type Error code
 *
 * Notes:
 * - DO NOT call the function directly but use the provided function macros.
 * - If there is an error, the removal operation WILL NOT be performed.
 */
fat_pointer_error_type
fat_pointer_remove_elements_starting_from_index_(
	fat_pointer_type_ *fatptr,
	size_t index,
	void *output_buffer,
	size_t number_of_elements,
	size_t element_size,
	const char *file_name,
	int line_number
);

/**
 * @brief Macro to remove elements from the array referenced by an opaque fat pointer
 * @param [in] type Type of each element
 * @param [in, out] fatptr Opaque fat pointer instance
 * @param [in] index The index of the first element to be removed
 * @param [in] number_of_elements The number of elements to be removed
 * @return fat_pointer_error_type Error code
 */
#define fat_pointer_remove_elements_starting_from_index(type, fatptr, index, number_of_elements) \
	fat_pointer_remove_elements_starting_from_index_(&(fatptr), index, NULL, number_of_elements, sizeof(type), __FILE__, __LINE__)

/**
 * @brief Macro to move elements from the array referenced by an opaque fat pointer to another buffer
 * @param [in] type Type of each element
 * @param [in, out] fatptr Opaque fat pointer instance
 * @param [in] index The index of the first element to be removed
 * @param [out] buffer A pointer to the first element of the destination buffer
 * @param [in] number_of_elements The number of elements to be removed
 * @return fat_pointer_error_type Error code
 */
#define fat_pointer_move_elements_starting_from_index_to_buffer(type, fatptr, index, buffer, number_of_elements) \
	fat_pointer_remove_elements_starting_from_index_(&(fatptr), index, buffer, number_of_elements, sizeof((buffer)[0]), __FILE__, __LINE__)

/**
 * @brief Macro to remove an element from the array referenced by an opaque fat pointer
 * @param [in] type Type of each element
 * @param [in, out] fatptr Opaque fat pointer instance
 * @param [in] index The index of the first element to be removed
 * @return fat_pointer_error_type Error code
 */
#define fat_pointer_remove_element_at_index(type, fatptr, index) \
	fat_pointer_remove_elements_starting_from_index_(&(fatptr), index, NULL, 1U, sizeof(type), __FILE__, __LINE__)

/**
 * @brief Macro to move the last element from the array referenced by an opaque fat pointer to a variable
 * @param [in] type Type of each element
 * @param [in, out] fatptr Opaque fat pointer instance
 * @return fat_pointer_error_type Error code
 */
#define fat_pointer_pop_back(type, fatptr, variable) \
	( \
		assert(fat_pointer_length(fatptr) >= 1U), \
		fat_pointer_remove_elements_starting_from_index_(&(fatptr), (fat_pointer_length(fatptr) - 1U), &(variable), 1U, \
			sizeof(variable), __FILE__, __LINE__) \
	)

/**
 * @brief Resizes the array referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @param [in] new_size The new number of valid elements (elements in use) (MUST NOT exceed the maximum number of elements of the output buffer)
 * @param [in] file_name The name or path of the source file which calls the function, For debugging purpose.
 * @param [in] line_number : The line number of the source file at which the function is called. For debugging purpose.
 * @return fat_pointer_error_type Error code
 *
 * Notes:
 * - DO NOT call the function directly but use the provided function macro.
 * - If there is an error, the resize operation WILL NOT be performed.
 */
fat_pointer_error_type
fat_pointer_resize_(
	fat_pointer_type_ *fatptr,
	size_t new_size,
	const char *file_name,
	int line_number
);

/**
 * @brief Macro to resize the array referenced by an opaque fat pointer
 * @param [in, out] fatptr Opaque fat pointer instance
 * @param [in] new_size New number of elements
 * @return fat_pointer_error_type Error code
 */
#define fat_pointer_resize(fatptr, new_size) \
	fat_pointer_resize_(&(fatptr), new_size, __FILE__, __LINE__)

/**
 * @brief Obtains the interface used by a fat pointer
 * @param [in] fatptr Opaque fat pointer (MUST NOT be NULL)
 * @return const dynamic_array_interface_type* Pointer to the interface
 */
const fat_pointer_interface_type* fat_pointer_get_interface(const fat_pointer_type_* fatptr);

#ifdef __cplusplus
}
#endif

#endif
