#include "m2c_prelude.h"
#include <stddef.h>
typedef struct CharacterState CharacterState;
struct CharacterState {
    u8 pad00[0xB70];
    s32 variant_code;
    u8 padB74[0x7E0];
    CharacterState *linked;
    u8 pad1358[0x6DA];
    s16 linked_variant;
    u8 pad1A34[6];
    s16 selector;
    s16 subtype;
};
typedef char verify_fields[offsetof(CharacterState,linked)==0x1354 && offsetof(CharacterState,linked_variant)==0x1A32 && offsetof(CharacterState,selector)==0x1A3A ? 1 : -1];
void select_character_animation_variant_state(void *actor)
{
    CharacterState *state=actor;
    state->subtype=-1;
    state->selector=-1;
    switch(state->variant_code) {
    case 210: case 211: case 212: state->selector=14; break;
    case 213: case 214: case 215: state->selector=15; break;
    case 216: case 217: case 218: state->selector=12; break;
    case 219: case 220: case 221: state->selector=13; break;
    default: break;
    }
    if(state->selector>=0) {
        if(state->linked->linked_variant < -1)
            state->subtype=6;
        else
            state->subtype=7;
    }
}
