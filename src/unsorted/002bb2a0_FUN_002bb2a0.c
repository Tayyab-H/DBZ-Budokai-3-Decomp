#include "common.h"

typedef union {
    s128 aligned;
    f32 xyzw[4];
} PacketVector;

typedef struct {
    f32 pairs[7][2];
} Offsets;

extern const PacketVector D_00455E60;
extern const PacketVector D_00455E70;
extern const Offsets D_00455E80;
extern u8 *D_00470910;
extern void FUN_00136870(s32, s32, const f32 *, s32, s32, s32);
extern void FUN_001363d0(s32, s32, const f32 *, s32);
extern void append_vu_transform_packet(const f32 *);
extern void flush_render_packet_batch(void);

typedef struct tcb_record tcb_record;

void FUN_002bb2a0(tcb_record *task)
{
    PacketVector vertices[7];
    PacketVector initial, outline;
    Offsets offsets;
    u8 *node;
    const f32 *origin;
    s32 i;

    (void)task;
    initial = D_00455E60;
    outline = D_00455E70;
    offsets = D_00455E80;

    node = *(u8 **)(D_00470910 + 0x14C);
    node = *(u8 **)(node + 0x1C);
    node = *(u8 **)(node + 0x18);
    node = *(u8 **)(node + 4);
    origin = *(const f32 * const *)(node + 0x1C);

    FUN_00136870(2, 0x900, initial.xyzw, -1, 0x44, 0);
    append_vu_transform_packet(origin);
    for (i = 0; i < 7; ++i) {
        s32 index;
        f32 value;
        {
            f32 *destination = vertices[i].xyzw;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(origin)
                sqc2 vf1, 0(destination)
            }
        }
        {
            u8 *owner = D_00470910;
            index = i % 7;
            value = (f32)((const s32 *)(owner + 0x29C))[index];
        }
        if (!(value <= 20.0f)) value = 20.0f;
        if (value < 0.0f) value = 0.0f;
        vertices[i].xyzw[0] += value * offsets.pairs[index][0] / 20.0f;
        vertices[i].xyzw[1] += value * offsets.pairs[index][1] / 20.0f;
        append_vu_transform_packet(vertices[i].xyzw);
    }
    append_vu_transform_packet(vertices[0].xyzw);
    flush_render_packet_batch();
    FUN_001363d0(1, 0x100, outline.xyzw, 0x44);
    for (i = 0; i < 7; ++i) {
        append_vu_transform_packet(vertices[i].xyzw);
    }
    append_vu_transform_packet(vertices[0].xyzw);
    flush_render_packet_batch();
}
