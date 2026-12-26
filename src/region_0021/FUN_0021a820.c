#include "m2c_prelude.h"
#include "ordered_resource_record.h"
typedef union { u128 align; f32 v[4]; u32 words[4]; } Vector;
typedef struct { Vector position,direction,original_direction; u8 *owner; const Vector *source; u8 pad38[8]; OrderedResourceRecord *record; u8 pad44[0x12]; s16 resource; } ResourceNode;
typedef struct { u8 pad00[8]; s32 base_index; u8 pad0C[8]; } ResourceTable;
extern s32 FUN_00243dc0(s32);
extern f32 normalize_xyz_copy_and_return_length(f32 *,const f32 *);
extern void build_half_angle_quaternion(f32 *,const f32 *,const f32 *);
extern void FUN_00209850(void *,s32);
void FUN_0021a820(ResourceNode *node)
{
    Vector result,reference,normal;
    u8 *owner=node->owner;
    const Vector *source=node->source;
    ResourceTable *table;
    s32 index, base_index, side;
    u32 flags;
    OrderedResourceDescriptorRoot *descriptor;
    { Vector *dest=&node->position;
      /* VU0 macro code */
      asm volatile { lqc2 vf1, 0(source)
                     sqc2 vf1, 0(dest) }
    }
    { Vector *dest=&node->direction; const Vector *src=source+1;
      /* VU0 macro code */
      asm volatile { lqc2 vf1, 0(src)
                     sqc2 vf1, 0(dest) }
    }
    { Vector *dest=&node->original_direction; const Vector *src=&node->direction;
      /* VU0 macro code */
      asm volatile { lqc2 vf1, 0(src)
                     sqc2 vf1, 0(dest) }
    }
    index=node->resource;
    table=(ResourceTable *)(u32)FUN_00243dc0(*(s32 *)(owner+0x1350));
    base_index=table->base_index;
    side=*(s32 *)(owner+0x1350);
    descriptor=((OrderedResourceDescriptorRoot **)((u8 *)table+0x14))[base_index+index];
    if (side) flags=0x04000020u; else flags=0x04000010u;
    node->record=create_ordered_resource_record_with_children(descriptor,flags,0);
    if(node->record) {
        reference.v[1]=1.0f; reference.v[3]=1.0f;
        reference.v[0]=0.0f; reference.v[2]=0.0f;
        normalize_xyz_copy_and_return_length(normal.v,node->direction.v);
        { f32 *p=normal.v;
          /* VU0 macro code */
          asm volatile {
            lqc2 vf1, 0(p)
            vsub.xyz vf1, vf0, vf1
            sqc2 vf1, 0(p)
          }
        }
        build_half_angle_quaternion(result.v,reference.v,normal.v);
        FUN_00209850(node->record,(s32)result.v);
    }
}
