#include "m2c_prelude.h"
#include "transform_record_pool.h"
#include "vector_math.h"
typedef union {u128 q;f32 f[4];} Vector;
typedef struct {Vector vectors[4],color[4];} MatrixOutput;
extern TransformRecord50 *D_004702AC;
extern Vector D_0047CAD0;
extern void *memset_001258f8(void *,s32,u32);
static inline void scale_matrix_colour_slot(MatrixOutput *dst, const MatrixOutput *src,
                                            s32 slot, const f32 *alpha)
{
    u8 *destination_base = (u8 *)dst + (u32)slot * 16;
    const u8 *source_base = (const u8 *)src + (u32)slot * 16;
    f32 *destination = (f32 *)(destination_base + 0x40);
    const f32 *source = (const f32 *)(source_base + 0x40);
    scale_vector4(*alpha, destination, source);
}
void build_transform_scene_matrix_vectors(void *output,const TransformSelectionQuery *input,u16 filter) {
    const TransformSelectionQuery *query;
    MatrixOutput *out;
    TransformRecord50 *node;
    struct { Vector scratch; TransformRecord50 *selected[3]; } frame;
    node=D_004702AC;
    memset_001258f8(frame.selected,0,12);
    query=input;
    while(node) {
        if ((u16)filter != 0) {
            if (node->flags & 0xff00) {
                if (!(node->flags & (u16)filter)) {
                    node=node->previous;
                    continue;
                }
            }
        }
        if(update_transform_record_selection(node,query)) {
            s32 pos;
            for(pos=0;pos<3;pos++) {
                if(frame.selected[pos]==0) {frame.selected[pos]=node;break;}
                if(frame.selected[pos]->sort_value<node->sort_value) {
                    s32 j;
                    for(j=1;j>=pos;j--) frame.selected[j+1]=frame.selected[j];
                    frame.selected[pos]=node;
                    break;
                }
            }
        }
        node=node->previous;
    }
    out=(MatrixOutput *)output;
    {
    s32 i;
    for(i=0;i<3;i++) {
        TransformRecord50 *node=frame.selected[i];
        if(node==0) {
            out->color[i].f[0]=0.0f;out->color[i].f[1]=0.0f;out->color[i].f[2]=0.0f;out->color[i].f[3]=1.0f;
            out->color[i].f[3]=0.0f;
        } else {
            switch((u16)node->selection_mode) {
            case 0: {
                Vector *dest=&out->vectors[i];
                const MotionVector4 *source=&node->output_vector;
                /* VU0 macro code */
                asm volatile {lqc2 vf1,0(source)
                              sqc2 vf1,0(dest)}
                break;
            }
            case 1: {
                Vector *dest=&frame.scratch;
                /* VU0 macro code */
                asm volatile {lqc2 vf1,0(query)
                              lqc2 vf2,0(node)
                              vsub.xyz vf1,vf1,vf2
                              sqc2 vf1,0(dest)}
                if(normalize_vector3_in_place(frame.scratch.f)) {
                    Vector *dest=&out->vectors[i];
                    Vector *source=&frame.scratch;
                    /* VU0 macro code */
                    asm volatile {lqc2 vf1,0(source)
                                  sqc2 vf1,0(dest)}
                }
                break;
            }
            }
            out->vectors[i].f[3]=0.0f;
            {
                Vector *dest=&out->color[i];
                const MotionVector4 *source=&node->color_vector;
                /* VU0 macro code */
                asm volatile {lqc2 vf1,0(source)
                              sqc2 vf1,0(dest)}
            }
            scale_matrix_colour_slot((MatrixOutput *)output, out, i, &node->alpha);
            out->color[i].f[3]*=node->alpha;
        }
    }
    }
    out->vectors[3].f[3]=1.0f;
    out->vectors[3].f[0]=0.0f;out->vectors[3].f[1]=0.0f;out->vectors[3].f[2]=0.0f;
    out->vectors[3].f[3]=1.0f;
    {
        Vector *dest=&out->color[3];
        const Vector *source=&D_0047CAD0;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(source)
                      sqc2 vf1,0(dest)}
    }
}

