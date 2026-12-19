#include "m2c_prelude.h"

typedef struct {
    u8 pad[0x5D];
    u8 flags;
    u8 pad2[0x120 - 0x5E];
    s32 value;
    s32 unk124;
    s32 zero128;
    s32 unk12C;
    s32 zero130;
    u8 pad3[0x150 - 0x134];
    s32 state;
    s32 unk154;
    s32 zero158;
    s32 mode;
} State;
extern State *D_004707E0;

void FUN_0026d570(s32 arg0)
{
    s32 *p;
    State *s = D_004707E0;
    s->zero130 = 0;
    p = &s->value;
    if (arg0 == 0) {
        p[0] = (D_004707E0->flags & 1) ? 0x13 : 0x17;
        p[2] = 0;
        s = D_004707E0;
        s->state = 0xC;
        s->mode = 1;
        s->zero158 = 0;
    } else {
        p[0] = (D_004707E0->flags & 1) ? 0x10 : 0x14;
        p[2] = 0;
        s = D_004707E0;
        s->state = (s->flags & 1) ? 0x12 : 0x16;
        s->mode = 0;
        s->zero158 = 0;
    }
}
