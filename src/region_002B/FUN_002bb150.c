#include "m2c_prelude.h"
typedef union {u128 align;f32 f[4];} Vec;
typedef struct {u8 pad00[0x1C];Vec *position;} PositionNode;
typedef struct {u8 pad00[4];PositionNode *node;} LinkNode;
typedef struct {u8 pad00[0x1A8];LinkNode *link;} RenderRoot;
typedef struct {u8 pad00[0x1C];RenderRoot *root;} RenderHandle;
typedef struct {u8 pad00[0x14];s32 table_offset,first_id;} Archive;
typedef struct {u8 pad00[0x10];s16 width,height;} Texture;
typedef struct {u8 pad00[0x14C];RenderHandle *handle;u8 pad150[8];Archive *archive;u8 pad15C[0x12C];s32 selection;} Screen;
extern Screen *D_00470910;
extern void FUN_00136e80(u32,const void *,s32,u64,u64);
extern void append_vu_render_record(const f32 *,const f32 *);
extern void flush_render_packet_batch(void);
void FUN_002bb150(void) {
    Vec pos,uv;
    f32 width,height;
    Archive *archive;
    Texture *texture;
    s32 tex_id,index;
    {Vec *out=&pos; const Vec *in=D_00470910->handle->root->link->node->position;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(in)
                   sqc2 vf1,0(out)}
    }
    index=D_00470910->selection+0x1B;archive=D_00470910->archive;tex_id=D_00470910->selection+0x1B;
    texture=(Texture *)((u8 *)archive+((s32 *)((u32)archive->table_offset+(u32)archive))[index-archive->first_id]);
    width=(f32)texture->width;
    height=(f32)texture->height;
    FUN_00136e80(0x40000C24,0,tex_id,0x44,5);
    {f32 x,y,old_y,z; f32 half=0.5f; f32 dy,depth; old_y=pos.f[1]; dy=half*height; depth=10.0f;
    uv.f[2]=1.0f;uv.f[3]=1.0f;uv.f[0]=0.0f;uv.f[1]=0.0f;
    y=old_y-dy; x=pos.f[0]; pos.f[1]=y; z=pos.f[2]; x-=width; {f32 final_z=z-depth; pos.f[0]=x;pos.f[2]=final_z;}}
    append_vu_render_record(pos.f,uv.f);
    uv.f[0]=width;uv.f[1]=height;
    pos.f[0]+=width;pos.f[1]+=height;
    append_vu_render_record(pos.f,uv.f);
    flush_render_packet_batch();
}


