typedef struct {
    unsigned char pad00[0x10];
    short character;
    unsigned char pad12[0x22];
    short accepted_action_count;
    short actions[7];
    unsigned char pad44[0xc];
} BattleActionRow;

typedef struct {
    unsigned char pad00[0x150];
    short count;
} BattleActionConfig;

typedef struct {
    unsigned long long character_bits;
    unsigned char pad08[3];
    unsigned char flags;
    unsigned char pad0C[1];
    unsigned char available;
    unsigned char pad0E[0x1a];
} CharacterActionInfo;

extern const char D_00468360[];
extern const CharacterActionInfo D_004E0660[];
extern unsigned char *allocate_pool_block(int, unsigned int, const char *, int);
extern void *memset_001258f8(void *, int, unsigned int);
extern void release_pool_block(void *);

void FUN_001abf10(BattleActionConfig *config)
{
    short *new_var;
    int count;
    char new_var3;
    unsigned char *cursor;
    BattleActionRow *row;
    short *actions;
    BattleActionConfig *new_var5;
    int scan;
    BattleActionRow *new_var2;
    int *copies;
    int n;
    int i;
    const CharacterActionInfo *new_var4;
    short *slot;

    cursor = (unsigned char *)config;
    count = config->count;
    new_var3 = 1;
    if (count >= (0 + new_var3)) {
        count = config->count;
    } else {
        count = 2;
    }
    copies = (int *)allocate_pool_block(0x980, 0U, D_00468360, 5062);

    for (n = 0; n < count; n++, cursor += 0x50) {
        row = (BattleActionRow *)(cursor + 0x10);
        actions = row->actions;
        memset_001258f8(copies, 0, 0x980U);
        row->accepted_action_count = 0;

        for (i = 0, slot = actions; i < 7; i++, slot++) {
            int id = *slot;
            if (id <= 0 || id >= 595) {
                *slot = 0;
            } else {
                unsigned int character = (unsigned int)row->character;
                const CharacterActionInfo *info = &D_004E0660[id];
                new_var4 = info;
                if (!(new_var4->character_bits & (1ULL << character))) {
                    *slot = 0;
                } else if (info->available <= 0) {
                    *slot = 0;
                } else {
                    int *uses = &copies[id];
                    int current = *uses;
                    if (current > 0 && (current == 2 || !(info->flags & 8U))) {
                        *slot = 0;
                    } else {
                        (*uses)++;
                        row->accepted_action_count++;
                    }
                }
            }
        }

        {
            int scan;
            int following;
            short *scan_slot;
            scan = 0;
            for (scan_slot = actions; scan < 7; scan++, scan_slot++) {
                if (*scan_slot <= 0) {
                    for (following = scan + 1; following < 7; following++) {
                        actions[following - 1] = actions[following];
                    }
                    actions[6] = 0;
                }
            }
        }
    }
    release_pool_block(copies);
}
