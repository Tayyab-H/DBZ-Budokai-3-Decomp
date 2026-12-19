#include "m2c_prelude.h"

typedef struct { s32 v[32]; } AudioBankHeader;
typedef struct { s128 v[0x2AE6]; } RuntimeBank;
typedef struct { s8 v[40]; } RuntimeSettings __attribute__((aligned(1)));
typedef struct { s8 v[608]; } InputSnapshot __attribute__((aligned(1)));

extern AudioBankHeader D_004B4C00[], D_004E6560[];
extern RuntimeBank D_004B4C80[], D_004E65E0[];
extern s64 D_004DFAE0[], D_00511440[];
extern s32 D_004DFAE8[], D_004DFAEC[], D_00511448[], D_0051144C[];
extern s8 D_004DFAF0[], D_00511450[], D_004B4B65[];
extern RuntimeSettings D_004DFAF1[], D_00511451[];
extern InputSnapshot D_004DFB19[], D_00511479[];

void FUN_001f0530(void)
{
    *D_004B4C00 = *D_004E6560;
    *D_004B4C80 = *D_004E65E0;
    *D_004DFAE0 = *D_00511440;
    *D_004DFAE8 = *D_00511448;
    *D_004DFAEC = *D_0051144C;
    *D_004DFAF0 = *D_00511450;
    *D_004DFAF1 = *D_00511451;
    *D_004DFB19 = *D_00511479;
    D_004B4B65[0] = 1;
}
