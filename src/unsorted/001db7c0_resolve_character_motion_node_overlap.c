#include "m2c_prelude.h"
#include "vector_math.h"

typedef union { u128 alignment; f32 values[4]; } MotionNodeVector;
typedef struct {
    u8 pad00[4];
    u16 flags;
    u8 pad06[2];
    u8 radius;
} MotionNodeSpec;
typedef struct {
    u32 kind;
    MotionNodeSpec described;
} MotionNodeRecord;
typedef struct MotionNode {
    MotionNodeVector a, b;
    const MotionNodeRecord *record;
    u8 pad24[8];
    struct MotionNode *next;
} MotionNode;
typedef struct {
    u8 pad000[0x1A0];
    MotionNode *nodes;
    u8 pad1a4[6];
    s8 restriction;
    u8 pad1ab[0xE9];
    const f32 *scale;
} MotionBank;
typedef struct MotionActor {
    u8 pad000[0x130];
    MotionNodeVector contact;
    u8 pad140[0x7E0];
    MotionBank bank;
    u8 padbb8[0x79C];
    struct MotionActor *opponent;
    u8 pad1358[0x454];
    s32 rotation;
    u8 pad17b0[0x854];
    s8 hard_contact;
    u8 pad2005[2];
    s8 has_contact;
} MotionActor;

extern u8 *D_00470570;

s32 resolve_character_motion_node_overlap(MotionActor *actor)
{
    MotionNode *own, *other;
    MotionBank *bank = &actor->bank;
    MotionBank *opponent = &actor->opponent->bank;
    MotionNodeVector point, step;

    f32 degrees;
    s32 angled;
    if (actor->bank.nodes == 0 || opponent->nodes == 0)
        return 0;
    degrees = 360.0f * ((f32)actor->rotation / 65536.0f);
    /* Only headings outside the open side-angle window perform these tests. */
    if (degrees > 90.0f && degrees < 270.0f)
        angled = 1;
    else
        angled = 0;
    if (angled != 0)
        return 0;
    { {

            own = bank->nodes;
            goto own_test;
own_loop: {

                const MotionNodeRecord *record = own->record;
                const MotionNodeSpec *spec = &record->described;
                f32 radius;
                s32 found, sample;
                if (record->described.flags & 4)
                    goto own_body;
                own = own->next;
                goto own_test;
own_body:
                if (spec->radius != 0)
                    radius = 0.1f * (f32)(u32)spec->radius;
                else
                    radius = 2.0f;
                radius *= *actor->bank.scale;
                {
                    f32 *out = step.values;
                    f32 *a = own->a.values;
                    f32 *b = own->b.values;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(a)
                        lqc2 vf2, 0(b)
                        vsub.xyz vf1, vf1, vf2
                        sqc2 vf1, 0(out)
                    }
                }
                scale_vector4(0.5f, step.values, step.values);
                {
                    f32 *out = point.values;
                    f32 *b = own->b.values;
                    f32 *offset = step.values;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(b)
                        lqc2 vf2, 0(offset)
                        vadd.xyz vf1, vf1, vf2
                        sqc2 vf1, 0(out)
                    }
                }
                found = 0;
                for (sample = 0; sample < 2; ++sample) {
                    other = opponent->nodes;
                    goto other_test;
other_loop: {

                        const MotionNodeRecord *record = other->record;
                        const MotionNodeSpec *other_spec = &record->described;
                        f32 reach, distance;
                        if (!(record->described.flags & 0x10A))
                            goto other_body;
                        other = other->next;
                        goto other_test;
other_body:
                        if (other_spec->radius != 0)
                            reach = 0.1f * (f32)(u32)other_spec->radius;
                        else
                            reach = 2.0f;
                        reach *= *actor->opponent->bank.scale;
                        distance = squared_distance_between_xyz_points(other->a.values, point.values);
                        {
                        f32 total = radius + reach;
                        if (distance <= total * total) {
                            f32 *out = actor->contact.values;
                            f32 *cur = point.values;
                            f32 half = 0.5f;
                            u32 bits;
                            f32 *in = other->a.values;
                            /* VU0 macro code */
                            asm {
                                lqc2 vf1, 0(in)
                                lqc2 vf2, 0(cur)
                                mfc1 bits, half
                                qmtc2 bits, vf3
                                vsub.xyz vf2, vf2, vf1
                                vaddax.xyz acc, vf1, vf0x
                                vmaddx.xyz vf1, vf2, vf3x
                                sqc2 vf1, 0(out)
                            }
                            if (opponent->restriction > 0 && *(s32 *)(D_00470570 + 0x88F8) == 4)
                                return 1;
                            found = 1;
                            actor->has_contact = 1;
                            goto other_done;
                        }
                        }
                        if (actor->hard_contact) {
                            found = 1;
                            actor->has_contact = 1;
                            goto other_done;
                        }
                    }
other_next:
                    other = other->next;
other_test:
                    if (other != 0)
                        goto other_loop;
other_done:
                    if (found)
                        break;
                    {
                        f32 *cur = point.values;
                        f32 *offset = step.values;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(cur)
                            lqc2 vf2, 0(offset)
                            vadd.xyz vf1, vf1, vf2
                            sqc2 vf1, 0(cur)
                        }
                    }
                }
            }
own_next:
            own = own->next;
own_test:
            if (own != 0)
                goto own_loop;
        }
    }
    return 0;
}
