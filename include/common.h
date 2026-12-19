/* Common types for matched source files (MWCC PS2, EE ABI: int/long 32-bit, long long 64-bit). */
#ifndef DBZ_COMMON_H
#define DBZ_COMMON_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
#ifdef __MWERKS__
typedef __int128 s128; /* EE 128-bit GPR value: lq/sq */
typedef unsigned __int128 u128;
#else
typedef int s128 __attribute__((mode(TI))); /* EE-GCC spelling */
typedef unsigned int u128 __attribute__((mode(TI)));
#endif
typedef float f32;
typedef double f64;

#ifndef NULL
#define NULL ((void *)0)
#endif

#endif
