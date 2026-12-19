#include "m2c_prelude.h"

void FUN_001f0810(s32, s32);
void FUN_0026b770(void);
void FUN_0026b880(void);
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern void *D_004707E0;

typedef struct RenderOwner {
    u8 pad[0x1C];
    void *render;
} RenderOwner;

void FUN_0026cf80(void *arg0)
{
    s32 mask;
    RenderOwner *temp_s2;
    FUN_0026b770();
    FUN_0026b880();
    mask = -1;
    temp_s2 = M2C_FIELD(D_004707E0, RenderOwner **, 0x24);
    mask &= query_render_animation_mask(M2C_FIELD(temp_s2->render, s32 *, 0x68), (f32) M2C_FIELD(D_004707E0, s32 *, 0xC8) * D_004703BC);
    mask &= query_render_animation_mask(M2C_FIELD(temp_s2->render, s32 *, 0x1C), (f32) M2C_FIELD(D_004707E0, s32 *, 0x98) * D_004703BC);
    if (mask == 0xFF) {
        FUN_001f0810(-1, 0);
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
