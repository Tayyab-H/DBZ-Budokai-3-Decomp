#include "m2c_prelude.h"

M2C_UNK FUN_002b6140();
u8 *allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
M2C_UNK register_tcb();
M2C_UNK start_scene_runtime_mode_task();
extern M2C_UNK D_0046EB60[];
extern M2C_UNK D_0046EB70[];
extern u8 *D_00470900;
extern s32 D_00470904;
extern void FUN_002b4a30();

void FUN_002b5330(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    if (D_00470904++ <= 0) {
        D_00470900 = allocate_pool_block(0x3D8, 0, D_0046EB60, 0x11C);
        memset_001258f8(D_00470900, 0, 0x3D8);
        *(s32 *)(D_00470900 + 0x38) = arg0;
        *(s32 *)(D_00470900 + 0x28) = arg2;
        *(s32 *)(D_00470900 + 0x3C) = arg3;
        *(s32 *)(D_00470900 + 0x44) = arg1;
        *(s32 *)(D_00470900 + 0x40) = arg4;
        start_scene_runtime_mode_task(arg0 + 0x10, 1, 0x11403000, 0);
        FUN_002b6140();
        *(s32 *)(D_00470900 + 0) = queue_file_read_by_id(0x10844, 0, 0);
        *(s32 *)(D_00470900 + 4) = queue_file_read_by_id(0x10845, 0, 0);
        register_tcb(&FUN_002b4a30, 0, arg0, 0x200, 0x400, D_0046EB70);
    }
}
