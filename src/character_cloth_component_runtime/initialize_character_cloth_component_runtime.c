#include "m2c_prelude.h"
#include <stdint.h>
typedef union ClothVector {u128 align;f32 v[4];} ClothVector;
typedef struct ClothVertex {ClothVector position;u8 reserved10[0x60];u32 flags;u8 reserved74[12];} ClothVertex;
typedef struct ClothGrid {u8 reserved00[0x54];ClothVertex *vertices;u8 reserved58[0x14];s16 height,layers;} ClothGrid;
typedef struct ClothPart {u8 reserved[0x38];s32 motion_index;u8 tail[4];} ClothPart;
typedef struct ClothBinding {s32 motion_index;ClothVertex *vertex;} ClothBinding;
typedef struct ClothNames {u8 reserved00[6];s16 columns;s32 rows;u8 reserved0C[0x14];f32 separation[8];u8 names[0x80];} ClothNames;
typedef struct ClothFactory {u8 reserved00[0x408];const u8 *matrices;} ClothFactory;
typedef struct ClothRuntime {ClothGrid *grid;ClothPart *parts;ClothBinding primary[8];s32 primary_count;ClothBinding secondary[3];s32 part_count;ClothNames *names;ClothFactory *factory;void *resource;} ClothRuntime;
extern s32 allocate_16byte_aligned_block(s32);
extern void map_motion_factory_names_to_indices(s16 *,s32,const void *,const char *const *);
extern void push_vu_register_state(const void *);
extern void pop_vu_register_states(s32);
extern void copy_vu_matrix_stack_top_or_load(const void *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void transform_vectors_with_vu_matrix(const void *);
extern void initialize_character_cloth_solver_state(ClothGrid *);
extern const char *const D_0044A1A0[];
void initialize_character_cloth_component_runtime(ClothRuntime *runtime,ClothFactory *factory,void *resource){
    s16 *indices;const char **names; s32 columns,rows,i,j; ClothFactory *f; s32 t; s32 n0; s32 n1; s32 n2; s32 n3; s32 n4;
    ClothVector step,transformed;
    if(!runtime || !factory || !resource) return;
    runtime->factory=factory;runtime->resource=resource;
    indices=(s16 *)(uintptr_t)(u32)allocate_16byte_aligned_block(runtime->primary_count*2);
    names=(const char **)(uintptr_t)(u32)allocate_16byte_aligned_block(runtime->primary_count*4);
    n0=0;goto test_names;
primary_names:
    names[n0]=(const char *)&runtime->names->names[n0*16];++n0;
test_names:
    if(n0<runtime->primary_count)goto primary_names;
    map_motion_factory_names_to_indices(indices,runtime->primary_count,runtime->factory,names);
    n1=0;goto test_primary;
primary:
    runtime->primary[n1].motion_index=indices[n1];
    runtime->primary[n1].vertex=&runtime->grid->vertices[n1];
    runtime->primary[n1].vertex->flags|=1u;
    ++n1;
test_primary:
    if(n1<runtime->primary_count)goto primary;
    indices=(s16 *)(uintptr_t)(u32)allocate_16byte_aligned_block(6);
    map_motion_factory_names_to_indices(indices,3,runtime->factory,D_0044A1A0);
    n2=0;goto test_secondary;
secondary:
    runtime->secondary[n2].motion_index=indices[n2];++n2;
test_secondary:
    if(n2<3)goto secondary;
    runtime->secondary[1].vertex=&runtime->grid->vertices[runtime->grid->height*(runtime->grid->layers-1)];
    runtime->secondary[2].vertex=&runtime->grid->vertices[(runtime->grid->height-1)+runtime->grid->height*(runtime->grid->layers-1)];
    indices=(s16 *)(uintptr_t)(u32)allocate_16byte_aligned_block(runtime->part_count*2);
    names=(const char **)(uintptr_t)(u32)allocate_16byte_aligned_block(runtime->part_count*4);
    n3=0;goto test_parts;
part_names:
    names[n3]=(const char *)runtime->names+0xC0+n3*32;++n3;
test_parts:
    if(n3<runtime->part_count)goto part_names;
    map_motion_factory_names_to_indices(indices,runtime->part_count,runtime->factory,names);
    n4=0;goto test_indices;
part_idx:
    runtime->parts[n4].motion_index=indices[n4];++n4;
test_indices:
    if(n4<runtime->part_count)goto part_idx;
    f=runtime->factory;
    push_vu_register_state(0);
    t=0;goto test_transforms;
transform:
    transform_vectors_with_vu_matrix(f->matrices+runtime->primary[t].motion_index*64);
    {ClothVertex *dest=runtime->primary[t].vertex;
     /* VU0 macro code */
     asm volatile {sqc2 vf31,0(dest)}
    }
    copy_vu_matrix_stack_top_or_load(0);++t;
test_transforms:
    if(t<runtime->primary_count)goto transform;
    pop_vu_register_states(1);
    save_vu_matrix_and_load_optional(0);
    columns=runtime->names->columns; rows=runtime->names->rows;
    i=0;goto test_columns;
column:
    {ClothVector *dest=&step;
     /* VU0 macro code */
     asm volatile {sqc2 vf0,0(dest)}
    }
    j=1;goto test_rows;
row:
    step.v[0]=0.0f;step.v[1]=0.0f;step.v[2]=runtime->names->separation[j];step.v[3]=1.0f;
    {ClothVector *src=&step; ClothVector *dest=&transformed;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(src)
       vmulax.xyzw acc,vf28,vf1x
       vmadday.xyzw acc,vf29,vf1y
       vmaddz.xyz vf1,vf30,vf1z
       sqc2 vf1,0(dest)}
    }
    {const ClothVertex *src=&runtime->grid->vertices[i+((s16)runtime->grid->height*(j-1))]; ClothVertex *dest=&runtime->grid->vertices[i+((s16)runtime->grid->height*j)]; const ClothVector *delta=&transformed;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(src)
                   lqc2 vf2,0(delta)
                   vadd.xyz vf1,vf1,vf2
                   sqc2 vf1,0(dest)}
    }
    ++j;
test_rows:
    if(j<rows)goto row;
    ++i;
test_columns:
    if(i<columns)goto column;
    /* VU0 macro code */
    asm volatile {vmove.xyzw vf28,vf24
        vmove.xyzw vf29,vf25
        vmove.xyzw vf30,vf26
        vmove.xyzw vf31,vf27}
    initialize_character_cloth_solver_state(runtime->grid);
}
