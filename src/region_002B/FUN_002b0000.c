#include "m2c_prelude.h"

void dispatch_registered_resource_format(s32);
void initialize_view_transform_parameters(void *);
void release_file_request(void *, s32);
void release_file_work_reference(void *);
void set_character_resource_file_mode(s32);
extern f32 D_004708F8;

typedef struct Slot {
    void *file;
    s32 res;
    s32 x8;
    s32 xc;
    f32 f10;
    s32 x14;
    u8 pad18[8];
    u8 view[0xB0 - 0x20];
} Slot;

extern Slot D_005BC180[][2];

typedef struct Req {
    u8 pad0[4];
    s16 state;
    u8 pad6[0x40 - 6];
    u8 *data;
} Req;

typedef struct Obj {
    s32 *idx;
    u8 pad4[0xC];
    s32 x10;
    u8 pad14[4];
    void *r18;
    Req *r1c;
} Obj;

s32 FUN_002b0000(Obj *arg0, s32 *arg1)
{
    s32 *idx = arg0->idx;
    Req *req = arg0->r1c;
    Obj *o = arg0;
    s32 res;
    u8 *data;
    Slot *s;

    s32 ret = 3;
    if (req->state != ret) {
        return ret;
    }
    {
    o->x10 = 0;
    {
        Slot (*tbl)[2] = D_005BC180;
        s = &tbl[*idx][*arg1];
    }
    data = req->data;
    res = *(s32 *)(data + 0x50);
    if (s->file != 0) {
        release_file_work_reference(s->file);
    }
    s->file = data;
    s->res = res;
    dispatch_registered_resource_format(s->res);
    initialize_view_transform_parameters(s->view);
    s->x8 = 0;
    s->xc = 0;
    s->f10 = D_004708F8;
    s->x14 = 0;
    req->data = 0;
    release_file_request(req, 0);
    if (o->r18 != 0) {
        release_file_request(o->r18, 0);
    }
    o->r18 = 0;
    o->r1c = 0;
    set_character_resource_file_mode(0);
    return 1;
    }
}
