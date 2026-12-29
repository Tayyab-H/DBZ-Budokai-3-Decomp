#include "common.h"
typedef struct { f32 x,y,z,w; } Vec __attribute__((aligned(16)));
typedef struct { Vec row[4]; } Matrix;
typedef struct { Vec rot,pos,scale; } Pose;
typedef struct { Pose pose; u8 tail[16]; } Key;
typedef struct MotionFactoryDescriptor {u8 pad[0x10];s32 count;u8 *hierarchy;} Factory;
typedef struct { Matrix matrix; Pose pose; u8 tail[16]; } Joint;
typedef struct {s32 selector;u8 pad4[8];f32 prev;Key *entries;u8 pad14[0xC];} ParameterSet;
typedef struct MotionObject {s32 initial;Factory *factory;Joint *record[0x100];Matrix *matrices;s32 factory_entry,index,state,count;ParameterSet primary,secondary;Joint *transforms;u8 *alternate;Matrix *inverse;u8 *following;u8 pad46c[0x40];s32 last;u8 fixed_tail[0x2000];} Motion;
extern s32 D_00470304;
extern u8 *D_00470300;
extern const char D_0045F520[],D_0045F530[];
extern const u8 D_003F0800[];
extern u32 motion_object_storage_size(void *,u32);
extern u8 *allocate_pool_block(s32,u32,const char *,s32);
extern void *memset_001258f8(void *,s32,u32);
extern s32 find_motion_factory_entry(const Factory *,const char *);
extern void initialize_motion_parameter_records(void *,ParameterSet *);
extern void initialize_identity_matrix(void *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void build_motion_object_matrix_hierarchy(u8 *);
extern void invert_affine_matrix_or_current_vu_transform(void *);
extern void apply_motion_object_blend(Motion *,f32,f32);
void *initialize_motion_object(Factory *factory,u32 flags,Motion *object)
{
    s32 count=factory->count;
    u32 size=motion_object_storage_size(factory,flags);
    s32 header_size=sizeof(Motion);
    u8 *cursor;
    Joint *r;
    s32 i,j;
    object=object ? object : (Motion *)allocate_pool_block((s32)size,0,D_0045F520,0xC6);
    memset_001258f8(object,0,size);
    object->initial=D_00470304;
    D_00470304=0;
    object->factory=factory;
    cursor=(u8 *)object+header_size;
    object->matrices=(Matrix *)cursor;
    cursor+=factory->count<<6;
    object->transforms=(Joint *)cursor;
    cursor+=count<<7;
    if(flags&2) {
        object->alternate=cursor;
        cursor+=count<<7;
    }
    object->primary.entries=(Key *)cursor;
    cursor+=count<<6;
    if(flags&1) {
        object->secondary.entries=(Key *)cursor;
        cursor+=count<<6;
    }
    if(flags&4) {
        object->inverse=(Matrix *)cursor;
        cursor+=factory->count<<6;
        object->following=cursor;
    }
    object->factory_entry=find_motion_factory_entry(factory,D_0045F530);
    object->index=-1;
    {
        s32 slot;
        for(slot=0;slot<factory->count;slot++) object->record[slot]=&object->transforms[slot];
    }
    *(u32 *)&object->primary.prev=0xBF800000;
    *(u32 *)&object->secondary.prev=0xBF800000;
    object->state=0;
    object->count=count;
    initialize_motion_parameter_records(object,&object->primary);
    if(object->secondary.entries) initialize_motion_parameter_records(object,&object->secondary);
    object->last=-1;
    for(i=0;i<count;i++) {
        r=&object->transforms[i];
        initialize_identity_matrix(&r->matrix);
        {
            Vec *first=&r->pose.rot;
            /* VU0 macro code */
            asm volatile {
                sqc2 vf0, 0(first)
            }
        }
        {
            Vec *second=&r->pose.pos;
            /* VU0 macro code */
            asm volatile {
                sqc2 vf0, 0(second)
            }
        }
        r->pose.scale.x=1.0f;
        r->pose.scale.y=1.0f;
        r->pose.scale.z=1.0f;
        r->pose.scale.w=1.0f;
    }
    if(object->inverse) {
        D_00470300=(u8 *)object->matrices;
        push_vu_register_state(D_003F0800);
        build_motion_object_matrix_hierarchy(object->factory->hierarchy);
        for(j=0;j<factory->count;j++) {
            Matrix *p=&object->matrices[j];
            /* VU0 macro code */
            asm volatile {
                lqc2 vf28, 0(p)
                lqc2 vf29, 0x10(p)
                lqc2 vf30, 0x20(p)
                lqc2 vf31, 0x30(p)
            }
            invert_affine_matrix_or_current_vu_transform(0);
            {
                Matrix *dest=&object->inverse[j];
                /* VU0 macro code */
                asm volatile {
                    sqc2 vf28, 0(dest)
                    sqc2 vf29, 0x10(dest)
                    sqc2 vf30, 0x20(dest)
                    sqc2 vf31, 0x30(dest)
                }
            }
        }
        pop_vu_register_states(1);
    }
    apply_motion_object_blend(object,0.0f,1.0f);
    return object;
}
