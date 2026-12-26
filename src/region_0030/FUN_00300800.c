#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    s32 frame;
    u8 launched;
    u8 pending;
    u8 moving;
    u8 bracket_round;
    u16 fighter_id;
    s16 opponent_id;
    u8 reserved0c[8];
} BracketRow;

typedef struct {
    u8 reserved00[0x30];
    f32 horizontal;
} BracketPosition;

typedef struct {
    u8 reserved00[0x44];
    BracketPosition *position;
    u8 reserved48[0x2ec - 0x48];
    BracketRow rows[32];
} BracketOwner;

typedef struct tcb_record {
    u8 reserved00[0x30];
    s32 frame;
    u32 local34;
    u8 reserved38[0x10];
    BracketRow *row;
} tcb_record;

typedef char BracketRowLayout[(sizeof(BracketRow) == 0x14 && offsetof(BracketRow, opponent_id) == 0xa) ? 1 : -1];
typedef char BracketOwnerLayout[(offsetof(BracketOwner, rows) == 0x2ec) ? 1 : -1];
typedef char BracketTaskLayout[(offsetof(tcb_record, row) == 0x48) ? 1 : -1];

extern BracketOwner *D_00470974;
extern s8 D_005D0082[];
extern f32 D_004E0614[];
extern const char D_0046F830[];
extern s32 FUN_00143f20(s32, s32, f32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern tcb_record *register_tcb(void (*)(void *), void (*)(void *), u32, u32, u32, const char *);
extern void retire_tcb_record(void *);
extern void FUN_00300760(void *);

static inline f32 centered_position(f32 extent)
{
    extent /= -2.0f;
    return 200.0f + extent;
}

void FUN_00300800(tcb_record *task)
{
    u32 *frame = (u32 *)((u8 *)task + 0x30);
    f32 horizontal = D_00470974->position->horizontal;
    s32 index;
    s32 bracket_exponent;
    s32 cue_phase = (s32)(*frame)++ % 10;

    if (cue_phase == 1) {
        FUN_00143f20(1, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f)) {
            FUN_00143d60(1, 0, 1, 0);
        }
    }
    index = 0;
    goto test_index;
update_row: {
        s32 row_times_five;
        BracketOwner *owner;
        s32 row_bytes;
        BracketRow *row;
        row_times_five = (s32)((u32)index << 2) + index;
        owner = D_00470974;
        row_bytes = row_times_five << 2;
        row = (BracketRow *)((u8 *)owner + row_bytes + 0x2ec);

        if (row->pending == 0 && row->opponent_id == -1) {
            s32 column = (s8)bracket_exponent;
            s32 bracket_width = 1 << column;
            struct { f32 x; } projection;
            tcb_record *child;
            {
                s32 extent = 400 + (bracket_width - 1) * 100 + column * 5;
                f32 position = centered_position((f32)extent);
                *(f32 *)&projection = position + (f32)((row_times_five + row_bytes) << 2);
            }
            if (!(projection.x - horizontal <= 30.0f)) {
                return;
            }
            child = register_tcb(FUN_00300760, 0, 0x3000, 0x200, 0x2000, D_0046F830);
            child->frame = 0;
            child->local34 = 0;
            child->row = row;
            row->pending = 1;
            row->moving = 1;
        }
        index++;
    }
test_index:
    bracket_exponent = D_005D0082[0];
    if (index < (1 << bracket_exponent)) goto update_row;
    retire_tcb_record(task);
}
