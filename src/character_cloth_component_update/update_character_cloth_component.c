#include "m2c_prelude.h"
void copy_vu_matrix_stack_top_or_load(const void *);
f32 get_render_scalar_value(void);
f32 get_shared_render_aux_scalar(void);
u8 *get_shared_render_aux_vector(void);
void invert_affine_matrix_or_current_vu_transform(const void *);
s32 is_render_feature_bit_0_set(void);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void select_character_transform_matrix(s32,s32);
void simulate_character_cloth_grid(void *);
void transform_vectors_with_vu_matrix(const void *);
typedef struct MatrixBinding {s32 index;u8 *destination;} MatrixBinding;
typedef struct ClothComponent {
    u8 *cloth; u8 *rows; MatrixBinding bindings[8]; s32 binding_count; s32 transform_index;
    u8 pad50[4]; s32 index0; u8 *source0; s32 index1; u8 *source1;
    s32 row_count; u8 *vertices; u8 *model;
} ClothComponent;
void update_character_cloth_component(ClothComponent *p)
{
    u8 *cloth;
    u8 *model;
    u8 *second_model;
    u8 *base;
    u8 *final_model;
    s32 i;
    s32 j;
    if (p && !is_render_feature_bit_0_set()) {
        cloth=p->cloth;
        model=p->model;
        push_vu_register_state(0);
        i=0;
        goto lg1_0_test;
lg1_0_body:
        {
            s32 index=p->bindings[(u32)i].index;
            transform_vectors_with_vu_matrix(*(u8 **)(model+0x408)+index*64);
            {
                u8 *dst=p->bindings[(u32)i].destination;
                /* VU0 macro code */
asm volatile {
sqc2 vf31, 0(dst)
}
            }
            copy_vu_matrix_stack_top_or_load(0);
        }
lg1_0_next:
        i++;
lg1_0_test:
        if (i<p->binding_count) goto lg1_0_body;
lg1_0_end:;
        pop_vu_register_states(1);
        base=p->vertices+0xc0;
        second_model=p->model;
        push_vu_register_state(0);
        j=0;
        goto lg0_1_test;
lg0_1_body:
        {
            u8 *rows=p->rows;
            u32 row_offset=(u32)j*64u;
            u32 row_address=row_offset+(u32)rows;
            u8 *entry=(u8 *)row_address;
            select_character_transform_matrix((s32)second_model,*(s32 *)(entry+0x38));
            {
                u8 *src=base+(u32)j*32u+0x10;
                u8 *dst=p->rows+(u32)j*64u;
                /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddaz.xyzw acc, vf30, vf1z
vmaddw.xyzw vf1, vf31, vf0w
sqc2 vf1, 0(dst)
}
            }
            copy_vu_matrix_stack_top_or_load(0);
        }
lg0_1_next:
        j++;
lg0_1_test:
        if (j<p->row_count) goto lg0_1_body;
lg0_1_end:;
        pop_vu_register_states(1);
        *(f32 *)(cloth+0x74)=get_shared_render_aux_scalar();
        {
            u8 *src=get_shared_render_aux_vector();
            u8 *dst=cloth+0x10;
            /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
        }
        {
            f32 value=get_render_scalar_value();
            *(f32 *)(cloth+0x70)=value;
            if (!(value<=0.0f)) {
                simulate_character_cloth_grid(cloth);
                final_model=p->model;
                push_vu_register_state(0);
                transform_vectors_with_vu_matrix(*(u8 **)(final_model+0x408)+p->transform_index*64);
                invert_affine_matrix_or_current_vu_transform(0);
                {
                    u8 *table=*(u8 **)(final_model+4);
                    const u8 *src;
                    s32 index=p->index0;
                    u8 *dst;
                    src=p->source0;
                    dst=*(u8 **)(table+0x14)+index*80+16;
                    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddaz.xyzw acc, vf30, vf1z
vmaddw.xyzw vf1, vf31, vf0w
sqc2 vf1, 0(dst)
}
                }
                {
                    u8 *table=*(u8 **)(final_model+4);
                    const u8 *src;
                    s32 index=p->index1;
                    u8 *dst;
                    src=p->source1;
                    dst=*(u8 **)(table+0x14)+index*80+16;
                    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddaz.xyzw acc, vf30, vf1z
vmaddw.xyzw vf1, vf31, vf0w
sqc2 vf1, 0(dst)
}
                }
                pop_vu_register_states(1);
            }
        }
    }
}
