#ifndef SAFER_C_LIBRARY_SIZEOF_ARRAY_H
#define SAFER_C_LIBRARY_SIZEOF_ARRAY_H

/*
SIZEOF_ARRAY(array) or sizeof_array(array):
Returns the number of elements in a fixed-size array.
WARNING: Only returns correct size values for true arrays, not pointers.
If you pass a pointer instead of an array in C, you will get incorrect results.
For C++11 or newer C++ standards, using sizeof_array(array) or SIZEOF_ARRAY(array) will result in a compile-time error if a pointer is passed to it.
 */

#ifdef SIZEOF_ARRAY
#error "SIZEOF_ARRAY has been defined and shall not be redefined."
#endif

#ifdef sizeof_array
#error "sizeof_array has been defined and shall not be redefined."
#endif

#ifndef __cplusplus

/** @brief Macro to determine the size of a one-dimensional array */
#define SIZEOF_ARRAY(ARRAY) ( sizeof(ARRAY) / sizeof((ARRAY)[0]) )

/** @brief Macro to determine the size of a one-dimensional array */
#define sizeof_array(array) SIZEOF_ARRAY(array)

#else

#if (__cplusplus >= 201103L)

#include <cstddef>
/** @brief C++11 function template to determine the size of a one-dimensional array */
template <typename T, std::size_t size>
constexpr std::size_t sizeof_array(T (&)[size]) {
	return size;
}

#else

/** @brief Macro to determine the size of a one-dimensional array (fallback approach) */
#define sizeof_array(array) ( sizeof(array) / sizeof((array)[0]) )

#endif

/** @brief Macro to determine the size of a one-dimensional array */
#define SIZEOF_ARRAY(array) sizeof_array(array)

#endif

#endif
