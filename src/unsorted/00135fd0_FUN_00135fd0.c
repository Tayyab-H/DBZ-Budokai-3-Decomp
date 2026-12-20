#include "m2c_prelude.h"

extern void emit_render_packet_state(s32);
extern const u128 D_0045F4E0;
extern u8 *D_00470228;
extern s32 D_00470290, D_00470294, D_00470298;
extern f32 D_0047CA90[], D_0047CA94[];

void FUN_00135fd0(const void *source_header, const f32 *xy, const void *source_quad,
                  const f32 *coords)
{
    u8 *packet;
    if (D_00470298 >= 0x13) {
        emit_render_packet_state(-1);
    }
    packet = D_00470228 - 0x10;
    {
        const void *header = source_header;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(header)
            sqc2 vf1, 0(packet)
        }
    }
    *(f32 *)(packet + 0x10) = xy[0] * D_0047CA90[0];
    *(f32 *)(packet + 0x14) = xy[1] * D_0047CA94[0];
    *(f32 *)(packet + 0x18) = 0.0f;
    *(f32 *)(packet + 0x1C) = 0.0f;
    {
        const void *quad = source_quad;
        u8 *payload = packet + 0x20;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(quad)
            sqc2 vf1, 0(payload)
        }
    }
    *(f32 *)(packet + 0x30) = coords[0];
    *(f32 *)(packet + 0x34) = coords[1];
    *(f32 *)(packet + 0x38) = 1.0f;
    *(f32 *)(packet + 0x3C) = 0.0f;
    *(f32 *)(packet + 0x40) = coords[2];
    *(f32 *)(packet + 0x44) = coords[3];
    *(f32 *)(packet + 0x48) = 1.0f;
    *(f32 *)(packet + 0x4C) = 0.0f;
    {
        u8 *trailer = packet + 0x50;
        const void *template_quad = &D_0045F4E0;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(template_quad)
            sqc2 vf1, 0(trailer)
        }
    }
    D_00470228 = packet + 0x60;
    D_00470290 += 5;
    D_00470294 += 5;
    D_00470298 += 1;
}
