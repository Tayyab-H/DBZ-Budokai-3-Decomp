#include "m2c_prelude.h"
#include "ordered_resource_record.h"
typedef struct Record Record;
typedef union Vec4 {u128 quad; f32 v[4];} Vec4;
typedef struct { s32 flags; u8 gap[0xC]; Vec4 position,rotation; s32 resource; u8 gap34[4]; s32 child; u8 tail[0x44]; } Payload1;
typedef struct { s32 flags,resource,child; u8 tail[0x74]; } Payload2;
typedef struct { u8 pad[0x20]; u32 flags; u8 gap[0xC]; Payload1 payload; } Record1;
typedef struct { u8 pad[0x20]; u32 flags; u8 gap[0xC]; Payload2 payload; } Record2;
extern Vec4 D_0044B5D0,D_0044B5E0;
extern s32 D_0051CD0C[];
extern const char D_004697F8[],D_00469808[];
extern void FUN_001f1890(u8 *),FUN_001f1a00(u8 *),FUN_001f2150(u8 *),FUN_001f22a0(u8 *);
extern Record *register_priority_ordered_record(u32,const char *,s32,void (*)(u8 *),void (*)(u8 *));

extern s32 get_resource_header_entry(u8 *,s32);
extern void *memset_001258f8(void *,s32,u32);
extern f32 normalize_xyz_copy_and_return_length(f32 *,const f32 *);
extern void build_half_angle_quaternion(float *,const float *,const float *);
extern void FUN_00209a90(u8 *,const void *);
extern void FUN_00209850(void *,s32);
void FUN_001f4c20(s32 actor_index,Vec4 *pos,Vec4 *dir,s32 flags)
{
    s32 res=*D_0051CD0C;
    Vec4 first_unit,first_axis,quat,second_unit,second_axis;
    s32 header,rec;
    header=get_resource_header_entry((u8 *)res,0x200);
    rec=header ? (s32)create_ordered_resource_record_with_children((OrderedResourceDescriptorRoot *)header,0x02000001,0) : 0;
    if(rec) {
        Payload1 *first_payload;
        Record1 *record=(Record1 *)register_priority_ordered_record(0x85000000,D_004697F8,0,FUN_001f1890,FUN_001f1a00);
        record->flags&=~0x800;
        record->flags|=0x800;
        memset_001258f8(&record->payload,0,0x80);
        record->payload.child=rec;
        first_payload=&record->payload;
        first_payload->resource=get_resource_header_entry((u8 *)res,0x280);
        first_payload->flags=flags;
        {
            Vec4 *destination=&first_payload->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(pos)
                sqc2 vf1,0(destination)
            }
        }
        first_axis=D_0044B5D0;
        normalize_xyz_copy_and_return_length(first_unit.v,dir->v);
        build_half_angle_quaternion(first_payload->rotation.v,first_axis.v,first_unit.v);
    }
    header=get_resource_header_entry((u8 *)res,0x201);
    if(header) { s32 created=(s32)create_ordered_resource_record_with_children((OrderedResourceDescriptorRoot *)header,0x02000001,0); rec=created; }
    else rec=0;
    if(rec) {
        Payload2 *second_payload;
        Record2 *record=(Record2 *)register_priority_ordered_record(0x85000000,D_00469808,0,FUN_001f2150,FUN_001f22a0);
        record->flags&=~0x800;
        record->flags|=0x800;
        memset_001258f8(&record->payload,0,0x80);
        record->payload.child=rec;
        second_payload=&record->payload;
        second_payload->resource=get_resource_header_entry((u8 *)res,0x280);
        second_payload->flags=flags;
        FUN_00209a90((u8 *)second_payload->child,pos);
        second_axis=D_0044B5E0;
        normalize_xyz_copy_and_return_length(second_unit.v,dir->v);
        build_half_angle_quaternion(quat.v,second_axis.v,second_unit.v);
        FUN_00209850((void *)second_payload->child,(s32)&quat);
    }
}
