#include "battle_low_5.h"

static const struct px_pokemon_api *mem(const struct px_battle_low_5_api *api)
{
    return api->base->memory;
}

static uint32_t load32(uint32_t a, const struct px_battle_low_5_api *api)
{
    return mem(api)->load32(mem(api)->user, a);
}

static void store8(uint32_t a, uint32_t v, const struct px_battle_low_5_api *api)
{
    mem(api)->store8(mem(api)->user, a, (uint8_t)v);
}

static void store16(uint32_t a, uint32_t v, const struct px_battle_low_5_api *api)
{
    mem(api)->store16(mem(api)->user, a, (uint16_t)v);
}

static void store32(uint32_t a, uint32_t v, const struct px_battle_low_5_api *api)
{
    mem(api)->store32(mem(api)->user, a, v);
}

static uint32_t call(const struct px_battle_low_5_api *api, uint32_t target, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return api->base->call(api->base->user, target, a, b, c, d);
}

static void trap(const struct px_battle_low_5_api *api)
{
    api->abort(api->base->user);
}

/* The battler the first argument word names: an entry of the table at ctx+8, with the original's two traps. */
static uint32_t battler(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    const uint32_t id = load32(args, api) & 0xff;
    const uint32_t table = load32(ctx + 8, api);
    if (id >= 0x18) trap(api);
    const uint32_t slot = table + 4 * id + 0x84;
    if (load32(slot, api) == 0) trap(api);
    return load32(slot, api);
}

uint32_t px_battle_command_10807814(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    store16(p + 0x10, 0, api);
    call(api, 0x108003fc, load32(p, api), 0, 0, 0);
    return 1;
}

uint32_t px_battle_command_10808524(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    store16(p + 0x12, load32(args + 4, api), api);
    return 1;
}

/* 108086b0 and 1080c020: two steps; step 0 runs a service and advances, step 1 asks another and answers its yes. */
static uint32_t two_steps(uint32_t ctx, uint32_t step, uint32_t first, uint32_t first_arg, uint32_t second,
                          const struct px_battle_low_5_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        call(api, first, load32(ctx + 0xc8, api), first_arg, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, second, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

uint32_t px_battle_command_108086b0(uint32_t ctx, uint32_t step, const struct px_battle_low_5_api *api)
{
    return two_steps(ctx, step, 0x10876308, 2, 0x108762f4, api);
}

uint32_t px_battle_command_10808ab4(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    call(api, 0x1082a974, battler(ctx, args, api), 0, 0, 0);
    return 1;
}

uint32_t px_battle_command_10809888(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    const uint32_t code = load32(args, api) & 0xff;
    const uint32_t value = load32(args + 4, api);
    const uint32_t object = load32(ctx + 0x40, api);
    if (code >= 0xb) trap(api);
    if (code == 0xa) trap(api);
    call(api, 0x108712c0, object, code, value, 0);
    return 1;
}

uint32_t px_battle_command_1080b244(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    const uint32_t code = load32(args, api) & 0xff;
    const uint32_t table = load32(ctx + 8, api);
    if (code >= 4) trap(api);
    call(api, 0x10870554, load32(ctx, api), table + 28 * code + 4, code, 0);
    return 1;
}

uint32_t px_battle_command_1080c020(uint32_t ctx, uint32_t step, const struct px_battle_low_5_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        call(api, 0x1083e800, load32(ctx + 0xc8, api), 0, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x1083c984, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

uint32_t px_battle_command_1080c074(uint32_t ctx, const struct px_battle_low_5_api *api)
{
    const uint32_t object = load32(ctx, api);
    store8(object + 0x7d8, 1, api);
    store8(object + 0x7d9, 1, api);
    store32(object + 0x7e0, load32(load32(object + 0x10, api) + 0x40, api), api);
    call(api, 0x1080046c, 0xa, 0, 0, 0);
    return 1;
}

/* 1080c618 and 1080cc30: set or clear one byte of the 5 x 10 table, both indices checked. */
static uint32_t flag_byte(uint32_t args, uint32_t value, const struct px_battle_low_5_api *api)
{
    const uint32_t a = load32(args, api) & 0xff;
    const uint32_t b = load32(args + 4, api) & 0xff;
    if (b < 10 && a < 5) store8(api->flag_table + 10 * a + b, value, api);
    else trap(api);
    return 1;
}

uint32_t px_battle_command_1080c618(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    (void)ctx;
    return flag_byte(args, 1, api);
}

uint32_t px_battle_command_1080cc30(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    (void)ctx;
    return flag_byte(args, 0, api);
}

uint32_t px_battle_command_1080c960(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_5_api *api)
{
    const uint32_t n = load32(step, api);
    const uint32_t object = load32(ctx + 0xc8, api);
    if (n == 0) {
        call(api, 0x1083b030, object, load32(args, api) & 0xff, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    return call(api, 0x1083ef8c, object, 0, 0, 0) != 0 ? 1 : 0;
}

uint32_t px_battle_command_1080cb44(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    call(api, 0x1086fd8c, p, load32(args + 4, api) & 0xffff, 0, 0);
    return 1;
}

uint32_t px_battle_command_1080e940(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    store16(battler(ctx, args, api) + 0x208, 0, api);
    return 1;
}

uint32_t px_battle_command_1080ea24(uint32_t ctx, const struct px_battle_low_5_api *api)
{
    call(api, 0x108298ec, load32(ctx + 0x40, api), 0, 0, 0);
    return 1;
}

uint32_t px_battle_command_1080f3fc(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    call(api, 0x1086f878, load32(ctx + 0x40, api), load32(args, api) & 0xff, load32(args + 4, api) & 0xff, 0);
    return 1;
}

uint32_t px_battle_command_1080f420(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    call(api, 0x10829658, load32(ctx + 0x40, api), load32(args, api) & 0xff, 0, 0);
    return 1;
}

uint32_t px_battle_command_1080fec8(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api)
{
    store16(battler(ctx, args, api) + 0x14, 0, api);
    return 1;
}

uint32_t px_battle_command_10816aa0(uint32_t ctx, const struct px_battle_low_5_api *api)
{
    call(api, 0x1086dcc0, ctx, load32(ctx + 0x10, api), 0, 0);
    return 1;
}

uint32_t px_battle_command_10816bf0(uint32_t ctx, const struct px_battle_low_5_api *api)
{
    call(api, 0x1086de9c, ctx + 0x88, ctx, 0, 0);
    call(api, 0x1086de9c, ctx + 0x428, ctx, 1, 0);
    return 1;
}

uint32_t px_battle_command_10816ce0(uint32_t ctx, const struct px_battle_low_5_api *api)
{
    /* Allocates 0x18ac bytes (literal 10816d2c) from the context's heap and constructs the object in place. */
    uint32_t object = call(api, 0x108001f4, 0x18ac, load32(ctx, api), 0, 0);
    if (object != 0)
        object = api->base->call_stack(api->base->user, 0x1086d6f8, object, ctx, ctx + 0x28, ctx + 0x428, load32(ctx, api), 0);
    store32(ctx + 0x820, object, api);
    store8(ctx + 0x817, 1, api);
    return 1;
}

uint32_t px_battle_command_1081701c(uint32_t ctx, const struct px_battle_low_5_api *api)
{
    call(api, 0x1086d8fc, load32(ctx + 0x820, api), 0, 0, 0);
    const uint32_t first = load32(api->data_table + 0xb8, api);
    const uint32_t second = load32(api->data_table + 0xbc, api);
    store32(ctx + 0x50, first, api);
    store32(ctx + 0x54, second, api);
    return 1;
}

void px_battle_command_10839ba4(uint32_t ctx, const struct px_battle_low_5_api *api)
{
    store32(ctx + 0x6b8, 0, api);
}
