#include "m2c_prelude.h"

typedef struct MatchEntry {
    s32 id;
    char name[32];
} MatchEntry;
extern MatchEntry D_004535E0[3];
s32 strcmp_00127940(const char *, const char *);

u8 *FUN_00288af0(u8 *arg0, s32 arg1, MatchEntry *arg2)
{
    s32 var_s3;
    s32 var_s2;
    u8 *var_s1 = 0;
    MatchEntry *var_s0;
    if (arg1 != 5) {
        return 0;
    }
    var_s2 = 0;
    if (arg1 > 0) {
      do {
        var_s0 = arg2 ? arg2 : D_004535E0;
        var_s3 = 0;
        do {
            if (*(s32 *)(arg0 + 0x10) == var_s0->id &&
                strcmp_00127940((char *)(arg0 + 0x20), var_s0->name) == 0) {
                var_s2++;
                if (var_s3 == 2) {
                    var_s1 = arg0;
                }
                break;
            }
            var_s3++;
            var_s0++;
        } while (var_s3 < 3);
        arg1--;
        arg0 += 0x40;
      } while (arg1 > 0);
    }
    if (var_s2 != 3) {
        var_s1 = 0;
    }
    return var_s1;
}
