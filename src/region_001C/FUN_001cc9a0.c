#include "m2c_prelude.h"

void dispatch_character_light_scene_callback(s32, s32, void *);
s32 get_character_slot_word_0x2710(s32);
void *memset_001258f8(void *, s32, u32);
extern void *D_00470570;

typedef struct {
    s32 object;
    s16 first;
    s16 second;
    s32 zero;
    f32 value;
} SceneData;

typedef struct {
    s32 kind;
    s32 pad[3];
    SceneData data;
    s32 tail[4];
} SceneRequest;

s32 FUN_001cc9a0(void *arg0, void *arg1)
{
    SceneRequest request;
    f32 value;
    s32 second;
    s32 first;
    s32 mode;
    void *input;
    SceneData *data;
    s32 index;
    u8 *base;

    input = *(void **)((u8 *)arg1 + 0x2C);
    value = *(f32 *)input;
    second = *(s32 *)((u8 *)input + 4);
    first = *(s32 *)((u8 *)input + 8);
    mode = *(s32 *)((u8 *)input + 12);
    memset_001258f8(&request, 0, 0x30);
    request.kind = 5;
    data = &request.data;
    switch (mode) {
    case 0:
    case 1:
        base = D_00470570;
        index = mode * 4;
        data->object = get_character_slot_word_0x2710(
            *(s32 *)((u8 *)((void **)(base + 0x8934))[mode] + 0x1350));
        break;
    case 2:
        data->object = *(s32 *)((u8 *)D_00470570 + 0x820);
        break;
    }
    data->first = first;
    data->second = second;
    data->zero = 0;
    data->value = value;
    dispatch_character_light_scene_callback(0, 0, &request);
    return 1;
}
