#include "m2c_prelude.h"

u8 *queue_file_read_path();
void release_file_request(u8 *, s32);
void release_file_work_reference(u8 *);
extern u8 D_005BCD20[];
extern void FUN_002af8e0();

s32 FUN_002af9e0(u8 *arg0, u8 *arg1)
{
    u8 *request;
    u8 *entry;
    u8 *old;
    s32 *owner;
    s32 index;
    s32 value;
    u8 *work;
    *(s32 *)arg1 = *(s32 *)(*(u8 **)(arg1 + 0x2C) + 4);
    *(u8 **)(arg0 + 0x18) = 0;
    *(u8 **)(arg0 + 0x1C) = queue_file_read_path(*(s32 *)(arg1 + 0x20) + *(s32 *)*(u8 **)(arg1 + 0x2C), 0, 1);
    *(void (**)(void))(arg0 + 0x10) = FUN_002af8e0;
    request = *(u8 **)(arg0 + 0x1C);
    index = *(s32 *)(*(u8 **)(arg1 + 0x2C) + 4);
    owner = *(s32 **)arg0;
    if (*(s16 *)(request + 4) != 3) {
        return 3;
    }
    *(u8 **)(arg0 + 0x10) = 0;
    work = *(u8 **)(request + 0x40);
    entry = D_005BCD20 + *owner * 0xA0 + index * 0x28;
    old = *(u8 **)entry;
    value = *(s32 *)(work + 0x50);
    if (old) {
        release_file_work_reference(old);
        *(u8 **)entry = 0;
    }
    *(u8 **)entry = work;
    *(s32 *)(entry + 8) = value;
    *(u8 **)(request + 0x40) = 0;
    release_file_request(request, 0);
    old = *(u8 **)(arg0 + 0x18);
    if (old) {
        release_file_request(old, 0);
    }
    *(u8 **)(arg0 + 0x18) = 0;
    *(u8 **)(arg0 + 0x1C) = 0;
    return 1;
}
