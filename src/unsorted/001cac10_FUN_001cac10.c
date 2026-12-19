typedef struct {
    unsigned char *character_state;
    unsigned first_color;
    unsigned second_color;
    float duration;
    unsigned key;
} FadePayload;

typedef struct {
    unsigned char scheduler_fields[0x30];
    FadePayload payload;
} FadeTask;

typedef struct {
    unsigned char earlier[0x88ec];
    unsigned paused;
} CharacterRuntime;

typedef struct {
    float duration;
    unsigned key;
    unsigned first_color;
    unsigned second_color;
} FadeRecord;

extern CharacterRuntime *g_character_script_runtime_context_pointer_00470570;
extern void insert_character_state_record_by_unsigned_key(unsigned char *state,
                                                          unsigned char *record);

void FUN_001cac10(const FadeTask *task)
{
    const FadePayload *payload = &task->payload;
    FadeRecord record;
    unsigned first;
    float duration;
    unsigned second;
    unsigned key;
    unsigned char *state;

    if (g_character_script_runtime_context_pointer_00470570->paused == 0) {
        key = payload->key;
        duration = payload->duration;
        second = payload->second_color;
        first = payload->first_color;
        state = payload->character_state;
        record.duration = duration;
        record.key = key;
        record.first_color = first;
        record.second_color = second;
        insert_character_state_record_by_unsigned_key(state,
                                                      (unsigned char *)&record);
    }
}
