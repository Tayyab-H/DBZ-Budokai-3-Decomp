#include "m2c_prelude.h"

extern void dispatch_character_action_callback(s32, void *);
extern s32 test_character_animation_event_condition(void *, s32, s32);
extern s16 D_00469290[];
extern void *D_00470570;
extern s32 D_00470578;
extern s32 D_0047057C;
extern void FUN_001b0810();
extern void FUN_001b0b10();
typedef struct Character { s8 pad[0x1CFC]; s32 id; s8 pad2[0x1E8]; s32 value; } Character;

s32 FUN_001cb540(void *arg0, s32 *arg1)
{
    struct {
        s32 a, b, c, d;
        void (*e)();
        void (*f)();
    } sp50;
    void *temp_s0;
    Character *temp_s2;
    s16 *var_s1;
    temp_s0 = D_00470570;
    temp_s2 = *(void **)((s8 *)temp_s0 + 0x8934);
    D_00470578 = -1;
    D_0047057C = 0;
    *arg1 = 0;
    var_s1 = D_00469290;
    while (*var_s1 != -1) {
        if (temp_s2->id == *var_s1 &&
            test_character_animation_event_condition(temp_s2, var_s1[1], 2) != 0) {
            sp50.a = *(s32 *)((s8 *)temp_s0 + 0x8934);
            sp50.b = *(s32 *)((s8 *)temp_s0 + 0x8938);
            sp50.c = temp_s2->value;
            sp50.d = 10;
            sp50.e = FUN_001b0b10;
            sp50.f = FUN_001b0810;
            *(s16 *)((s8 *)temp_s0 + 0x8944) = 0;
            dispatch_character_action_callback(4, &sp50);
            D_00470578 = 0;
            D_0047057C = var_s1[1];
            *arg1 = 1;
            break;
        }
        var_s1 += 2;
    }
    return 1;
}
