#include "m2c_prelude.h"
#include <math.h>
static inline float sqrt_v(float x) { float r; /* EE FPU sqrt primitive */ asm volatile { sqrt.s r, x } return r; }
typedef struct { u8 padding[0x2C]; const f32 *input; u8 pad30[0x10]; f32 result; } ScalarCommand;
s32 FUN_001cb2e0(void *owner, ScalarCommand *command)
{
    command->result = sqrt_v(*command->input);
    return 1;
}
