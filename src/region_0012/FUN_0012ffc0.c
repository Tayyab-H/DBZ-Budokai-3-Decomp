#include "m2c_prelude.h"

typedef struct { f32 x, y, width, height; } ImageRectangle;
typedef struct {
    u32 dma_tag;
    u8 pad04[12];
    u64 gif_tag, gif_register;
    u8 pad20[2];
    u8 destination_width, destination_format;
    u16 source_base;
    u8 source_width, source_format;
    u64 bitbltbuf_register;
} ImageHeader;
typedef struct {
    u32 dma_tag;
    u8 pad04[12];
    u64 gif_tag, gif_register;
    u32 width, rows;
    u64 trxreg_register;
    u8 pad30[4];
    u16 x, y;
    u64 trxpos_register;
    u32 direction, pad44;
    u64 trxdir_register;
    u32 image_count, image_flags;
    u8 pad58[8];
    u32 image_dma_tag, image_address;
    u8 pad68[8];
} ImageStrip;

extern int enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
extern u8 *D_00470228;
extern s32 D_004703B0, D_00470414;
extern u32 D_00470418, D_00470474, D_00470494;
extern s8 D_0047044C, D_00470450, D_0047045C, D_00470460, D_004704A8;
typedef union { struct { u16 page : 9; u16 unused : 7; } frame; u8 storage[368]; } PrimaryFramebufferState;
typedef union { struct { u16 page : 9; u16 unused : 7; } frame; u8 storage[352]; } AlternateFramebufferState;
extern PrimaryFramebufferState D_0047E5A0;
extern AlternateFramebufferState D_0047E710;

void FUN_0012ffc0(u32 image_address, s32 mode, const ImageRectangle *rect)
{
    u32 width, height;
    u32 x, y;
    s32 bytes_per_pixel;
    ImageHeader *header;
    u8 *packet;
    if (rect != NULL) {
        x = (u32)(16.0f * rect->x);
        y = (u32)(16.0f * rect->y);
        width = (u32)rect->width;
        height = (u32)rect->height;
    } else {
        x = 0;
        y = 0;
        width = (u32)D_00470414;
        height = D_00470418;
    }

    packet = D_00470228;
    header = (ImageHeader *)packet;
    header->dma_tag = 0x10000002;
    header->gif_tag = 0x1000000000000001ULL;
    header->gif_register = 0xE;
    if (mode == 2) {
        header->destination_width = (width + 63U) >> 6;
        header->destination_format = D_0047045C | 0x30;
        header->source_format = D_0047045C | 0x30;
        header->source_base = D_00470494 >> 8;
        bytes_per_pixel = D_00470460;
    } else if (D_004704A8 != 0) {
        header->destination_width = (width + 63U) >> 6;
        header->destination_format = D_0047044C;
        header->source_format = D_0047044C;
        if ((D_004703B0 ^ mode) != 0) {
            header->source_base = ((u32)D_0047E710.frame.page & 0x1FFU) << 5;
        } else {
            header->source_base = ((u32)D_0047E5A0.frame.page & 0x1FFU) << 5;
        }
        if (D_0047044C != 1) {
            bytes_per_pixel = D_00470450;
        } else {
            bytes_per_pixel = 3;
        }
    } else {
        header->destination_width = (width + 63U) >> 6;
        header->destination_format = D_0047044C;
        header->source_format = D_0047044C;
        header->source_base = D_00470474 << 5;
        if (D_0047044C != 1) {
            bytes_per_pixel = D_00470450;
        } else {
            bytes_per_pixel = 3;
        }
    }
    header->source_width = (D_00470414 + 63) >> 6;
    header->bitbltbuf_register = 0x50;

    packet += 0x30;
    while (height != 0) {
        u32 rows;
        u32 quadwords;
        ((ImageStrip *)packet)->dma_tag = 0x10000005;
        ((ImageStrip *)packet)->gif_tag = 0x1000000000000003ULL;
        ((ImageStrip *)packet)->gif_register = 0xE;
        if (height > 64) {
            rows = 64;
        } else {
            rows = height;
        }
        ((ImageStrip *)packet)->width = width;
        ((ImageStrip *)packet)->rows = rows;
        ((ImageStrip *)packet)->trxreg_register = 0x52;
        ((ImageStrip *)packet)->x = x;
        ((ImageStrip *)packet)->y = y;
        ((ImageStrip *)packet)->trxpos_register = 0x51;
        y += rows;
        height -= rows;
        quadwords = (rows * width * (u32)bytes_per_pixel + 15U) >> 4;
        ((ImageStrip *)packet)->direction = 0;
        ((ImageStrip *)packet)->trxdir_register = 0x53;
        ((ImageStrip *)packet)->image_count = quadwords;
        ((ImageStrip *)packet)->image_flags = 0x08000000;
        ((ImageStrip *)packet)->image_dma_tag = 0x30000000 + quadwords;
        ((ImageStrip *)packet)->image_address = image_address;
        packet += 0x70;
        image_address += quadwords * 16;
    }

    header = (ImageHeader *)packet;
    header->dma_tag = 0x60000002;
    header->gif_tag = 0x1000000000008001ULL;
    header->gif_register = 0xE;
    header->bitbltbuf_register = 0x3F;
    packet += 0x30;
    enqueue_dma_transfer(0, 2, 1, 1, (u32)D_00470228 & 0x0FFFFFFFU, 0, 0, 0);
    D_00470228 = packet;
}
