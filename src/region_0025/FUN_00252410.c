#include "m2c_prelude.h"

typedef struct {
    u8 pad00[0x10];
    s16 kind;
} TaskCommand;

typedef struct {
    u8 pad00[0xC];
    TaskCommand *command;
} TaskBody;

extern void (*D_004501D0[])(TaskBody *);

void FUN_00252410(u8 *task)
{
    TaskBody *body = (TaskBody *)(task + 0x20);
    D_004501D0[body->command->kind](body);
}
