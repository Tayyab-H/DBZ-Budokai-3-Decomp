#include "m2c_prelude.h"

void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
s32 FUN_0022bf80(s32);
typedef struct { s128 words; } Block;
void FUN_0028ee90(void *, void *, void *, void *, Block *, s32, s32, s32);
void FUN_002b5fd0(s64, s32);
void collect_render_node_graph(s32, s32);
void retire_tcb_record(s32);
extern Block D_00455E50[];
extern u8 *D_00470910;
extern u8 D_00492FCE[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
extern s32 D_0051144C[];
extern s32 D_005116E8[];
extern void FUN_002bb650();

void FUN_002bb890(u8 *arg0)
{
    Block sp20;
    u16 flags;
    s32 callback;
    if (FUN_0022bf80(*(s32 *)(D_00470910 + 0x1D8)) == 0xFF) {
        flags = *(u16 *)(D_00492FCE + *D_004B4B63 * 0xB8);
        if (flags & 1) {
            FUN_002b5fd0((s64)0x200000 << 32, (1 << *D_004B4B63) & 0xFF);
        } else if (flags & 0x5000) {
            FUN_00143f20(0, 0, *D_004E0614);
            if (*D_004E0614 > 0.0f)
                FUN_00143d60(0, 0, 5, 0);
            *D_0051144C |= 1 << *D_005116E8;
            sp20 = *D_00455E50;
            FUN_0028ee90(D_00470910 + 0x38, D_00470910 + 0x14C,
                D_00470910 + 0x158, D_00470910 + 0x168, &sp20,
                *(s32 *)(D_00470910 + 0x274), *(s32 *)(D_00470910 + 0x278), 0x600000);
            if (*(s32 *)(D_00470910 + 0x1DC)) {
                collect_render_node_graph(*(s32 *)(D_00470910 + 0x1DC), 1);
                *(s32 *)(D_00470910 + 0x1DC) = 0;
            }
            if (*(s32 *)(D_00470910 + 0xC8)) {
                retire_tcb_record(*(s32 *)(D_00470910 + 0xC8));
                *(s32 *)(D_00470910 + 0xC8) = 0;
            }
            retire_tcb_record(*(s32 *)(D_00470910 + 0x148));
            *(s32 *)(D_00470910 + 0x148) = 0;
            callback = (&FUN_002bb650 == 0) ? 0 : (s32)&FUN_002bb650;
            *(s32 *)(arg0 + 0x1C) = callback;
        }
    }
}
