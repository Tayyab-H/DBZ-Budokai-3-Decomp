#include "m2c_prelude.h"
s32 classify_character_relative_side(void *, void *);
extern void *D_00470570;
s32 query_character_relative_side(void *arg0)
{
    s32 var_v0;
    s8 *new_var;
    if (*(s8 *)((s8 *)arg0 + 0x1FF8) < 2) return 0x13;
    new_var = (s8 *)D_00470570;
    var_v0 = new_var ? (*(s32 *)(new_var + 0x8AA8) & 0x2000) : 0;
    if (var_v0) return 0x13;
    if ((*(s16 *)(new_var + 0x7E2) == 3) && (*(s8 *)(new_var + 0x8977) != 3)) return 0x13;
    return classify_character_relative_side(arg0, new_var);
}
