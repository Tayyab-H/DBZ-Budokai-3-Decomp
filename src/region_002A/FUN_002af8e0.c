#include "m2c_prelude.h"
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
typedef struct Work {
    u8 pad[0x50];
    s32 value;
} Work;
typedef struct Request {
    s32 unk0;
    s16 state;
    u8 pad6[0x3A];
    Work *work;
} Request;
typedef struct Owner {
    s32 *index;
    u8 pad4[0xC];
    s32 field10;
    s32 field14;
    Request *first;
    Request *second;
} Owner;
typedef struct Entry {
    Work *work;
    s32 field4;
    s32 value;
    u8 padC[0x1C];
} Entry;
typedef struct Info {
    s32 field0;
    s32 group;
} Info;
typedef struct Context {
    u8 pad[0x2C];
    Info *info;
} Context;
extern Entry D_005BCD20[4][4];

s32 FUN_002af8e0(Owner *arg0, Context *arg1)
{
    Info *info;
    Request *request;
    s32 *index;
    s32 group;
    s32 value;
    Work *work;
    Entry *entry;
    info = arg1->info;
    request = arg0->second;
    index = arg0->index;
    group = info->group;
    if (request->state != 3) return 3;
    arg0->field10 = 0;
    work = request->work;
    entry = &D_005BCD20[*index][group];
    value = work->value;
    if (entry->work) {
        release_file_work_reference(entry->work);
        entry->work = 0;
    }
    entry->work = work;
    entry->value = value;
    request->work = 0;
    release_file_request(request, 0);
    if (arg0->first) release_file_request(arg0->first, 0);
    arg0->first = 0;
    arg0->second = 0;
    return 1;
}
