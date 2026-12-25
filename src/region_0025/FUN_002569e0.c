#include "m2c_prelude.h"
typedef struct { u8 bytes[0xE60]; void *header; } Assets;
typedef struct { u32 pad0, mode, pad8; f32 phase; u32 padx[2]; f32 shift[2], fade[2], strength[2]; s16 status[2], character[2]; } State;
typedef struct { u8 pad0[0x18]; void *data; } Skin;
extern Assets *D_0046FDFC;
extern s32 D_00470238;
extern void set_resource_translation_context(void*,s32);
extern s32 find_character_animation_scale_key_index(s32);
extern Skin *FUN_0021c430(s32);
extern void FUN_002560a0(s32,s32,void*,f32);
extern void FUN_00256360(s32,s32,f32,f32,f32);
extern u32 update_render_state_token_pair(s32,u32);
void FUN_002569e0(State *s)
{
    s32 key, i;
    D_00470238 = 0;
    set_resource_translation_context(D_0046FDFC->header,0x04000000);
    for (i=0; i<2; i++) {
        f32 weight, phase;
        key = find_character_animation_scale_key_index(s->character[i]);
        if (s->mode == 1 && s->status[i] < 3) {
            
            weight = (f32)s->fade[i]/100.0f;
            if (!(weight <= 1.0f))
                weight = 1.0f;
            weight *= 152.0f;
            if (!(weight <= 0.0f))
                FUN_002560a0(i,key & 1,FUN_0021c430(s->character[i])->data,weight);
        }
        phase = s->phase / 60.0f;
        while (phase > 1.0f)
            phase -= 1.0f;
        weight = s->strength[i] / 300.0f;
        weight = weight * weight;
        if (!(weight <= 1.0f))
            weight = 1.0f;
        if (!(weight <= 0.0f)) {
            u32 mode = update_render_state_token_pair(2,0x37001);
            FUN_00256360(i,key & 1,weight,phase,s->shift[i]);
            update_render_state_token_pair(2,mode);
        }
    }
}
