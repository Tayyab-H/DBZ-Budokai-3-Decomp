#include "m2c_prelude.h"

typedef struct {
    u32 reg[2][16];
} ScriptOperandBanks;

u32 resolve_script_operand_token(ScriptOperandBanks *ctx, u8 **pc)
{
    s32 token = **pc;
    u8 *operand;
    s32 offset, low, high;
    *pc += 1;
    switch (token >> 4) {
    case 0:
        return (u32)&ctx->reg[0][token & 0xF];
    case 1:
        operand = *pc;
        *pc += 1;
        return (s32)*(s8 *)operand;
    case 2:
        operand = *pc;
        *pc += 2;
        low = operand[0];
        high = (s8)operand[1];
        return (u32)low | ((u32)high << 8);
    case 3:
        operand = *pc;
        *pc += 4;
        return (u32)operand[0] | ((u32)operand[1] << 8) |
               ((u32)operand[2] << 16) | ((u32)operand[3] << 24);
    case 4:
        return ctx->reg[0][token & 0xF];
    case 5:
        offset = *(s8 *)*pc;
        *pc += 1;
        return (u32)((u8 *)ctx->reg[0][token & 0xF] + offset);
    case 6: {
        u8 lo;
        s8 hi;
        operand = *pc;
        *pc += 2;
        lo = operand[0];
        hi = operand[1];
        offset = lo | (hi << 8);
        return (u32)((u8 *)ctx->reg[0][token & 0xF] + offset);
    }
    case 7:
        offset = ctx->reg[0][((s32)*(s8 *)*pc >> 4) & 0xF];
        *pc += 1;
        return (u32)((u8 *)ctx->reg[0][token & 0xF] + offset);
    }
    return 0;
}
