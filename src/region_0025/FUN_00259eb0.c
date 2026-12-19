#include "m2c_prelude.h"

s32 enqueue_render_graph_source_by_key();
M2C_UNK memset_001258f8();
u8 *register_tcb(void (*)(), s32, s32, s32, s32, void *);
M2C_UNK set_resource_translation_context();
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0058D4D0[];
extern u8 D_0046AE80[];
extern u8 D_0046AE90[];
extern void FUN_00259920();
extern void FUN_002599c0();

s32 FUN_00259eb0(s32 arg0, f32 fparg0)
{
    u8 **temp_s0;
    u8 *temp_v0;
    u8 *temp_v0_2;
    s32 temp_a0;
    u8 *temp_s1;
    s32 *temp_tbl;
    u8 *temp_s0_2;
    temp_s0 = &D_0058D4D0[arg0];
    temp_s1 = D_0046FDFC;
    if (*temp_s0 != 0) {
        return 0;
    }
    temp_v0 = register_tcb(&FUN_002599c0, 0, 0x5410, 0x1000, 0x02000000, D_0046AE80);
    *temp_s0 = temp_v0;
    temp_s0_2 = temp_v0 + 0x30;
    memset_001258f8(temp_s0_2, 0, 0x1C);
    *(s32 *)(temp_s0_2 + 0x14) = arg0;
    temp_a0 = *(s32 *)(temp_s1 + 0xE84);
    D_00470704 = temp_a0;
    D_0047070C = 0x04010000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04010000);
    D_00470238 = 0;
    temp_tbl = *(s32 **)(*(u8 **)(temp_s1 + 0xE88) + 0x14);
    *(s32 *)(temp_s0_2 + 0x18) = enqueue_render_graph_source_by_key(temp_tbl[arg0 & 1], 0x1000, 0x02000008, 0x3A30);
    *(f32 *)(temp_s0_2 + 0xC) = fparg0;
    temp_v0_2 = register_tcb(&FUN_00259920, 0, 0x3A30, 0x1000, 0x02000008, D_0046AE90);
    *(u8 **)temp_s0_2 = temp_v0_2;
    *(u8 **)(temp_v0_2 + 0x30) = temp_s0_2;
    return 1;
}
