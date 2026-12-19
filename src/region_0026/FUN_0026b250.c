#include "m2c_prelude.h"

void FUN_0026f080(void);
void FUN_00269b90(void);
void FUN_00269cc0(void);
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern void *D_004707E0;

typedef struct RenderOwner {
    u8 pad[0x1C];
    s32 *render;
} RenderOwner;

void FUN_0026b250(void *arg0)
{
    RenderOwner *owner;
    s32 mask;
    FUN_00269b90();
    FUN_00269cc0();
    mask = -1;
    owner = M2C_FIELD(D_004707E0, RenderOwner **, 0x24);
    mask &= query_render_animation_mask(owner->render[M2C_FIELD(D_004707E0, s32 *, 0xF0)], (f32) M2C_FIELD(D_004707E0, s32 *, 0xF8) * D_004703BC);
    mask &= query_render_animation_mask(owner->render[M2C_FIELD(D_004707E0, s32 *, 0x210)], (f32) M2C_FIELD(D_004707E0, s32 *, 0x218) * D_004703BC);
    if (mask == 0xFF) {
        FUN_0026f080();
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
