#include "m2c_prelude.h"

typedef struct {
    u64 lo;
    u64 hi;
} vu128;

M2C_UNK FUN_0012f2c0();
void emit_tiled_quad_packet(s32 a0, void *a1, s32 a2, s32 a3, float f, s32 a5);
M2C_UNK queue_zbuf_register_update();
extern vu128 D_004312E0;
extern void *D_00470570;

void FUN_001afd60(void) {
    vu128 sp10;

    if (M2C_FIELD(D_00470570, s8 *, 0x8975) != 1) {
        if (M2C_FIELD(D_00470570, s32 *, 0x88F8) == 0) {
            sp10 = D_004312E0;
            queue_zbuf_register_update(2, 1);
            emit_tiled_quad_packet(0x900, &sp10, -1, 0x44, 0.0f, 0);
            queue_zbuf_register_update(2, 0);
        }
        FUN_0012f2c0();
    }
}
