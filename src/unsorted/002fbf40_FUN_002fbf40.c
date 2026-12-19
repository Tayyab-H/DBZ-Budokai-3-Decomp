#include "m2c_prelude.h"
typedef struct Task Task;
typedef void (*Callback)(Task *);
typedef struct { u32 count; s32 pad04; void *animation; } Port;
typedef struct { u8 pad00[0x30]; Port values; } ActorPort;
typedef struct { u8 pad00[0x40]; ActorPort *port; u8 pad44[0x250]; u32 clock; } Scene;
struct Task { u8 pad[0x1C]; Callback callback; };
extern Scene *D_00470974;
extern void FUN_00284380(void);
extern void FUN_00208f70(void *);
extern s32 FUN_00284120(void);
extern void FUN_002fbe20(Task *);
void FUN_002fbf40(Task *task)
{
    Scene *scene=D_00470974;
    u32 next=scene->clock+1;
    Port *port=&scene->port->values;
    scene->clock=next;
    FUN_00284380();
    FUN_00208f70(port->animation);
    if (FUN_00284120()==4) {
        u32 n=port->count;
        Callback callback=FUN_002fbe20;
        port->count=n+1;
        task->callback=FUN_002fbe20==0 ? (Callback)0 : FUN_002fbe20;
    }
}