#ifndef DBZ_COMPILER_SWEEP_STDBOOL_H
#define DBZ_COMPILER_SWEEP_STDBOOL_H

/* Minimal C89-compatible boolean shim for MWCC releases without stdbool.h. */
typedef unsigned char bool;
#define true 1
#define false 0

#endif
