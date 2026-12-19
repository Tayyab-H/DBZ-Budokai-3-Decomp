#include "m2c_prelude.h"
void FUN_00135d40(void *, void *, void *);
void emit_render_packet_state(s32);
typedef struct { void *ptr; s8 pad[0x28]; float scale; s8 pad2[0x10]; s32 count; s32 current; } State;
void FUN_002c6ef0(M2C_UNK32 *arg0, State *arg1, float *arg2)
{
    struct { float color[4], white[4]; } v;
    float pos[4];
    float temp_f0, temp_f4;
    s32 temp_a0;
    void *temp_v1;
    temp_v1 = arg1->ptr;
    pos[0] = arg2[0]; pos[1] = arg2[1]; pos[2] = arg2[2];
    temp_f4 = *(float *)((s8 *)temp_v1 + 0x58);
    temp_f0 = arg1->scale * (temp_f4 + ((float)arg1->current / (float)arg1->count) * (*(float *)((s8 *)temp_v1 + 0x54) - temp_f4));
    arg2[3] = temp_f0;
    pos[3] = temp_f0;
    v.color[0] = 1.0f; v.color[1] = 0.0f; v.color[2] = 1.0f; v.color[3] = 1.0f;
    v.white[0] = 1.0f; v.white[1] = 1.0f; v.white[2] = 1.0f; v.white[3] = 1.0f;
    FUN_00135d40(arg0, pos, v.color);
    FUN_00135d40(arg0 + 4, pos, v.white);
    temp_a0 = arg1->count - arg1->current;
    if (temp_a0 == 25 || temp_a0 == 50 || temp_a0 == 75) {
        emit_render_packet_state(1);
        FUN_00135d40(arg0, pos, v.color);
        FUN_00135d40(arg0 + 4, pos, v.white);
    }
}
