#include "common.h"

struct RenderParams {
    s8 interlace;
    s8 frame_format;
    s8 depth_format;
    s8 has_nominal_size;
    s16 width;
    s16 height;
    s16 nominal_width;
    s16 nominal_height;
    s32 frame_page;
    s32 depth_page;
};

extern struct RenderParams D_0047E870;
extern s32 D_004703DC;
extern s8 D_004703F8, D_00470404, D_0047044C, D_00470450;
extern s8 D_0047045C, D_00470460, D_004704A8;
extern f32 D_0047040C, D_00470410, D_0047042C, D_00470430;
extern f32 D_00470434, D_00470438, D_00470468;
extern u32 D_00470414, D_00470418, D_00470464, D_0047046C;
extern u32 D_00470470, D_00470478, D_0047048C, D_00470494;
extern s32 D_00470474, D_00470490;

void FUN_00130d10(struct RenderParams *p)
{
    s32 use_default;
    f32 height;
    f32 aspect_height;
    if (p != 0) {
        use_default = 0;
        p->interlace = 0;
    } else {
        use_default = 1;
        p = &D_0047E870;
    }
    D_004704A8 = (s8)use_default;
    D_004703F8 = p->interlace;
    D_00470404 = p->has_nominal_size;
    D_0047040C = (f32)p->width;
    D_00470410 = (f32)p->height;
    D_00470414 = (u32)D_0047040C;
    if (D_004703F8 != 0) {
        height = D_00470410 / 2.0f;
    } else {
        height = D_00470410;
    }
    D_00470418 = (u32)height;
    if (p->has_nominal_size != 0) {
        D_0047042C = (f32)p->nominal_width;
        D_00470430 = (f32)p->nominal_height;
    } else {
        D_0047042C = (f32)p->width;
        D_00470430 = (f32)p->height;
    }

    D_00470474 = p->frame_page;
    D_00470478 = (u32)D_00470474 << 13;
    D_0047044C = p->frame_format;
    D_0047046C = D_00470414 * D_00470418;
    D_00470470 = D_0047046C;
    switch (D_0047044C) {
    case 0:
    case 1:
        D_00470450 = 4;
        D_00470470 <<= 2;
        break;
    case 2:
    case 10:
        D_00470450 = 2;
        D_00470470 <<= 1;
        break;
    }

    D_00470490 = p->depth_page;
    D_00470494 = (u32)D_00470490 << 13;
    D_0047045C = p->depth_format;
    D_0047048C = D_00470414 * D_00470418;
    switch (D_0047045C) {
    case 0:
        D_00470460 = 4;
        D_00470464 = 0xFFFFFFFFu;
        D_00470468 = 16770000.0f;
        D_0047048C <<= 2;
        break;
    case 1:
        D_00470460 = 4;
        D_00470464 = 0x00FFFFFFu;
        D_00470468 = 16770000.0f;
        D_0047048C <<= 2;
        break;
    case 2:
    case 10:
        D_00470460 = 2;
        D_00470464 = 0x0000FFFFu;
        D_00470468 = 65500.0f;
        D_0047048C <<= 1;
        break;
    }

    if (use_default != 0) {
        if (D_004703DC & 1) {
            aspect_height = (3.0f * D_0047042C) / 4.0f;
            D_00470434 = (3.0f * D_0047040C) / (4.0f * D_0047042C);
        } else {
            aspect_height = (3.0f * D_0047042C) / 4.0f;
            D_00470434 = D_0047040C / D_0047042C;
        }
        if (D_004703F8 == 0) {
            D_00470438 = (f32)D_00470418 / aspect_height;
        } else {
            D_00470438 = (2.0f * (f32)D_00470418) / aspect_height;
        }
    } else if (p->has_nominal_size != 0) {
        D_00470434 = D_0047040C / D_0047042C;
        D_00470438 = D_00470410 / D_00470430;
    } else {
        D_00470434 = 1.0f;
        D_00470438 = 1.0f;
    }
}
