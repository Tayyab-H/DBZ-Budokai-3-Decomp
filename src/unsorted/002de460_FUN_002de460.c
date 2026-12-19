#include "m2c_prelude.h"

typedef void (*OptionsCallback)(void);
typedef struct {
    u8 pad00[0x1C];
    OptionsCallback next;
} MenuChild;
typedef struct {
    u8 pad00[0x320];
    MenuChild *child;
    u8 pad324[0x18];
    void *cursor_node;
    u8 pad340[4];
    OptionsCallback callback344;
    u8 pad348[4];
    OptionsCallback callback34C;
    u8 pad350[0xC];
    OptionsCallback callback35C;
    u8 pad360[0x28];
    s32 state388, state38C;
    u8 pad390[0x74];
    s32 level404, level408;
} MenuContext;
typedef struct {
    u8 pad00[0x34];
    f32 levels[3];
} SavedVolume;
typedef union {
    u128 align;
    f32 f[4];
} Position;

extern MenuContext *D_00470934;
extern SavedVolume D_004E05DC;
extern s32 FUN_002de2c0(void);
extern void FUN_002e3f60(s32, s32, s32);
extern void FUN_001f0830(s32, s32);
extern void FUN_001f0810(s32, s32);
extern void cleanup_audio_routes(s32);
extern void FUN_002deff0(void), FUN_002dea00(void), FUN_002d9de0(void);
extern void FUN_002defe0(void), FUN_002d91c0(void);
extern void FUN_002c0470(u32, s32);
extern void FUN_002c0490(void *, s64);

void FUN_002de460(void)
{
    Position pos;
    volatile SavedVolume *saved;
    MenuContext *menu = D_00470934;
    MenuContext *active;
    f32 second;

    (saved = &D_004E05DC)->levels[0] = (f32)menu->level404 / 255.0f;
    second = (f32)menu->level408 / 255.0f;
    saved->levels[1] = second;
    saved->levels[2] = second;

    if (FUN_002de2c0() != 0) {
        FUN_002e3f60(6, -1, 0);
        { MenuChild *child = menu->child; child->next = FUN_002deff0 == 0 ? 0 : FUN_002deff0; }
    } else {
        { MenuChild *child = menu->child; child->next = FUN_002dea00 == 0 ? 0 : FUN_002dea00; }
        active = D_00470934;
        active->callback34C = FUN_002d9de0;
        active->state388 = 0;
        active->state38C = 0;
        FUN_001f0830(5, 0);
        FUN_001f0810(10, 0);
    }

    cleanup_audio_routes(1);
    menu->callback344 = FUN_002defe0;
    active = D_00470934;
    pos.f[0] = 415.0f;
    pos.f[1] = 380.0f;
    pos.f[2] = 0.0f;
    pos.f[3] = 1.0f;
    FUN_002c0470((u32)active->cursor_node, (s32)pos.f);
    FUN_002c0490(active->cursor_node, -1);
    menu->callback35C = FUN_002d91c0;
}
