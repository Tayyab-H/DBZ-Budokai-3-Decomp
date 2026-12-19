#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { Vec4 first, second; } QuadPair;
extern const QuadPair D_00456AA0 __attribute__((aligned(16)));
extern const QuadPair D_00456AC0 __attribute__((aligned(16)));
extern const Vec4 D_00456AE0 __attribute__((aligned(16)));
extern f32 D_0047042C, D_00470430, D_0047040C, D_00470410;
extern s32 D_004703DC;
void update_gs_display_mode(s32 mode);
void FUN_00136e80(u32 flags, const Vec4 *rgba, s32 resource, s64 mode, u64 extra);
void append_vu_render_record(const Vec4 *position, const Vec4 *coords);
void flush_render_packet_batch(void);

void FUN_002cf910(const Vec4 *rgba, f32 width, f32 height)
{
    QuadPair positions __attribute__((aligned(16)));
    QuadPair coords __attribute__((aligned(16)));
    Vec4 default_color __attribute__((aligned(16)));
    u32 flags = 0;
    s32 texture_mode = 0;
    s32 display_mode;
    f32 *last_coords;

    positions = D_00456AA0;
    positions.second.x = D_0047042C;
    positions.second.y = D_00470430;
    coords = D_00456AC0;
    default_color = D_00456AE0;
    if (rgba == 0) {
        rgba = &default_color;
    } else {
        flags = 0x800;
        texture_mode = 0x44;
    }
    if (width == 0.0f)
        width = D_0047040C;
    if (height == 0.0f)
        height = D_00470410;

    last_coords = &coords.second.x;
    *last_coords = 0.5f + width;
    coords.second.y = 0.5f + height;
    coords.second.z = 1.0f;
    coords.second.w = 1.0f;
    display_mode = D_004703DC;
    if (display_mode & 7)
        update_gs_display_mode(1);
    FUN_00136e80(0x40000126U | flags, rgba, -1, texture_mode, 0);
    append_vu_render_record(&positions.first, &coords.first);
    append_vu_render_record(&positions.second, (const Vec4 *)last_coords);
    flush_render_packet_batch();
    if (display_mode & 7)
        update_gs_display_mode(display_mode);
}
