#include "m2c_prelude.h"

typedef struct CachedRenderSlot CachedRenderSlot;
typedef struct RenderExtensionPacket RenderExtensionPacket;
typedef void (*PreSubmitHook)(u8 *, CachedRenderSlot *, s32);

extern u8 *D_00470228, *D_00470278, *D_0047027C, *D_00470280, *D_00470284, *D_0047028C;
extern u32 D_0046FD18, D_0046FD20, D_00470238, D_00470250, D_00470254;
extern u32 D_0047025C, D_00470260, D_00470264, D_00470270, D_00470274;
extern u32 D_00470288, D_00470290, D_00470294, D_00470298, D_0047029C;
extern f32 D_0046FD28, D_0046FD2C, D_0046FD30, D_00470258;
extern u8 D_00459200[], D_00459210[], D_00459390[];
typedef struct { f32 values[4]; } RenderQuad __attribute__((aligned(16)));
typedef struct { f32 row[4][4]; } RenderMatrix __attribute__((aligned(16)));
extern PreSubmitHook D_0047CAA4[];
extern const u64 D_003F01C0[];
extern const f32 D_003F01E0[], D_003F01E4[], D_003F01E8[], D_003F01EC[];

extern void flush_render_packet_batch(void);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void invert_affine_matrix_or_current_vu_transform(const void *);
extern f32 normalize_vector3_in_place(f32 *);
extern void append_cached_render_state_packet(u8 **, s32, u32);
extern s32 get_or_update_render_resource_state(u32, s32, s32, s32, CachedRenderSlot **, RenderExtensionPacket *);

#define WORD(p,o) (*(u32 *)((p)+(o)))
#define DWRD(p,o) (*(u64 *)((p)+(o)))
#define QWRD(p,o) (*(u128 *)((p)+(o)))
#define FLOAT(p,o) (*(f32 *)((p)+(o)))
#define REF_TAG(offset) do { \
    WORD(write,0) = 0x50000000; \
    WORD(write,4) = WORD((u8 *)resource,(offset)); \
    WORD(write,8) = 0; \
    WORD(write,12) = 0; \
} while (0)

void FUN_00134690(u32 marker, u32 state, const f32 *tint, s32 resource_id,
                  u64 option, u64 transfer)
{
    u8 *write;
    CachedRenderSlot *resource;
    u32 keep, defaults;
    s32 indirect = 0, found;
    u8 *format, *packet;
    struct {
        RenderMatrix basis;
        RenderQuad saved_row;
        RenderQuad direction;
    } orientation;

    flush_render_packet_batch();
    write = D_00470228;
    if (D_00470254 != 0) {
        keep = D_0046FD20 | 0x80;
        defaults = ~D_0046FD20;
        defaults &= D_00470250;
    } else {
        keep = D_0046FD20 & ~0x80U;
        defaults = ~keep;
        defaults &= D_00470250;
        defaults &= ~0x80U;
    }
    state = (state & keep) | defaults;
    if (tint == 0) {
        switch (state & 0x700) {
        case 0x300:
            state &= ~0x700U;
            state |= 0x200;
            break;
        case 0x200:
        case 0x400:
            break;
        default:
            state &= ~0x700U;
            state |= 0x400;
            break;
        }
    }
    if ((state & 0x2000) != 0 || (state & 9) != 9) {
        state &= ~0x4000U;
    }
    D_00470274 = state;
    D_00470278 = write;
    append_cached_render_state_packet(&write, 7, state);
    if (state & 0x300000) {
        push_vu_register_state(0);
        {
            RenderQuad *saved = &orientation.saved_row;
            /* VU0 macro code */
            asm volatile {
                sqc2 vf31, 0(saved)
            }
        }
        {
            u8 *seed = D_00459390;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf28, 0(seed)
                lqc2 vf29, 0x10(seed)
                lqc2 vf30, 0x20(seed)
                lqc2 vf31, 0x30(seed)
            }
        }
        if (state & 0x200000) {
            RenderQuad *out = &orientation.direction;
            RenderQuad *in = &orientation.saved_row;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(in)
                vmulax.xyzw ACC, vf28, vf1x
                vmadday.xyzw ACC, vf29, vf1y
                vmaddaz.xyzw ACC, vf30, vf1z
                vmaddw.xyzw vf1, vf31, vf0w
                sqc2 vf1, 0(out)
            }
            {
                RenderQuad *vec = &orientation.direction;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(vec)
                    vsub.xyz vf1, vf0, vf1
                    sqc2 vf1, 0(vec)
                }
            }
        } else {
            WORD((u8 *)&orientation.direction,0) = 0;
            WORD((u8 *)&orientation.direction,4) = 0;
            WORD((u8 *)&orientation.direction,8) = 0x3F800000;
            WORD((u8 *)&orientation.direction,12) = 0x3F800000;
        }
        invert_affine_matrix_or_current_vu_transform(0);
        {
            RenderQuad *out = &orientation.direction;
            RenderQuad *in = &orientation.direction;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(in)
                vmulax.xyzw ACC, vf28, vf1x
                vmadday.xyzw ACC, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(out)
            }
        }
        orientation.direction.values[1] = 0.0f;
        if (0.0f != normalize_vector3_in_place(orientation.direction.values)) {
            orientation.basis.row[0][0] = orientation.direction.values[2];
            orientation.basis.row[0][1] = 0.0f;
            orientation.basis.row[0][2] = -orientation.direction.values[0];
            orientation.basis.row[0][3] = 0.0f;
            orientation.basis.row[1][0] = 0.0f;
            orientation.basis.row[1][1] = 1.0f;
            orientation.basis.row[1][2] = 0.0f;
            orientation.basis.row[1][3] = 0.0f;
            orientation.basis.row[2][0] = orientation.direction.values[0];
            orientation.basis.row[2][1] = 0.0f;
            orientation.basis.row[2][2] = orientation.direction.values[2];
            orientation.basis.row[2][3] = 0.0f;
            {
                RenderMatrix *rot = &orientation.basis;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf28, 0(rot)
                    lqc2 vf29, 0x10(rot)
                    lqc2 vf30, 0x20(rot)
                    lqc2 vf31, 0x30(rot)
                }
            }
            {
                RenderQuad *previous = &orientation.saved_row;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf31, 0(previous)
                }
            }
            {
                u8 *saved = D_00459210;
                /* VU0 macro code */
                asm volatile {
                    sqc2 vf28, 0(saved)
                    sqc2 vf29, 0x10(saved)
                    sqc2 vf30, 0x20(saved)
                    sqc2 vf31, 0x30(saved)
                }
            }
            pop_vu_register_states(1);
        } else {
            pop_vu_register_states(1);
            {
                u8 *saved = D_00459210;
                /* VU0 macro code */
                asm volatile {
                    sqc2 vf28, 0(saved)
                    sqc2 vf29, 0x10(saved)
                    sqc2 vf30, 0x20(saved)
                    sqc2 vf31, 0x30(saved)
                }
            }
        }
    } else {
        u8 *saved = D_00459210;
        /* VU0 macro code */
        asm {
            sqc2 vf28, 0(saved)
            sqc2 vf29, 0x10(saved)
            sqc2 vf30, 0x20(saved)
            sqc2 vf31, 0x30(saved)
        }
    }
    D_00470284 = write;
    WORD(write,0) = 0x1000001E;
    WORD(write,4) = (u32)write;
    WORD(write,8) = 0;
    WORD(write,12) = 0;
    write += 0x10;
    {
        u8 *destination;
        const u8 *source;
        s32 copies;
        source = D_00459200;
        destination = write;
        copies = 7;
        /* VU0 macro code */
    asm {
      lqc2 vf1, 0(source)
      lqc2 vf2, 0x10(source)
    loop:
      addiu copies, copies, -1
      lqc2 vf3, 0x20(source)
      lqc2 vf4, 0x30(source)
      sqc2 vf1, 0(destination)
      sqc2 vf2, 0x10(destination)
      sqc2 vf3, 0x20(destination)
      sqc2 vf4, 0x30(destination)
      lqc2 vf1, 0x40(source)
      lqc2 vf2, 0x50(source)
      addiu source, source, 0x40
      addiu destination, destination, 0x40
      bnez copies, loop
      nop
      sqc2 vf1, 0(destination)
      sqc2 vf2, 0x10(destination)
    }
    }
    write += 0x1E0;
    found = 0;
    resource = 0;
    if (resource_id >= 0) {
        found = get_or_update_render_resource_state(D_00470238, resource_id, 0, 1, &resource, 0);
    }
    if (resource != 0) {
        if (found & 2) {
            REF_TAG(0x28);
            write += 0x10;
        }
        if (found & 1) {
            REF_TAG(0x14);
        } else {
            REF_TAG(0x18);
        }
        write += 0x10;
        if (WORD((u8 *)resource,0x1C) & 0x80000000U) indirect = 1;
    }

    packet = write;
    WORD(packet,0x00) = 0x10000013;
    WORD(packet,0x04) = 0;
    WORD(packet,0x08) = 0;
    WORD(packet,0x0C) = 0;
    DWRD(packet,0x10) = 0x6C0B403001000404ULL;
    {
        u32 packed = 0, gif_format;
        u32 quad_count;
        f32 rgb, alpha;
        if (state & 0x0010) packed |= 8;
        if (state & 0x8080) packed |= 0x20;
        if (state & 0x0800) packed |= 0x40;
        if (indirect != 0) packed |= 0x200;
        if (state & 0x0020) {
            packed |= 0x10;
            rgb = 128.0f;
        } else {
            rgb = 255.0f;
        }
        if (state & 4) {
            if (resource != 0 && (s32)WORD((u8 *)resource,0x1C) < 0) {
                packed |= 0x200;
                indirect = 1;
            }
            gif_format = 0x412;
            WORD(packet,0x20) = gif_format;
            WORD(packet,0x30) = gif_format;
            WORD(packet,0x40) = gif_format;
            gif_format = 0x30000000;
        } else {
            gif_format = 0x41;
            WORD(packet,0x20) = gif_format;
            WORD(packet,0x30) = gif_format;
            WORD(packet,0x40) = gif_format;
            gif_format = 0x20000000;
        }
        WORD(packet,0x24) = 0x3F800000;
        WORD(packet,0x34) = 0x3EAAAAAB;
        WORD(packet,0x44) = 0x3F000000;
        packed |= (packed << 15) | gif_format | 0x4000;
        quad_count = 0x8000;
        WORD(packet,0x18) = quad_count;
        WORD(packet,0x1C) = packed | 0x18000;
        WORD(packet,0x28) = quad_count;
        WORD(packet,0x2C) = packed | 0x20000;
        WORD(packet,0x38) = quad_count;
        WORD(packet,0x3C) = packed | 0x28000;
        format = packet + 0x48;
        alpha = 128.0f;
        if (state & 0x4000) {
            WORD(packet,0x68) = ((s32)state >> 16) & 7;
            FLOAT(packet,0x6C) = 255.0f;
            alpha = 255.0f;
        }
        switch (state & 0x700) {
        case 0x300:
            FLOAT(format,0x0) = rgb*(tint[0]*D_003F01E0[0]);
            FLOAT(format,0x4) = rgb*(tint[1]*D_003F01E4[0]);
            FLOAT(format,0x8) = rgb*(tint[2]*D_003F01E8[0]);
            FLOAT(format,0xC) = alpha*(tint[3]*D_003F01EC[0]);
            break;
        case 0x200:
            FLOAT(format,0x0) = D_003F01E0[0]*rgb;
            FLOAT(format,0x4) = D_003F01E4[0]*rgb;
            FLOAT(format,0x8) = D_003F01E8[0]*rgb;
            FLOAT(format,0xC) = D_003F01EC[0]*alpha;
            break;
        case 0x400:
            FLOAT(format,0x0) = rgb;
            FLOAT(format,0x4) = rgb;
            FLOAT(format,0x8) = rgb;
            FLOAT(format,0xC) = alpha;
            break;
        default:
            FLOAT(format,0x0) = tint[0]*rgb;
            FLOAT(format,0x4) = tint[1]*rgb;
            FLOAT(format,0x8) = tint[2]*rgb;
            FLOAT(format,0xC) = tint[3]*alpha;
            break;
        }
        FLOAT(packet,0x78) = rgb;
        FLOAT(packet,0x7C) = rgb;
        FLOAT(packet,0x80) = rgb;
        FLOAT(packet,0x84) = alpha;
    }
    if ((state & 0x8080) == 0) {
        WORD(packet,0x58) = 0;
    } else if (state & 0x80) {
        FLOAT(packet,0x58) = D_00470258;
        FLOAT(packet,0x5C) = D_0046FD30;
        FLOAT(packet,0x60) = D_0046FD2C;
        FLOAT(packet,0x64) = D_0046FD28;
        WORD(packet,0x120) = D_0047025C;
    } else if (state & 0x8000) {
        WORD(packet,0x58) = D_00470260;
        WORD(packet,0x120) = D_00470264;
    }
    WORD(packet,0xC8) = 0;
    WORD(packet,0xCC) = 0x50000007;
    DWRD(packet,0xD0) = 0x1000000000008006ULL;
    DWRD(packet,0xD8) = 0xE;
    DWRD(packet,0xE0) = 1;
    DWRD(packet,0xE8) = 0x46;
    if (state & 0x1000) {
        WORD(packet,0xF0) = D_0046FD18 | 1;
    } else {
        WORD(packet,0xF0) = D_0046FD18;
    }
    if (state & 0x20000000) {
        DWRD(packet,0x100) = D_003F01C0[0];
    } else {
        DWRD(packet,0x100) = option;
    }
    DWRD(packet,0x110) = transfer;
    DWRD(packet,0x128) = 0x3D;
    if (indirect == 0) {
        DWRD(packet,0xF8) = 0x47;
        DWRD(packet,0x108) = 0x42;
        DWRD(packet,0x118) = 8;
    } else {
        DWRD(packet,0xF8) = 0x48;
        DWRD(packet,0x108) = 0x43;
        DWRD(packet,0x118) = 9;
    }
    if (resource != 0) {
        const u8 *texture = *(const u8 **)((u8 *)resource + 8);
        if ((state & 0x4000) == 0) {
            QWRD(packet,0x130) = QWRD(texture,0x220);
        } else {
            DWRD(packet,0x130) = DWRD(texture,0x220) | 0x1800000000ULL;
            DWRD(packet,0x138) = DWRD(texture,0x228);
        }
    } else {
        DWRD(packet,0x130) = transfer;
        DWRD(packet,0x138) = 8;
    }
    write = packet + 0x140;
    {
        PreSubmitHook hook = D_0047CAA4[0];
        if (hook != 0) hook(packet, resource, 0);
    }
    D_00470280 = write;
    D_0047027C = write + 0x10;
    if (D_00470288 != 0) {
        WORD(write,0) = 0x10000003;
        if (D_0047028C == 0) D_0047028C = D_00470278;
    } else {
        WORD(write,0) = 0x60000003;
    }
    WORD(write,0x04) = 0;
    WORD(write,0x08) = 0;
    WORD(write,0x0C) = 0;
    WORD(write,0x10) = 0;
    WORD(write,0x14) = 0;
    DWRD(write,0x18) = 0x6C01C00001000404ULL;
    if (marker != 0) WORD(write,0x20) = 1;
    else WORD(write,0x20) = 0;
    WORD(write,0x24) = 0;
    WORD(write,0x30) = 0x14000008;
    WORD(write,0x34) = 0;
    WORD(write,0x38) = 0;
    WORD(write,0x3C) = 0;
    write += 0x40;

    D_00470270 = 7;
    D_00470290 = 3;
    D_00470294 = 1;
    D_00470298 = 0;
    D_0047029C = marker;
    D_00470228 = write;
}
