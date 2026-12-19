#include "m2c_prelude.h"
typedef struct Req { u8 pad0[4]; s16 state; u8 pad6[0x3a]; u8 *data; } Req;
typedef struct Obj { s32 *idx; u8 pad4[12]; s32 x10; s32 x14; Req *r18; Req *r1c; } Obj;
typedef struct Slot { u8 *file; s32 res; s32 view; s32 xc; s32 x10; f32 f14; s32 x18; u8 pad[0x14]; } Slot;
void release_file_work_reference(u8 *);
void release_transform_record(s32);
void dispatch_registered_resource_format(s32);
s32 allocate_transform_record(void);
void release_file_request(Req *, s32);
extern f32 D_004708F8;
extern Slot D_005BC440[][3];
s32 FUN_002afe00(Obj *arg0, s32 *arg1)
{
    s32 *idx = arg0->idx;
    Req *req = arg0->r1c;
    Obj *o = arg0;
    s32 res;
    u8 *data;
    Slot *s;
    s32 ret = 3;
    if (req->state != ret) return ret;
    o->x10 = 0;
    s = &D_005BC440[*idx][*arg1 + 1];
    if (s->file) release_file_work_reference(s->file);
    if (s->view) release_transform_record(s->view);
    data = req->data;
    res = *(s32 *)(data + 0x50);
    s = &D_005BC440[*idx][*arg1 + 1];
    if (s->file) release_file_work_reference(s->file);
    if (s->view) release_transform_record(s->view);
    s->file = data;
    s->res = res;
    dispatch_registered_resource_format(s->res);
    s->view = allocate_transform_record();
    s->xc = 0;
    s->x10 = 0;
    s->f14 = D_004708F8;
    s->x18 = 0;
    req->data = 0;
    release_file_request(req, 0);
    if (o->r18) release_file_request(o->r18, 0);
    o->r18 = 0;
    o->r1c = 0;
    return 1;
}
