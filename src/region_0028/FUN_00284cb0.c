#include "m2c_prelude.h"
typedef union {s128 align;f32 f[4];} RenderQuad;
typedef struct {u8 pad[0x30];s16 kind;u16 flags;} TransformRecord;
typedef struct {TransformRecord *transform;u8 pad4[0xC];s32 x,y,z;u8 pad1C[4];f32 radius;u8 pad24[0xC];} TransformEntry;
typedef struct {u8 pad[0x30];s32 first,second,third;u8 pad3C[4];} MotionEntry;
typedef struct {u8 pad[8];s32 duration;u8 padC[4];} Track;
typedef struct {u8 pad[0x14];Track *tracks;} TrackSource;
typedef struct {u32 mode;u8 pad4[4];f32 elapsed,previous;MotionEntry *entries;} MotionCache;
typedef struct {u8 pad[0x418];s32 count;MotionCache cache;u8 pad430[0x3C];TrackSource *sources[1];} Motion;
typedef struct ResourceDescriptorHeader ResourceDescriptorHeader;
typedef struct {u8 pad8[8];void *source;u8 padC[4];void *mapping;u8 pad14[0xCC];ResourceDescriptorHeader *descriptor;Motion *motion;u8 padE8[8];RenderQuad matrices[8];TransformEntry entries[4];s32 pad230; s32 duration;} SelectionScene;
extern ResourceDescriptorHeader *initialize_resource_descriptor(void *,ResourceDescriptorHeader *);
extern Motion *create_motion_object(ResourceDescriptorHeader *,s32,void *);
extern void populate_object_resource_match_indices(void *,u32,void *);
extern void apply_render_parameter_pair_if_second_nonzero(u32,f32,f32);
extern TransformRecord *allocate_transform_record(void);
extern void build_transform_scene_matrix_vectors(void *,void *,s32);
extern void set_render_context_mode(s32);
extern void set_render_control_flag_0x80(s32);
extern RenderQuad D_004535A0,D_004535B0,D_004535C0,D_0047CAD0;
extern f32 D_0047CADC[];
void FUN_00284cb0(SelectionScene *scene)
{
    RenderQuad position,rotation,color;
    Motion *motion;
    MotionCache *cache;
    s32 i;
    scene->descriptor=initialize_resource_descriptor(scene->source,0);
    scene->motion=create_motion_object(scene->descriptor,0,0);
    populate_object_resource_match_indices(scene->motion,0,scene->mapping);
    {s32 source_index=0; s32 track_index=0; scene->duration=scene->motion->sources[source_index]->tracks[track_index].duration;}
    motion=scene->motion;
    cache=&motion->cache;
    if(cache->mode!=0x10000) {
        s32 cache_index;
        for(cache_index=0;cache_index<motion->count;cache_index++) {
            cache->entries[cache_index].first=-1;
            cache->entries[cache_index].second=-1;
            cache->entries[cache_index].third=-1;
        }
        cache->previous=-1.0f;
    }
    cache->mode=0x10000;
    scene->motion->cache.elapsed=0.0f;
    apply_render_parameter_pair_if_second_nonzero((u32)scene->motion,0.0f,1.0f);
    position=D_004535A0;
    rotation=D_004535B0;
    color=D_004535C0;
    for(i=0;i<4;i++) {
        TransformEntry *entry=&scene->entries[i];
        TransformRecord *record;
        entry->x=0;
        entry->y=0;
        entry->z=0;
        entry->radius=5.0f;
        entry->transform=allocate_transform_record();
        {
            RenderQuad *dest=&D_0047CAD0;
            RenderQuad *src=&color;
            /* VU0 macro code */
            asm volatile {lqc2 vf1,0(src)
                          sqc2 vf1,0(dest)}
        }
        D_0047CADC[0]=0.0f;
        {
            TransformRecord *position_record=entry->transform;
            RenderQuad *dest=(RenderQuad *)((u8 *)position_record+0x10);
            RenderQuad *src=&position;
            /* VU0 macro code */
            asm volatile {lqc2 vf1,0(src)
                          sqc2 vf1,0(dest)}
        }
        {
            TransformRecord *rotation_record=entry->transform;
            RenderQuad *dest=(RenderQuad *)((u8 *)rotation_record+0x20);
            RenderQuad *src=&rotation;
            /* VU0 macro code */
            asm volatile {lqc2 vf1,0(src)
                          sqc2 vf1,0(dest)}
        }
        entry->transform->kind=0;
        record=entry->transform;
        if(((u16)((0x100u<<i)|3))&0x30) record->flags&=0xFFCF;
        record->flags|=(u16)((0x100u<<i)|3);
        build_transform_scene_matrix_vectors(scene->matrices,&entry->x,0);
    }
    set_render_context_mode(1);
    set_render_control_flag_0x80(0);
}
