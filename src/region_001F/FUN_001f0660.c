#include "m2c_prelude.h"
typedef struct { s32 v[32]; } A;
typedef struct { s128 v[0x2AE6]; } B;
typedef struct { s8 v[40]; } C __attribute__((aligned(1)));
typedef struct { s8 v[608]; } D __attribute__((aligned(1)));
extern A D_004B4C00[], D_004E6560[];
extern B D_004B4C80[], D_004E65E0[];
extern s64 D_004DFAE0[], D_00511440[];
extern s32 D_004DFAE8[], D_004DFAEC[], D_00511448[], D_0051144C[];
extern s8 D_004DFAF0[], D_00511450[];
extern C D_004DFAF1[], D_00511451[];
extern D D_004DFB19[], D_00511479[];
void FUN_001f0660(void) {
 *D_004E6560 = *D_004B4C00;
 *D_004E65E0 = *D_004B4C80;
 *D_00511440 = *D_004DFAE0;
 *D_00511448 = *D_004DFAE8;
 *D_0051144C = *D_004DFAEC;
 *D_00511450 = *D_004DFAF0;
 *D_00511451 = *D_004DFAF1;
 *D_00511479 = *D_004DFB19;
}
