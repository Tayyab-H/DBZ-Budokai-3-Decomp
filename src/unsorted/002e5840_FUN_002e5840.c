#include "m2c_prelude.h"

typedef struct {
    u8 pad00[0xC];
    u8 *selection_handle;
    u8 pad10[0xC0];
    u16 flags;
    u8 padD2[0x3A];
    f32 timer;
} SceneSelectState;
typedef struct SceneSelectOwner SceneSelectOwner;
typedef void (*SceneSelectCallback)(SceneSelectOwner *);
struct SceneSelectOwner {
    u8 pad00[0x1C];
    SceneSelectCallback next;
    u8 pad20[0x10];
    SceneSelectState *state;
};

typedef struct {
    s16 entries[15];
} SceneSelectionMap;
extern const SceneSelectionMap D_00456DB0;
extern const s16 D_00453490[][2];
extern f32 D_004703BC;
extern s16 D_005C9F04[];
extern s16 D_005C9ED4[];
extern s8 D_004B4B5B[];
extern s32 D_005C9EE0[];

extern void FUN_002e4d60(SceneSelectState *);
extern void FUN_002e57a0(SceneSelectOwner *);
extern void FUN_002e6770(SceneSelectOwner *);
extern void FUN_0028df20(void);
extern void FUN_001f0830(s32, s32);
extern void begin_fade_increment_and_set_ready(s32, s32);
extern u8 *FUN_002f4b20(s16);

void FUN_002e5840(SceneSelectOwner *owner)
{
    SceneSelectState *state = owner->state;
    f32 timer;

    FUN_002e4d60(state);
    timer = state->timer - D_004703BC;
    state->timer = timer;
    if (timer <= 0.0f) {
        s16 selection = D_005C9F04[0];
        if (selection >= 1000) {
            SceneSelectionMap table;
            SceneSelectCallback callback;
            s16 code;
            state = owner->state;
            table = D_00456DB0;
            code = D_00453490[table.entries[(s16)(selection - 1000)]][0];
            D_005C9ED4[0] = code;
            D_004B4B5B[0] = (s8)code;
            state->selection_handle = FUN_002f4b20(7);
            callback = &FUN_002e57a0;
            if (&FUN_002e57a0 == 0)
                callback = 0;
            owner->next = callback;
        } else {
            D_005C9EE0[0] = -1;
            if (owner->state->flags & 0x80)
                FUN_0028df20();
            FUN_002e6770(owner);
            FUN_001f0830(0x19, 0);
            begin_fade_increment_and_set_ready(0xA, 0);
        }
    }
}
