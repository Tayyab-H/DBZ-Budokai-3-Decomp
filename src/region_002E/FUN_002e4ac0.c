#include "m2c_prelude.h"

typedef struct {
    u8 reserved00[0x30];
    s32 slot;
} SofdecRenderControl;

typedef struct MoviePresentation {
    u8 reserved00[4];
    u8 *resource_context;
    u8 reserved08[0xc6];
    u8 frame_delay;
    u8 reservedcf[0x25];
    u8 presentation_mode;
    u8 reservedf5[0x1f];
    SofdecRenderControl *movie;
} MoviePresentation;

typedef struct { s32 x, y, z, w; } Quad;
extern Quad D_00456E20, D_00456E30, D_00456E40;
void set_resource_translation_context(u8 *, s32);
void FUN_00134690(s32, s32, Quad *, s32, s32, s32);
void FUN_00135f10(const void *, const void *);
void flush_render_packet_batch(void);

void FUN_002e4ac0(MoviePresentation *state, s16 mode)
{
    Quad pos = D_00456E20;
    Quad uv = D_00456E30;
    Quad param = D_00456E40;
    set_resource_translation_context(state->resource_context, 0x7000);
    FUN_00134690(1, 0x101924, &param, 0x19, 0x44, 5);
    pos.x = 0x437A0000;
    pos.y = 0x437A0000;
    uv.x = 0x3BC00000;
    uv.y = 0x3BC00000;
    FUN_00135f10(&pos, &uv);
    pos.x = 0xC37A0000;
    uv.x = 0x3F1C8000;
    FUN_00135f10(&pos, &uv);
    pos.x = 0x437A0000;
    pos.y = 0xC37A0000;
    uv.x = 0x3BC00000;
    uv.y = 0x3F1C8000;
    FUN_00135f10(&pos, &uv);
    pos.x = 0xC37A0000;
    uv.x = 0x3F1C8000;
    FUN_00135f10(&pos, &uv);
    flush_render_packet_batch();
}
