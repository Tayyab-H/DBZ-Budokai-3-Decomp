#include "m2c_prelude.h"
#include <stddef.h>

typedef struct EffectRecord EffectRecord;
typedef struct RenderState {
    u8 pad0[0x2c]; u32 flags;
    u8 pad30[6]; s16 state;
    u8 pad38; s8 active;
    u8 pad3a[6];
    u8 *first, *second, *third;
    u8 pad4c[0xb4]; s16 mode;
} RenderState;
typedef struct RenderBank {
    u8 pad0[8];
    s32 initial_header_index;
    u8 padc[8];
    u8 *headers[48];
    void *descriptors[48];
    u8 *translation_header;
    u8 *descriptor_context;
    s32 translation_slot;
    u8 *state14_header;
} RenderBank;
typedef struct RenderContext {
    u128 position;
    u8 pad10[0xc0];
    u8 *translation_header;
    u8 *descriptor_context;
    s32 translation_slot;
    u8 paddc[0xc8];
    u8 *secondary;
    u8 pad1a8[8];
    u8 *primary;
    u8 pad1b4[8];
    u32 flags;
} RenderContext;
typedef char VerifyMode[(offsetof(RenderState,mode)==0x100)?1:-1];
typedef char VerifyBank[(sizeof(RenderBank)==0x1a4&&offsetof(RenderBank,translation_header)==0x194)?1:-1];
typedef char VerifyContext[(offsetof(RenderContext,flags)==0x1bc)?1:-1];

void FUN_00209b50(EffectRecord *, const u128 *, s32);
void FUN_00209e50(s32);
s32 FUN_00243dc0(s32);
void FUN_002bdc50(void);
void compose_vu_translation_from_three_axes(f32, f32, f32);
void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void set_descriptor_context_pointer(void *);
void set_resource_translation_context(u8 *, s32);
extern u8 *D_0046FE44;
extern s32 D_0046FE48;
extern RenderContext *D_0047011C;
extern s32 D_00470238;

void FUN_002bf610(void)
{
    union { u128 aligned; f32 xyz[4]; } pos;
    RenderState *state;
    RenderBank *bank;
    RenderContext *context;
    u8 *record;
    const u8 *position;
    u8 *matrix;
    s32 i;

    bank = (RenderBank *)(u32)D_0046FE48;
    state = (RenderState *)D_0046FE44;
    if (!(state->flags & 1u) && state->mode == 1) {
        if (state->state != 14) {
            if (!state->active)
                return;
            FUN_00209e50(0);
            push_vu_register_state(0);
            D_00470238 = 0;
            {
                RenderContext *translation = D_0047011C;
                u8 *header = translation->translation_header;
                if (header)
                    set_resource_translation_context(header, translation->translation_slot);
            }
            record = D_0047011C->descriptor_context;
            if (record)
                set_descriptor_context_pointer(record);
            context = D_0047011C;
            record = context->primary;
            if (record) {
                FUN_00209b50((EffectRecord *)record, &context->position, 1);
                dispatch_descriptor_record_phase_callbacks(D_0047011C->primary);
            }
            set_resource_translation_context(bank->translation_header, bank->translation_slot);
            record = bank->descriptor_context;
            if (record)
                set_descriptor_context_pointer(record);
            if (D_0047011C->flags & 1u) {
                matrix = (u8 *)&pos;
                /* VU0 macro code */
                asm volatile {
                    sqc2 vf0, 0(matrix)
                }
                compose_vu_translation_from_three_axes(pos.xyz[0], pos.xyz[1], pos.xyz[2]);
            } else {
                position = (const u8 *)D_0047011C;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(position)
                    vmulax.xyzw ACC, vf28, vf1x
                    vmadday.xyzw ACC, vf29, vf1y
                    vmaddaz.xyzw ACC, vf30, vf1z
                    vmaddw.xyzw vf31, vf31, vf0w
                }
            }
            record = state->first;
            if (record)
                dispatch_descriptor_record_phase_callbacks(record);
            record = state->second;
            if (record)
                dispatch_descriptor_record_phase_callbacks(record);
            record = state->third;
            if (record)
                dispatch_descriptor_record_phase_callbacks(record);
            pop_vu_register_states(1);
        } else {
            FUN_002bdc50();
        }

        if ((D_0047011C->flags & 2u) && D_0047011C->secondary) {
            i = 0;
            {
                RenderBank *secondary_bank = (RenderBank *)(u32)FUN_00243dc0(i);
                s32 initial_header_index = secondary_bank->initial_header_index;
                s32 slot = i * 0x600 + 0x03004000;
                u8 *header = secondary_bank->headers[initial_header_index];
                D_00470238 = 0;
                set_resource_translation_context(header, slot);
                FUN_00209e50(0);
                push_vu_register_state(0);
                position = (const u8 *)D_0047011C;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(position)
                    vmulax.xyzw ACC, vf28, vf1x
                    vmadday.xyzw ACC, vf29, vf1y
                    vmaddaz.xyzw ACC, vf30, vf1z
                    vmaddw.xyzw vf31, vf31, vf0w
                }
                dispatch_descriptor_record_phase_callbacks(D_0047011C->secondary);
                pop_vu_register_states(1);
            }
        }
    }
}
