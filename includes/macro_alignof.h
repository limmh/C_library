#ifndef SAFER_C_LIBRARY_MACRO_ALIGNOF_H
#define SAFER_C_LIBRARY_MACRO_ALIGNOF_H

#ifdef ALIGNOF
#error "ALIGNOF has been defined and shall not be redefined."
#endif

/** @brief Determines the alignment of a data typedef */

#if defined( __cplusplus) && (__cplusplus >= 201103L)

#define ALIGNOF(TYPE) alignof(TYPE)

#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)

#include <stdalign.h>
#define ALIGNOF(TYPE) alignof(TYPE)

#else

#include <stddef.h>

#if ! defined(__cplusplus)
#define ALIGNOF(TYPE) offsetof(struct {char ch; TYPE data;}, data)
#else
namespace safer_c_library {
template<typename T>
struct alignof_helper {
	char ch;
	T data;
};
}
#define ALIGNOF(TYPE) offsetof(safer_c_library::alignof_helper<TYPE>, data)
#endif

#endif

#endif
