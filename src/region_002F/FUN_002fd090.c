#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u32 pending;
    s8 mode;
    u8 pad05;
    u8 enabled;
    s8 round;
    s16 identity_a;
    s16 identity_b;
    u8 pad0C[8];
} BracketRow;

typedef struct BracketScene {
    u8 pad00[0x64];
    s16 first;
    s16 second;
    u8 pad68[0x284];
    BracketRow rows[32];
} BracketScene;

typedef char BracketRowExtent[(sizeof(BracketRow) == 0x14) ? 1 : -1];
typedef char BracketRowStart[(offsetof(BracketScene, rows) == 0x2EC) ? 1 : -1];
typedef char BracketSceneExtent[(sizeof(BracketScene) == 0x56C) ? 1 : -1];

#include "dbzb3_bracket_scene.h"
extern s8 D_005CA030[];
extern s8 D_005D0080[];
extern s8 D_005D0081[];

#define RESET_ROW(p) do { \
    BracketRow *row = (p); \
    row->mode = 3; \
    row->pending = 0; \
} while (0)

#define ADVANCE_AND_PAIR(primary, secondary) do { \
    BracketRow *current = initial->rows + (primary); \
    ++current->round; \
    D_00470974->first = primary; \
    RESET_ROW(&D_00470974->rows[secondary]); \
    D_00470974->second = secondary; \
} while (0)

#define RESET_AND_PAIR(secondary, primary) do { \
    BracketRow *current; \
    RESET_ROW(&initial->rows[secondary]); \
    D_00470974->second = secondary; \
    current = D_00470974->rows + (primary); \
    ++current->round; \
    D_00470974->first = primary; \
} while (0)

void FUN_002fd090(s32 result)
{
    BracketScene *initial;
    s32 left;
    s32 right;
    s32 left_identity;
    s32 right_identity;
    s32 bracket_mode;
    const s16 *left_record;
    const u8 *first_identity_field;
    s32 left_stride;
    s32 right_stride;

    initial = D_00470974;
    left = D_005D0080[0];
    first_identity_field = (const u8 *)initial + offsetof(BracketScene, rows) + offsetof(BracketRow, identity_b);
    left_stride = left * (s32)sizeof(BracketRow);
    right = D_005D0081[0];
    left_record = (const s16 *)(first_identity_field + left_stride);
    right_stride = right * (s32)sizeof(BracketRow);
    first_identity_field += right_stride;
    right_identity = *(const s16 *)first_identity_field;
    left_identity = *left_record;

    switch (result) {
        case -1:
            bracket_mode = D_005CA030[0];
            if (bracket_mode == 1) {
                if (left_identity >= 0) {
                    ADVANCE_AND_PAIR(left, right);
                    return;
                }
                ADVANCE_AND_PAIR(right, left);
                return;
            }
            if (bracket_mode == 2) {
                if (left_identity >= 0 && right_identity >= 0) {
                    ADVANCE_AND_PAIR(left, right);
                    return;
                }
                if (left_identity >= 0) {
                    ADVANCE_AND_PAIR(left, right);
                    return;
                }
                ADVANCE_AND_PAIR(right, left);
                return;
            }
            if (left_identity >= 0 && right_identity >= 0) {
                ADVANCE_AND_PAIR(left, right);
                return;
            }
            if (left_identity >= 0) {
                ADVANCE_AND_PAIR(left, right);
                return;
            }
            RESET_AND_PAIR(left, right);
            return;

        case 1:
            bracket_mode = D_005CA030[0];
            if (bracket_mode == 1) {
                if (left_identity >= 0) {
                    RESET_AND_PAIR(left, right);
                    return;
                }
                RESET_AND_PAIR(right, left);
                return;
            }
            if (bracket_mode == 2) {
                if (left_identity >= 0 && right_identity >= 0) {
                    RESET_AND_PAIR(left, right);
                    return;
                }
                if (left_identity >= 0) {
                    RESET_AND_PAIR(left, right);
                    return;
                }
                RESET_AND_PAIR(right, left);
                return;
            }
            if (left_identity >= 0 && right_identity >= 0) {
                RESET_AND_PAIR(left, right);
                return;
            }
            if (left_identity >= 0) {
                RESET_AND_PAIR(left, right);
                return;
            }
            ADVANCE_AND_PAIR(left, right);
            return;

        case 0:
            RESET_ROW(&initial->rows[left]);
            RESET_ROW(&D_00470974->rows[right]);
            D_00470974->second = left;
            D_00470974->first = -1;
            break;
    }
}
