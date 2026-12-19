#ifndef DBZ_COMPILER_SWEEP_STDINT_H
#define DBZ_COMPILER_SWEEP_STDINT_H

typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef signed long long int64_t;
typedef unsigned long long uint64_t;
typedef unsigned int uintptr_t;
typedef int32_t intptr_t;

#define INT8_MAX 127
#define INT8_MIN (-128)
#define UINT8_MAX 0xffU
#define INT16_MAX 32767
#define INT16_MIN (-32768)
#define UINT16_MAX 0xffffU
#define INT32_MAX 2147483647
#define INT32_MIN (-2147483647 - 1)
#define UINT32_MAX 0xffffffffU
#define UINTPTR_MAX UINT32_MAX
#define UINT64_MAX 0xffffffffffffffffULL

#define INT8_C(value) value
#define UINT8_C(value) value##U
#define INT16_C(value) value
#define UINT16_C(value) value##U
#define INT32_C(value) value
#define UINT32_C(value) value##U
#define INT64_C(value) value##LL
#define UINT64_C(value) value##ULL

#endif
