#include "m2c_prelude.h"

extern u8 D_00459F70[], D_00459FD0[], D_0045A090[], D_0045A1C0[];
extern u8 D_0045A200[], D_0045A2C0[], D_0045A4B0[], D_0045A4F0[];
extern u8 D_0045A560[], D_0045A5D0[], D_0045A760[], D_0045A7A0[];
extern u8 D_0045A810[], D_0045A9A0[], D_0045A9E0[], D_0045AAE0[];
extern u8 D_0045AB60[], D_0045ABE0[], D_0045AC30[];
extern u32 D_0046FD5C, D_004703DC;
extern s8 D_004703F8, D_00470404, D_004704A8;
extern s8 D_0047044C, D_0047045C;
extern u32 D_00470414, D_00470418, D_0047046C, D_00470490, D_00470494;
extern s32 D_00470498, D_0047049C;
extern f32 D_0047040C, D_00470410, D_0047042C, D_00470430;
extern f32 D_0047043C, D_00470440, D_00470444, D_00470448;
extern f32 D_004704A0, D_004704A4;
extern f32 D_0047CA68[], D_0047CA6C[], D_0047CA80[], D_0047CA84[];

typedef union { u128 align; f32 row[4][4]; } DisplayVuMatrix;

/* GS writes go through the uncached alias of each resident packet. */
#define PACKET(address) ((u8 *)((u32)(address) | 0x20000000U))
#define WRITE32(off, value) (*(u32 *)(packet + (off)) = (u32)(value))
#define WRITE16(off, value) (*(u16 *)(packet + (off)) = (u16)(value))
#define ROW_WIDTH (D_00470414 >> 6)
#define PSM ((u32)(s32)D_0047044C)
#define CLUT ((u32)(s32)D_0047045C)
#define FRAME_WORD ((ROW_WIDTH << 16) | (PSM << 24))
#define FRAME_WITH_BASE(address) ((PSM << 24) | ((address) | (ROW_WIDTH << 16)))
#define TEX_CLUT ((CLUT << 24) | D_00470490)
#define TEX_WORD(address) ((PSM << 20) | ((address) | (ROW_WIDTH << 14)) | 0xA8000000U)
#define SPRITE(off, dx, dy) do { \
    WRITE32((off) + 0x20, left + (dx)); \
    WRITE32((off) + 0x24, top + (dy)); \
    WRITE32((off) + 0x30, width); \
    WRITE32((off) + 0x34, height); \
    WRITE32((off) + 0x50, right + (dx)); \
    WRITE32((off) + 0x54, bottom + (dy)); \
} while (0)
#define TEXTURE_HEADER(addr) do { \
    WRITE32(0, FRAME_WORD); \
    WRITE32(4, FRAME_WITH_BASE(addr)); \
    WRITE32(0x20, D_00470414); \
    WRITE32(0x24, D_00470418); \
} while (0)

void FUN_00147650(void)
{
    u8 *packet;
    u32 left, top, right, bottom, width, height;
    u32 strip_word_count;
    DisplayVuMatrix parameters;
    DisplayVuMatrix *matrix;

    left = 16;
    top = D_004703F8 != 0 ? 8 : 16;
    if (D_00470404 != 0) {
        D_004704A0 = ((f32)left * D_0047040C) / D_0047042C;
        D_004704A4 = ((f32)top * D_00470410) / D_00470430;
    } else {
        D_004704A0 = (f32)left;
        D_004704A4 = (f32)top;
    }
    if ((D_004704A8 != 0) && (D_004703DC & 2)) {
        D_004704A0 *= 0.75f;
        {
            u32 scaled_width = D_00470414 * 6;
            D_00470498 = (s32)(0x8000U - scaled_width);
        }
        D_0047049C = (s32)(0x8000U - D_00470418 * 8);
        D_0047043C = (4.0f * D_0047042C) / 3.0f;
        D_00470440 = D_00470430;
        D_00470444 = -0.5f * (D_0047043C - D_0047042C);
        D_00470448 = -0.5f * (D_00470440 - D_00470430);
    } else {
        D_00470498 = (s32)(0x8000U - D_00470414 * 8);
        D_0047049C = (s32)(0x8000U - D_00470418 * 8);
        D_0047043C = D_0047042C;
        D_00470440 = D_00470430;
        D_00470444 = 0.0f;
        D_00470448 = 0.0f;
    }

    parameters.row[0][0] = D_004704A0;
    parameters.row[0][1] = D_004704A4;
    parameters.row[0][2] = D_0047CA80[0];
    parameters.row[0][3] = D_0047CA68[0];
    parameters.row[1][0] = (f32)D_00470498;
    parameters.row[1][1] = (f32)D_0047049C;
    parameters.row[1][2] = D_0047CA84[0];
    parameters.row[1][3] = D_0047CA6C[0];
    matrix = &parameters;
    /* VU0 macro code */
    asm {
        lqc2 vf20, 0(matrix)
        lqc2 vf21, 0x10(matrix)
    }

    left = (0x800U - (D_00470414 >> 1)) << 4;
    right = (((D_00470414 >> 1) + 0x7FF) << 4) | 0xA;
    top = (0x800U - (D_00470418 >> 1)) << 4;
    bottom = (((D_00470418 >> 1) + 0x7FF) << 4) | 0xA;
    width = D_00470414 << 4;
    height = D_00470418 << 4;

    packet = PACKET(D_00459F70);
    WRITE32(0, FRAME_WORD);
    WRITE32(4, PSM << 24);

    packet = PACKET(D_00459FD0);
    TEXTURE_HEADER(D_00470494 >> 8);
    WRITE32(0x40, TEX_CLUT);
    WRITE32(0x80, TEX_WORD(D_00470494 >> 8));
    packet = PACKET(D_0045A090);
    SPRITE(0x00, 0, 0);
    SPRITE(0x60, 0, -0x10);
    SPRITE(0xC0, 0, 0x10);

    packet = PACKET(D_0045A1C0);
    WRITE32(0x10, TEX_CLUT);
    packet = PACKET(D_0045A200);
    TEXTURE_HEADER(D_00470494 >> 8);
    WRITE32(0x40, TEX_CLUT);
    WRITE32(0x80, TEX_WORD(D_00470494 >> 8));
    packet = PACKET(D_0045A2C0);
    SPRITE(0x000, 0, 0);
    SPRITE(0x060, -0x10, 0);
    SPRITE(0x0C0, 0x10, 0);
    SPRITE(0x120, 0, -0x10);
    SPRITE(0x180, 0, -0x18);

    packet = PACKET(D_0045A4B0);
    WRITE32(0x10, TEX_CLUT);
    packet = PACKET(D_0045A4F0);
    TEXTURE_HEADER(D_0046FD5C);
    packet = PACKET(D_0045A560);
    WRITE32(0, TEX_CLUT);
    WRITE32(0x30, TEX_WORD(D_0046FD5C));
    packet = PACKET(D_0045A5D0);
    SPRITE(0x00, -0x10, 0);
    SPRITE(0x60, 0x10, 0);
    if (D_004703F8 != 0) {
        SPRITE(0xC0, -0x20, 0);
        SPRITE(0x120, 0x20, 0);
    } else {
        SPRITE(0xC0, 0, -0x10);
        SPRITE(0x120, 0, 0x10);
    }

    packet = PACKET(D_0045A760);
    WRITE32(0x10, TEX_CLUT);
    packet = PACKET(D_0045A7A0);
    WRITE32(0, TEX_CLUT);
    WRITE32(0x30, TEX_WORD(D_0046FD5C));
    packet = PACKET(D_0045A810);
    SPRITE(0x00, -0x20, 0);
    SPRITE(0x60, 0x20, 0);
    if (D_004703F8 != 0) {
        SPRITE(0xC0, -0x40, 0);
        SPRITE(0x120, 0x40, 0);
    } else {
        SPRITE(0xC0, 0, -0x20);
        SPRITE(0x120, 0, 0x20);
    }

    packet = PACKET(D_0045A9A0);
    WRITE32(0x10, TEX_CLUT);
    packet = PACKET(D_0045A9E0);
    WRITE32(0, FRAME_WITH_BASE(D_00470494 >> 8));
    WRITE32(0x20, TEX_CLUT);
    WRITE16(0x70, left);
    WRITE16(0x72, top);
    WRITE16(0x90, right);
    WRITE16(0x92, bottom);
    WRITE16(0xA2, ROW_WIDTH | (PSM << 8));
    WRITE32(0xC0, TEX_CLUT);
    packet = PACKET(D_0045AAE0);
    WRITE32(0x20, TEX_CLUT);
    WRITE16(0x40, left);
    WRITE16(0x42, top);
    WRITE16(0x50, right);
    WRITE16(0x52, bottom);
    packet = PACKET(D_0045AB60);
    WRITE16(0x30, left);
    WRITE16(0x32, top);
    WRITE16(0x40, right);
    WRITE16(0x42, bottom);
    WRITE32(0x50, TEX_CLUT);
    packet = PACKET(D_0045ABE0);
    WRITE16(0x30, left);
    WRITE16(0x32, top);
    WRITE16(0x40, right);
    WRITE16(0x42, bottom);

    strip_word_count = D_0047046C * 3;
    packet = PACKET(D_0045AC30);
    WRITE16(2, strip_word_count + 0x36);
    WRITE16(4, (strip_word_count + 0x36) >> 16);
    WRITE16(0x12, (u32)D_0047040C);
    WRITE16(0x16, (u32)D_00470410);
    WRITE16(0x22, strip_word_count);
    WRITE16(0x24, strip_word_count >> 16);
}
