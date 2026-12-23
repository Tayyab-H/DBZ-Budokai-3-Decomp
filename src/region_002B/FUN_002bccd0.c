#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*MenuFrame)(tcb_record *);
struct tcb_record { u8 prefix[0x1C]; MenuFrame frame; };
typedef struct { u64 word[2]; } Prompt16;
typedef struct { s32 word[6]; } Prompt24;
typedef struct { s32 unused[4]; s32 mode, enabled; s32 reserved[6]; } MenuRequest;
typedef struct {
    u8 prefix[0x38];
    u8 prompt_widget[0xC];
    void *rank, *score_low, *score_high, *next_low, *next_high;
    u8 pad58[0x58];
    tcb_record *result_task;
    u8 padB4[0x14];
    void *result_number;
    u8 padCC[0x7C];
    tcb_record *reward_task;
    u8 prompt_context[0xC];
    u8 prompt_aux[0x10];
    u8 prompt_owner[0x10C];
    u32 priority, match;
    u8 pad27C[0xC];
    s32 category;
    u8 pad28C[0xC];
    s32 level;
    u8 pad29C[0x38];
    s32 score, pending_score;
    u8 pad2DC[0x124];
    s32 point_limit, points;
} RankMenu;

extern RankMenu *D_00470910;
extern s8 D_004B4B63[];
extern u8 D_00492FCE[];
extern s32 D_00470118;
extern f32 D_004703BC, D_004E0614[];
extern const s32 *D_00455760[];
extern const Prompt16 D_00455D80, D_00455FF0;
extern const Prompt24 D_00455FD0;
extern s32 D_00511768[], D_005116E8[];
extern char D_0046EDA0[], D_0046ED90[];

extern void FUN_0028ee90(void *, void *, void *, void *, const void *, s32, s32, s32);
extern void FUN_0028eb90(void *, f32, f32);
extern tcb_record *register_tcb(MenuFrame, MenuFrame, u32, u32, u32, const char *);
extern void FUN_002bac80(tcb_record *);
extern void FUN_002bb100(void);
extern void FUN_002bb890(tcb_record *);
extern void FUN_002bb650(tcb_record *);
extern void FUN_002bcbe0(tcb_record *);
extern void FUN_002bfc00(void *);
extern void FUN_00143f20(s32, s32, f32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);

#define SHOW_RANK_PROMPT(packet) FUN_0028ee90(D_00470910->prompt_widget, D_00470910->prompt_context, D_00470910->prompt_aux, D_00470910->prompt_owner, (packet), D_00470910->priority, D_00470910->match, 0x600000)

void FUN_002bccd0(tcb_record *task)
{
    Prompt16 rank_prompt;
    MenuRequest request;
    Prompt24 reward_prompt;
    Prompt16 result_prompt;
    RankMenu *scene;
    s32 score, advance, next;
    s32 *total;
    s32 bonus;
    s32 category, level;
    f32 frame_limit;
    MenuFrame callback;

    scene = D_00470910;
    score = scene->score;
    total = &scene->score;
    advance = scene->pending_score;
    if (!(*(u16 *)(D_00492FCE + *D_004B4B63 * 0xB8) & 0x5000)) {
        frame_limit = (f32)D_00470118 * D_004703BC;
        if (!((f32)advance <= frame_limit))
            advance = (s32)frame_limit;
    }
    score += advance;
    if (score >= 9999999) {
        *total = 9999999;
        score = 9999999;
        D_00470910->pending_score = 0;
    } else {
        *total = score;
        D_00470910->pending_score -= advance;
    }

again:
    {
        scene = D_00470910;
        category = scene->category;
        level = scene->level;
        next = D_00455760[category][level];
        if (next == 0 || level >= 99) goto no_threshold;
        next -= score;
        if (next > 0) goto display;
        if (scene->point_limit == 0) {
            rank_prompt = D_00455D80;
            SHOW_RANK_PROMPT(&rank_prompt);
        }
        ++D_00470910->level;
        ++D_00470910->point_limit;
        ++D_00470910->points;
        FUN_0028eb90(D_00470910->rank, (f32)D_00470910->level, 0.0f);
        goto again;
no_threshold:
        next = 0;
    }
display:
    FUN_0028eb90(scene->score_high, (f32)(score / 10000), 0.0f);
    bonus = score >= 10000 ? 10000 : 0;
    FUN_0028eb90(D_00470910->score_low, (f32)(score % 10000 + bonus), 0.0f);
    FUN_0028eb90(D_00470910->next_high, (f32)(next / 10000), 0.0f);
    bonus = next >= 10000 ? 10000 : 0;
    FUN_0028eb90(D_00470910->next_low, (f32)(next % 10000 + bonus), 0.0f);

    if (D_00470910->pending_score != 0) return;
    if (D_00470910->point_limit == 0) {
        if (D_00511768[0] != 0) {
            reward_prompt = D_00455FD0;
            SHOW_RANK_PROMPT(&reward_prompt);
            FUN_0028eb90(D_00470910->result_number, (f32)D_005116E8[0], 0.0f);
            D_00470910->reward_task = register_tcb(FUN_002bac80, 0, D_00470910->priority + 0x44, 2, D_00470910->match, D_0046EDA0);
            if (FUN_002bb890 == 0) callback = 0; else callback = FUN_002bb890;
            task->frame = callback;
            return;
        }
        if (FUN_002bb650 == 0) callback = 0; else callback = FUN_002bb650;
        task->frame = callback;
        return;
    }

    result_prompt = D_00455FF0;
    SHOW_RANK_PROMPT(&result_prompt);
    D_00470910->result_task = register_tcb((MenuFrame)FUN_002bb100, 0, D_00470910->priority + 0x1E, 2, D_00470910->match, D_0046ED90);
    request.mode = 3;
    request.enabled = 0;
    FUN_002bfc00(&request);
    FUN_00143f20(0, 0, *D_004E0614);
    if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0, 0, 24, 0);
    if (FUN_002bcbe0 == 0) callback = 0; else callback = FUN_002bcbe0;
    task->frame = callback;
}
