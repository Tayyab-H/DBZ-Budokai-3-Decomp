#include "m2c_prelude.h"
M2C_UNK collect_render_node_graph();
s32 register_tcb();
M2C_UNK retire_tcb_record();
extern u8 *D_004708B4;
extern void FUN_0028ea80();
extern void FUN_0029a1c0();
extern u8 D_0046BB80[];
extern u8 D_0046BB90[];
extern u8 D_0046BBA0[];
void FUN_0029aac0(s32 arg0, s32 arg1, s8 arg2)
{
s32 temp_a0;
s32 temp_a0_2;
s32 i;
s32 offset;
s32 j;
s32 offset2;
i = 3;
offset = 12;
*(s8 *)(D_004708B4 + 0x1BC) = arg2;
*(s32 *)(D_004708B4 + 0x1C0) = arg0;
*(s32 *)(D_004708B4 + 0x1C4) = arg1;
*(s8 *)(D_004708B4 + 0x1BE) = 0;
*(s8 *)(D_004708B4 + 0x1BD) = 0;
do {
temp_a0 = *(s32 *)(D_004708B4 + offset + 0x20);
if (temp_a0 != 0) {
retire_tcb_record(temp_a0);
*(s32 *)(D_004708B4 + offset + 0x20) = 0;
}
i++;
offset += 4;
} while (i <= 13);
offset = 1;
i = 4;
do {
temp_a0_2 = *(s32 *)(D_004708B4 + i + 0x68);
if (temp_a0_2 != 0) {
collect_render_node_graph(temp_a0_2, 1);
*(s32 *)(D_004708B4 + i + 0x68) = 0;
}
offset++;
i += 4;
} while (offset <= 8);
*(s32 *)(D_004708B4 + 0x2C) = register_tcb(&FUN_0029a1c0, 0, arg0, 2, arg1, D_0046BB80);
*(s32 *)(D_004708B4 + 0x34) = register_tcb(&FUN_0028ea80, 0, arg0 + 5, 2, arg1, D_0046BB90);
*(s32 *)(D_004708B4 + 0x54) = register_tcb(&FUN_0028ea80, 0, arg0 + 13, 2, arg1, D_0046BBA0);
}
