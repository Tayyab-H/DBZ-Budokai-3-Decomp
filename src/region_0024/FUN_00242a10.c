#include "m2c_prelude.h"
extern u8 *D_00470570, *D_0046FE44, *D_0046FE48;
extern s32 D_00470238;
void save_vu_matrix_and_load_optional(const void *);
void apply_quaternion_transform_to_vu_matrix(const void *,const void *);
void set_resource_translation_context(const void *, u32);
void dispatch_descriptor_record_phase_callbacks(u8 *);
typedef struct {u8 pad0[0x50]; u8 quaternion[16]; u8 translation[16]; u8 *resourceA,*resourceB; s32 matrix_index; u8 pad7C[4];} Row;
typedef struct {u8 pad0[0x1A0];u8 *resource;} Motion;
void FUN_00242a10(void) {
    Row *entry;
    Motion *motion;
    u32 index;
    u8 *actor;
    s32 i;
    u32 offsetE;
    u8 *row_base;
    u32 offsetM;
    u32 offsetA;
    u8 *entries;
    u8 *base;
    u8 *captured_rows;
    u8 *motions;
    u8 *record;
    if (*(s8 *)(D_00470570+0x8975)==1) return;
    for (i=0;i<*(s16 *)(D_0046FE44+0x102);++i) {
        offsetA = (u32)i * 0x2020;
        captured_rows = D_0046FE44;
        entries = D_00470570;
        base = entries;
        index = (u32) i;
        row_base = captured_rows;
        offsetM = index;
        offsetM = offsetM * 0x1A4;
        offsetE = index * 0x80;
        entries = row_base;
        record = D_0046FE48;
        base += offsetA;
        motions = record;
        entry = (Row *)(entries + offsetE);
        actor = base + 0x830;
        motion = (Motion *)(motions + offsetM);
        if (*(s8 *)(base+0x14ED)==0 && *(s32 *)(actor+0xB9C)==0xE) {
            save_vu_matrix_and_load_optional(0);
            apply_quaternion_transform_to_vu_matrix(entry->quaternion,entry->translation);
            D_00470238=0;
            set_resource_translation_context(motion->resource,0x03003000u);
            record=entry->resourceA;
            if (record) dispatch_descriptor_record_phase_callbacks(record);
            record=entry->resourceB;
            if (record) dispatch_descriptor_record_phase_callbacks(record);
            /* VU0 macro code */
            asm volatile {
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }
    }
}

