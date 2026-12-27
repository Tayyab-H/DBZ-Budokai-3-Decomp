#include "m2c_prelude.h"
typedef union {u128 align; f32 f[4];} Vec;
typedef struct PositiveRenderRecord {
    f32 angle;u32 flags;s32 blend;u32 clip;u8 *resource;s32 resource_flags;s16 resource_id,resource_group;u8 red,green,blue,alpha;
    Vec position; f32 x0,y0,x1,y1; f32 u0,v0,u1,v1; Vec color;
} RenderRecord;
typedef struct {u8 pad00[0x14];s32 table_offset,first_id;} Archive;
typedef struct {u8 pad00[0x10];s16 width,height;} Texture;
typedef struct {u8 pad00[0x3C];void *timeline[2];} TimelineSet;
typedef struct {u8 pad00[0x1C];TimelineSet *set;} TimelineResource;
typedef struct {u8 pad00[0xED8];Archive *archive;TimelineResource *timeline;} Scene;
typedef struct {u8 pad00[0x28];s32 mode;f32 timer;} Task;
extern Scene *D_0046FDFC;
extern s32 D_0058BB3C[],D_00470238,D_00470708,D_0047070C;
extern u8 *D_00470704;
extern s32 FUN_0021c660(s32);
extern void *memset_001258f8(void *,s32,u32);
extern void set_resource_translation_context(u8 *,s32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *,void *,f32);
extern void render_record_if_active(void *);
extern void FUN_0021d6c0(s32,f32,f32);
void FUN_00224480(const Task *task) {
    Scene *scene=D_0046FDFC;
    s16 id=*(s16 *)((u8 *)FUN_0021c660(D_0058BB3C[0])+0x3E);
    RenderRecord r;
    Archive *archive;
    Texture *tex;
    f32 width,height; s32 mode;
    if(id==-1)return;
    memset_001258f8(&r,0,sizeof(r));
    {u8 *resource=(u8 *)scene->archive; s32 flags=0x04040000; D_00470704=resource;D_0047070C=flags;D_00470708=0;set_resource_translation_context(resource,flags);}
    D_00470238=0;
    push_render_state_record(0);
    build_render_record_from_timeline(scene->timeline->set->timeline[id&1],&r,0.0f);
    pop_render_state_record();
    archive=scene->archive;
    tex=(Texture *)((u8 *)archive+((s32 *)((u32)archive->table_offset+(u32)archive))[r.resource_id-archive->first_id]);
    width=(f32)tex->width;
    height=(f32)tex->height;
    r.x0=(-width)/2.0f;
    r.u0=0.5f; r.v0=0.5f;
    r.x1=width/2.0f;
    r.y0=-height/2.0f; r.y1=height/2.0f;
    r.u1=width-0.5f; r.v1=height-0.5f;
    mode=task->mode; width+=15.0f; height+=10.0f;
    switch(mode) {
    case 0: {f32 scale=task->timer/8.0f; FUN_0021d6c0(1,width*scale,height*scale);break;}
    case 1: FUN_0021d6c0(1,width,height);render_record_if_active(&r);break;
    case 2: {f32 scale=(8.0f-task->timer)/8.0f; FUN_0021d6c0(1,width*scale,height*scale);break;}
    }
}

