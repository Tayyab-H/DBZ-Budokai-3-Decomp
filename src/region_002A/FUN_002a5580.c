#include "m2c_prelude.h"

typedef struct { s32 unk; s8 bytes[8]; s32 value; s8 pad[0x30]; } StateData;
typedef struct { s8 pad[0x10]; s32 mode; s32 enabled; s8 tail[0x18]; } Request;
void FUN_002bd400(StateData *);
void FUN_002bd510(void *);
void FUN_002bfc00(Request *);
void FUN_002a5870(void);
void release_pool_block(void *);
void retire_tcb_record(void *);
extern void *D_004708D0;
extern s32 D_004708D8;
extern s32 D_004708E8;
extern void *D_00470910;
extern void *D_005AA604[];

void FUN_002a5580(void)
{
    StateData data;
    Request request;
    s8 *bytes;
    void *dest;
    struct Record { s32 pad[2]; void *tcb; } *record;
    switch (*(s32 *)((s8 *)D_00470910 + 0x27C)) {
    case 0:
    case 1:
        D_004708E8 = 0;
        break;
    case 2:
        break;
    case 3:
        FUN_002bd400(&data);
        dest = D_005AA604[0];
        bytes = &data.bytes[1];
        *(s8 *)((s8 *)dest + 0x11E7) = data.bytes[0];
        *(s8 *)((s8 *)dest + 0x11E8) = bytes[0];
        *(s8 *)((s8 *)dest + 0x11E9) = bytes[1];
        *(s8 *)((s8 *)dest + 0x11EA) = bytes[2];
        *(s8 *)((s8 *)dest + 0x11EB) = bytes[3];
        *(s8 *)((s8 *)dest + 0x11EC) = bytes[4];
        *(s8 *)((s8 *)dest + 0x11ED) = bytes[5];
        *(s8 *)((s8 *)dest + 0x11EE) = bytes[6];
        *(s32 *)((s8 *)dest + 0x1200) = data.value;
        FUN_002bd510(dest);
        request.enabled = 1;
        request.mode = 2;
        FUN_002bfc00(&request);
        record = D_004708D0;
        if (record->tcb) {
            retire_tcb_record(record->tcb);
            record->tcb = 0;
        }
        if (D_004708D0) {
            release_pool_block(D_004708D0);
            D_004708D0 = 0;
        }
        D_004708D8 = 0;
        FUN_002a5870();
        break;
    }
}
