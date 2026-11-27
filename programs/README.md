# Sample Programs

This directory contains the sample programs registered as executable targets by `programs/CMakeLists.txt`.
Each target is compiled using the C standard selected by `PROGRAM_C_STANDARD` (C99 by default, or C11 by default with MSVC).
Compiler extensions are disabled.

## Build

Configure and build from the repository root:

```sh
cmake -S . -B build
cmake --build build --target binary_viewer byte_writer evaluate_expression find_substring program_parameters
```

The targets link to the library modules listed below.
CMake builds those dependencies as part of the target build.

## Programs

| program | what it does | APIs used |
|---|---|---|
| `binary_viewer` | Reads one or more files and prints their contents as hexadecimal bytes alongside printable character representations. | Dynamic array API |
| `byte_writer` | Accepts hexadecimal text in its command-line arguments, prompts for an output path, and writes the decoded bytes to that file. Whitespaces are ignored. The presence of invalid characters or an odd number of hexadecimal digits prevents writing. | Dynamic array API, fixed-width integer types |
| `evaluate_expression` | Tokenizes, checks, and evaluates arithmetic expressions containing `+`, `-`, `*`, `/`, and parentheses. Supports integer and decimal values, reports expression errors, and prints the result when evaluation succeeds. | Dynamic array and dynamic string APIs, simple tokenizer, safer fixed-width integer arithmetic |
| `find_substring` | Searches a string for every occurrence of a non-empty substring and reports the 1-based byte positions. Overlapping matches are included. | String reference API, dynamic array API |
| `program_parameters` | Prints each command-line argument with its 1-based parameter number, assembling the output before writing it. | Dynamic string API, integer-to-string conversion API |
