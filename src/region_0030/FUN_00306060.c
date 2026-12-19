#include "m2c_prelude.h"
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
extern void *D_0047097C;
void FUN_00306060(void)
{
    u8 *base;
    s32 i;
    u8 *q;
    s32 j;
    u8 *p;
    void *request;
    i = 0;
    base = D_0047097C;
    p = base;
    do {
        request = *(void **)(p + 0x24);
        *(void **)(p + 0x24) = *(void **)((u8 *)request + 0x40);
        *(void **)((u8 *)request + 0x40) = 0;
        release_file_request(request, 0);
        i++;
        p += 4;
    } while (i < 0x2C);
    j = 0;
    q = base;
    *(s32 *)(base + 0xD4) = *(s32 *)((u8 *)*(void **)(base + 0x24) + 0x50);
    *(s32 *)(base + 0xD8) = *(s32 *)((u8 *)*(void **)(base + 0x28) + 0x50);
    *(s32 *)(base + 0xF4) = *(s32 *)((u8 *)*(void **)(base + 0x44) + 0x50);
    do {
        *(s32 *)(q + 0x150) = *(s32 *)((u8 *)*(void **)(q + 0xA8) + 0x50);
        dispatch_registered_resource_format(*(s32 *)(q + 0x150));
        j++;
        q += 4;
    } while (j < 2);
    *(s32 *)(base + 0x158) = *(s32 *)((u8 *)*(void **)(base + 0xB0) + 0x50);
    dispatch_registered_resource_format(*(s32 *)(base + 0x158));
    *(s32 *)(base + 0x15C) = *(s32 *)((u8 *)*(void **)(base + 0xB4) + 0x50);
    *(s32 *)(base + 0x160) = *(s32 *)((u8 *)*(void **)(base + 0xB8) + 0x50);
}
