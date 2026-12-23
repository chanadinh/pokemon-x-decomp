#include "battle_low_6.h"

static const struct px_pokemon_api *mem(const struct px_battle_low_6_api *api)
{
    return api->base->memory;
}

static uint32_t load8(uint32_t a, const struct px_battle_low_6_api *api)
{
    return mem(api)->load8(mem(api)->user, a);
}

static uint32_t load32(uint32_t a, const struct px_battle_low_6_api *api)
{
    return mem(api)->load32(mem(api)->user, a);
}

static void store8(uint32_t a, uint32_t v, const struct px_battle_low_6_api *api)
{
    mem(api)->store8(mem(api)->user, a, (uint8_t)v);
}

static void store16(uint32_t a, uint32_t v, const struct px_battle_low_6_api *api)
{
    mem(api)->store16(mem(api)->user, a, (uint16_t)v);
}

static void store32(uint32_t a, uint32_t v, const struct px_battle_low_6_api *api)
{
    mem(api)->store32(mem(api)->user, a, v);
}

static uint32_t load16(uint32_t a, const struct px_battle_low_6_api *api)
{
    return mem(api)->load16(mem(api)->user, a);
}

static uint32_t call(const struct px_battle_low_6_api *api, uint32_t target, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return api->base->call(api->base->user, target, a, b, c, d);
}

static void trap(const struct px_battle_low_6_api *api)
{
    api->abort(api->base->user);
}

static uint32_t battler_index(uint32_t ctx, uint32_t index, const struct px_battle_low_6_api *api)
{
    const uint32_t table = load32(ctx + 8, api);
    if (index >= 0x18) trap(api);
    const uint32_t slot = table + 4 * index + 0x84;
    if (load32(slot, api) == 0) trap(api);
    return load32(slot, api);
}

/* The battler the first argument word names: an entry of the table at ctx+8, with the original's two traps. */
static uint32_t battler(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t id = load32(args, api) & 0xff;
    const uint32_t table = load32(ctx + 8, api);
    if (id >= 0x18) trap(api);
    const uint32_t slot = table + 4 * id + 0x84;
    if (load32(slot, api) == 0) trap(api);
    return load32(slot, api);
}

/* Subtracts the second argument's low halfword from the battler's halfword +0x10; when it does not stay positive, clears it and calls 108003fc. */
uint32_t px_battle_command_10808434(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t amount = load32(args + 4, api) & 0xffff;
    const uint32_t value = load16(p + 0x10, api);
    if (value > amount) {
        store16(p + 0x10, value - amount, api);
    } else {
        store16(p + 0x10, 0, api);
        call(api, 0x108003fc, load32(p, api), 0, 0, 0);
    }
    return 1;
}

uint32_t px_battle_command_108084b8(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t first = load32(args + 4, api) & 0xff;
    const uint32_t second = load32(args + 8, api) & 0xff;
    call(api, 0x1082ad20, battler(ctx, args, api), first, second, 0);
    return 1;
}

uint32_t px_battle_command_108099d8(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    for (uint32_t i = 0; i < 7; ++i) store8(p + 0x104 + i, 6, api);
    return 1;
}

uint32_t px_battle_command_10809a4c(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t first = load32(args + 4, api) & 0xff;
    const uint32_t p = battler(ctx, args, api);
    call(api, 0x10871250, p, first, load32(args + 8, api) & 0xffff, 0);
    return 1;
}

uint32_t px_battle_command_10809abc(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    uint32_t value = load32(args + 4, api) & 0xffff;
    if (value == 0) value = 1;
    store16(p + 0x150, value, api);
    return 1;
}

/* Stores the second argument's low byte in +0x102 unless +0x100 or +0x101 already holds it. */
uint32_t px_battle_command_1080b088(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t value = load32(args + 4, api) & 0xff;
    if (load8(p + 0x100, api) != value && load8(p + 0x101, api) != value) store8(p + 0x102, value, api);
    return 1;
}

/* For each of the six argument words after the first that is not zero: 108706e4 with the battler, the byte table's entry and the word's low byte. */
uint32_t px_battle_command_1080b1b4(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    for (uint32_t i = 0; i < 6; ++i) {
        const uint32_t word = load32(args + 4 + 4 * i, api);
        if (word != 0) call(api, 0x108706e4, p, load8(api->byte_table + i, api), word & 0xff, 0);
    }
    return 1;
}

uint32_t px_battle_command_1080c2ec(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    store16(p + 0x14, load32(args + 4, api), api);
    store16(p + 0x12, 0, api);
    return 1;
}

/* 1080c49c, 1080c51c and 1080c598: set bit (v & 7) of byte (v >> 3) of a bit set at the battler's +0x169, +0x16c and +0x166. */
static uint32_t set_bit(uint32_t ctx, uint32_t args, uint32_t offset, const struct px_battle_low_6_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    const uint32_t v = load32(args + 4, api) & 0xff;
    const uint32_t address = p + offset + (v >> 3);
    store8(address, load8(address, api) | (1u << (v & 7)), api);
    return 1;
}

uint32_t px_battle_command_1080c49c(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    return set_bit(ctx, args, 0x169, api);
}

uint32_t px_battle_command_1080c51c(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    return set_bit(ctx, args, 0x16c, api);
}

uint32_t px_battle_command_1080c598(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    return set_bit(ctx, args, 0x166, api);
}

/* Clears the battler's words +0x20..+0x30 and bytes +0xb5..+0xb9 (slots 1 to 5), and slot 2's word +0x40 and byte +0xbd. */
uint32_t px_battle_command_1080cabc(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t p = battler(ctx, args, api);
    for (uint32_t i = 1; i < 6; ++i) {
        store32(p + 0x1c + 4 * i, 0, api);
        store8(p + 0xb4 + i, 0, api);
        if (i == 2) {
            store32(p + 0x40, 0, api);
            store8(p + 0xbd, 0, api);
        }
    }
    return 1;
}

/* Code 0..10 picks a record of the table at ctx[0x40]; one with word +0x274 set has its word +0xc destroyed (1084d1c8) and cleared, then 1086fd30. Codes from 11 trap twice. */
uint32_t px_battle_command_1080cba8(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t code = load32(args, api) & 0xff;
    const uint32_t object = load32(ctx + 0x40, api);
    if (code >= 0xb) {
        trap(api);
        trap(api);
        return 1;
    }
    const uint32_t record = object + 4 * code;
    if (load32(record + 0x274, api) != 0) {
        if (load32(record + 0xc, api) != 0) {
            call(api, 0x1084d1c8, load32(record + 0xc, api), 0, 0, 0);
            store32(record + 0xc, 0, api);
        }
        call(api, 0x1086fd30, object, code, 0, 0);
    }
    return 1;
}

/* The stepped commands share one shape: step 0 starts a job and advances, step 1 answers whether it is finished. */
static uint32_t code_of(uint32_t ctx, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t code = load32(args, api) & 0xff;
    return call(api, 0x10873164, load32(ctx, api), load32(ctx + 8, api), code, 0);
}

uint32_t px_battle_command_10808634(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t x = code_of(ctx, args, api);
    const uint32_t n = load32(step, api);
    if (n == 0) {
        call(api, 0x108718d0, load32(ctx + 0xc8, api), x, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x10871850, load32(ctx + 0xc8, api), x, 0, 0) != 0 ? 1 : 0;
    return 0;
}

uint32_t px_battle_command_108083c0(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t x = code_of(ctx, args, api);
        call(api, 0x1083c518, load32(ctx + 0xc8, api), x, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x1083bdd4, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* 1080703c and 10809814 are the same code for different commands. */
static uint32_t job_2188(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t x = code_of(ctx, args, api);
        call(api, 0x10872188, load32(ctx + 0xc8, api), x, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x10872050, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

uint32_t px_battle_command_1080703c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    return job_2188(ctx, step, args, api);
}

uint32_t px_battle_command_10809814(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    return job_2188(ctx, step, args, api);
}

uint32_t px_battle_command_1080890c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t x = code_of(ctx, args, api);
        const uint32_t first = load32(args + 4, api) & 0xff;
        const uint32_t second = load32(args + 8, api) & 0xffff;
        call(api, 0x10874a94, load32(ctx + 0xc8, api), second, x, first);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x10874a74, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* Step 1 answers 1 at once (the original returns the step counter it has just compared). */
uint32_t px_battle_command_1080979c(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        const uint32_t x = code_of(ctx, args, api);
        const uint32_t y = call(api, 0x10872954, load32(ctx, api), x, 0, 0);
        call(api, 0x10843538, load32(ctx + 0xc8, api), load32(args + 4, api) & 0xff, y, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    return n == 1 ? 1 : 0;
}

/* 10808f84: no object at ctx+0xc8 means done at once. */
uint32_t px_battle_command_10808f84(uint32_t ctx, uint32_t step, const struct px_battle_low_6_api *api)
{
    const uint32_t object = load32(ctx + 0xc8, api);
    if (object == 0) return 1;
    const uint32_t n = load32(step, api);
    if (n == 0) {
        call(api, 0x10876308, object, 2, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x108762f4, object, 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

/* 10806ae4 and 10806b78: nothing to do (answer 1) while ctx+0x30 holds the marker and ctx+0x34 is zero. */
static uint32_t job_marked(uint32_t ctx, uint32_t step, uint32_t args, uint32_t start, const struct px_battle_low_6_api *api)
{
    if (load32(ctx + 0x30, api) == api->marker && load32(ctx + 0x34, api) == 0) return 1;
    const uint32_t value = load32(args, api) & 0xffff;
    const uint32_t n = load32(step, api);
    if (n == 0) {
        call(api, start, load32(ctx + 0xc8, api), value, 0, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x10874c04, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

uint32_t px_battle_command_10806ae4(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    return job_marked(ctx, step, args, 0x10872438, api);
}

uint32_t px_battle_command_10806b78(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    return job_marked(ctx, step, args, 0x108723b8, api);
}

/* 108070b0: the same marker test, then step 0 calls 1083b3cc with the first argument's low byte and the second's low halfword; step 1 answers 10874c04. */
uint32_t px_battle_command_108070b0(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_6_api *api)
{
    const uint32_t n = load32(step, api);
    if (n == 0) {
        if (load32(ctx + 0x30, api) == api->marker && load32(ctx + 0x34, api) == 0) return 1;
        const uint32_t second = load32(args + 4, api) & 0xffff;
        call(api, 0x1083b3cc, load32(ctx + 0xc8, api), load32(args, api) & 0xff, second, 0);
        store32(step, load32(step, api) + 1, api);
        return 0;
    }
    if (n == 1) return call(api, 0x10874c04, load32(ctx + 0xc8, api), 0, 0, 0) != 0 ? 1 : 0;
    return 0;
}

void px_battle_service_1081cb44(uint32_t ctx, uint32_t first, uint32_t second, uint32_t value, uint32_t extra, const struct px_battle_low_6_api *api)
{
    const uint32_t a = battler_index(ctx, first, api);
    const uint32_t b = battler_index(ctx, second, api);
    api->base->call_stack(api->base->user, 0x1081edc4, ctx, a, b, value, extra, 0);
}

/* Like the low_2 hooks, it first tracks its state id in word +0x6c of the global object. */
static void track(uint32_t id, const struct px_battle_low_6_api *api)
{
    if (load32(api->base->state_object + 0x6c, api) != id) store32(api->base->state_object + 0x6c, id, api);
}

void px_battle_state_1083b030(uint32_t object, uint32_t step, const struct px_battle_low_6_api *api)
{
    track(0x194a, api);
    if (api->base->vcall(api->base->user, object, 0xbc, 0) == 0) {
        store32(object + 0x6b8, 0, api);
        const uint32_t word = load32(api->tables + 4 * step, api) & 0xffff;
        track(0xfb3, api);
        call(api, 0x1086fd18, object + 0x6ca, 0xff, 0, 0);
        store8(object + 0x25d, 0, api);
        store8(object + 0x6c8, 0, api);
        store8(object + 0x6c9, 0, api);
        store8(object + 0x6ca, 0, api);
        store32(object + 0x6e0, word, api);
        store32(object + 0x6b8, 0, api);
        call(api, 0x10859464, object, word, 0, 0);
        return;
    }
    uint32_t value = 200;
    if (step != 0) {
        call(api, 0x108574e8, object, 0, 0, 0);
        call(api, 0x1083c68c, object, load32(api->codes + 4 * step, api) & 0xff, 0, 0);
        value = 100;
    }
    store32(object + 0x6b8, value, api);
}
