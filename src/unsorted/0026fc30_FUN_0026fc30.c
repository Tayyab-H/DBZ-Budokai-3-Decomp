#include "m2c_prelude.h"

typedef struct MenuTask MenuTask;
typedef struct FileRequest FileRequest;
typedef void (*MenuCallback)(void *);
struct MenuTask { u8 prefix[0x1C]; MenuCallback next; };
extern u8 *D_004707F8;
void release_file_request(FileRequest *, s32);
s32 dispatch_registered_resource_format(u8 *);
void FUN_0026fbb0(void *);

void FUN_0026fc30(void *opaque)
{
    MenuTask *task = opaque;
    s32 i, offset;
    if (*(s16 *)(*(u8 **)(D_004707F8 + 4) + 4) != 3)
        return;

    for (i = 0, offset = 0; i < 2; ++i, offset += 4) {
        *(s32 *)(D_004707F8 + offset + 8) = *(s32 *)(*(u8 **)(D_004707F8 + offset) + 0x40);
        *(s32 *)(*(u8 **)(D_004707F8 + offset) + 0x40) = 0;
        release_file_request((FileRequest *)*(u8 **)(D_004707F8 + offset), 0);
        *(s32 *)(D_004707F8 + offset) = 0;
        dispatch_registered_resource_format(*(u8 **)(*(u8 **)(D_004707F8 + offset + 8) + 0x50));
    }
    *(s32 *)(D_004707F8 + 0x14) = *(s32 *)(*(u8 **)(D_004707F8 + 8) + 0x50);
    *(s32 *)(D_004707F8 + 0x18) = *(s32 *)(*(u8 **)(D_004707F8 + 0xC) + 0x50);
    { MenuCallback next = FUN_0026fbb0;
      if (&FUN_0026fbb0 == 0) next = 0;
      else next = FUN_0026fbb0;
      task->next = next; }
}
