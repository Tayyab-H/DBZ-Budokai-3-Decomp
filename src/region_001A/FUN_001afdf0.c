#include "m2c_prelude.h"

void initialize_identity_matrix(s32);
void FUN_001a87a0(void);
void prepare_dual_context_records(s32);
void configure_view_projection_state(void *, f32, f32);
void transform_four_vectors_with_two_global_matrices(void *);
void FUN_00209e50(void *);
extern u8 *D_00470570;

void FUN_001afdf0(void)
{
    u8 *p = D_00470570;
    f32 x;
    initialize_identity_matrix(0);
    FUN_001a87a0();
    prepare_dual_context_records(0);
    if (*(s8 *)(D_00470570 + 0x8975) != 1) {
        configure_view_projection_state(p, 0.0f, 0.0f);
        transform_four_vectors_with_two_global_matrices(p + 0x60);
        FUN_00209e50(p + 0x60);
        if (*(s32 *)(p + 0x88EC) == 0) {
            if (*(s8 *)(p + 0x8AB2)) {
                x = (*(f32 *)(p + 0x8930) += 0.07f * *(f32 *)(p + 0x88F0));
                if (!(x <= 1.0f)) *(f32 *)(p + 0x8930) = 1.0f;
            } else {
                x = (*(f32 *)(p + 0x8930) -= 0.1f * *(f32 *)(p + 0x88F0));
                if (x < 0.0f) *(f32 *)(p + 0x8930) = 0.0f;
            }
            if (*(s32 *)(p + 0x8928) == 0x200800) {
                x = *(f32 *)(p + 0x8930);
                *(f32 *)(p + 0x892C) = 0.75f * (x * x);
            } else {
                x = *(f32 *)(p + 0x8930);
                *(f32 *)(p + 0x892C) = x * x;
            }
        }
    }
}
