#include "m2c_prelude.h"

typedef struct {
    s32 unk0;
    s8 bytes[8];
    s32 value;
    s8 rest[0x30];
} StateData;

typedef struct {
    s32 unk[4];
    s32 mode;
    s32 enabled;
    s8 rest[0x18];
} Request;

void FUN_001f0820(void);
void FUN_001f0830(s32, s32);
void FUN_002bd400(StateData *);
void FUN_002bd510(void *);
void FUN_002bfc00(Request *);
extern void *D_00470910;
extern s32 D_00470964;
extern void *D_005AA604[];

void FUN_002ec850(void *arg0)
{
    StateData data;
    Request request;
    s8 *bytes;
    void *dest;

    switch (*(s32 *)((s8 *)D_00470910 + 0x27C)) {
    case 0:
    case 1:
        D_00470964 = 0;
        break;
    case 2:
        if (D_00470964 == 0) {
            FUN_001f0830(8, 0);
            D_00470964 = 1;
        }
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
        FUN_001f0820();
        *(s32 *)((s8 *)arg0 + 0x1C) = 0;
        break;
    }
}
