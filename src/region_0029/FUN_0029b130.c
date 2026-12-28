#include "m2c_prelude.h"
typedef union {u128 alignment; f32 f[4];} Vec;
typedef struct {u8 pad00[0x1C]; Vec *position;} PositionNode;
typedef struct {u8 pad00[4]; PositionNode *node;} LinkNode;
typedef struct {u8 pad00[0xB0]; LinkNode *link;} RenderRoot;
typedef struct {u8 pad00[0x1C]; RenderRoot *root;} RenderHandle;
typedef struct {u8 pad00[0x14]; s32 relative_table,first_id;} Archive;
typedef struct {u8 pad00[0x10]; s16 width,height;} Record;
typedef struct {u8 pad00[0x64]; RenderHandle *handle; Archive *archive; u8 pad6C[0x48]; s32 group;} GalleryState;
extern const s16 D_00453F12[];
extern GalleryState *D_004708BC;
extern void FUN_00136e80(u32,const void *,s32,u64,u64);
extern void append_vu_render_record(const f32 *,const f32 *);
extern void flush_render_packet_batch(void);
void FUN_0029b130(void) {
    Vec pos,uv;
    f32 width,height;
    Archive *archive;
    s32 id;
    Record *record;
    {
        Vec *out=&pos;
        const Vec *in=D_004708BC->handle->root->link->node->position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(in)
            sqc2 vf1,0(out)
        }
    }
    id=D_00453F12[D_004708BC->group*4];
    archive=D_004708BC->archive;
    record=(Record *)((u8 *)archive+((s32 *)((u32)archive->relative_table+(u32)archive))[id-archive->first_id]);
    width=(f32)record->width;
    height=(f32)record->height;
    FUN_00136e80(0x40000C24,0,id,0x44,5);
    {
    f32 x;
    f32 half=0.5f;
    f32 dx;
    f32 z=pos.f[2]-10.0f;
    f32 y;
    uv.f[0] = 0.0f;
    uv.f[1] = 0.0f;
    x = pos.f[0];
    dx = half * width;
    uv.f[2] = 1.0f;
    uv.f[3] = 1.0f;
    pos.f[2] = z;
    dx=x-dx;
    y=pos.f[1];
    pos.f[0]=dx;
    pos.f[1] = y - (half * height);
    }
    append_vu_render_record(pos.f,uv.f);
    uv.f[0]=width; uv.f[1]=height;
    pos.f[0]+=width; pos.f[1]+=height;
    append_vu_render_record(pos.f,uv.f);
    flush_render_packet_batch();
}


