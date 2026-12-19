#include "m2c_prelude.h"

typedef struct Record { u8 bytes[0x50]; } Record;
extern Record D_0047CAE0[];
extern Record *D_0047D4E0[];
extern Record *D_004702AC;
extern Record *D_004702B0;
extern s32 D_004702A8;
extern s32 D_004702B4;

void initialize_transform_record_pool(void)
{
    s32 i;
    D_004702AC = 0;
    D_004702B0 = 0;
    for (i = 0; i < 0x20; ++i) {
        Record *record = (Record *)((u8 *)D_0047CAE0 + (i * 0x50));
        *(Record **)((u8 *)D_0047D4E0 + (i * 4)) = record;
    }
    D_004702A8 = 0;
    D_004702B4 = 0;
}
