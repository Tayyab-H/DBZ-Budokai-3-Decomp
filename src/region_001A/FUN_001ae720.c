#include "m2c_prelude.h"
typedef struct {
    s32 mask;
    s32 pad;
    s16 values[4];
} Packet;
extern void dispatch_character_operation_callback(s32, Packet *);
extern void (*D_004682F0[])(void);
typedef struct {
    u8 pad0[0x88D8];
    s32 count;
    u8 pad1[0x14];
    f32 step;
    u8 pad2[0x18];
    f32 time;
    f32 previous;
} State;
extern State *D_00470570;

void FUN_001ae720(void)
{
    Packet packet;
    s32 i;
    State *temp_s0 = D_00470570;
    if (!(*(f32 *)((u8 *)temp_s0 + 0x890C) <= 0.0f)) {
        packet.mask = 0;
        for (i = 0; i < temp_s0->count; i++) {
            packet.mask |= 1 << i;
            packet.values[i] = 1;
        }
        dispatch_character_operation_callback(0, &packet);
    }
    *(f32 *)((u8 *)D_00470570 + 0x8910) = *(f32 *)((u8 *)D_00470570 + 0x890C);
    *(f32 *)((u8 *)D_00470570 + 0x890C) = *(f32 *)((u8 *)D_00470570 + 0x890C) + *(f32 *)((u8 *)D_00470570 + 0x88F0);
    if (!(*(f32 *)((u8 *)D_00470570 + 0x890C) <= 100000000.0f)) {
        *(f32 *)((u8 *)D_00470570 + 0x8910) = 0.0f;
        *(f32 *)((u8 *)D_00470570 + 0x890C) = *(f32 *)((u8 *)D_00470570 + 0x88F0);
    }
    if (!(*(f32 *)((u8 *)temp_s0 + 0x890C) < 120.0f)) {
        D_004682F0[0]();
    }
}
