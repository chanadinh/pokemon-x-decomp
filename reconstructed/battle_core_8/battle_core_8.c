#include "battle_core_8.h"

#include <string.h>

#define L32(addr) m->load32(m->user, (addr))
#define L16(addr) m->load16(m->user, (addr))
#define L8(addr) m->load8(m->user, (addr))
#define S32(addr, v) m->store32(m->user, (addr), (v))
#define S16(addr, v) m->store16(m->user, (addr), (uint16_t)(v))
#define S8(addr, v) m->store8(m->user, (addr), (uint8_t)(v))

static float to_float(uint32_t bits)
{
    float value;
    memcpy(&value, &bits, sizeof value);
    return value;
}

static uint32_t to_bits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof bits);
    return bits;
}

uint32_t px_battle_group_entry_position(uint32_t owner, uint32_t groups, uint32_t key, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t group = 0, base, count, entry = 0, skip, position;
    for (;;) {
        const uint32_t lower = L8(api->group_bounds + group);
        const uint32_t upper = (lower + 5) & 0xff;
        if (key >= lower && upper >= key) break;
        group = (group + 1) & 0xff;
        if (group >= 4) {
            api->abort(api->user);
            group = 0;
            break;
        }
    }
    base = groups + group * 28;
    count = L8(base + 0x1c);
    if (count == 0) return 0xa;
    for (entry = 0; entry < count; ++entry)
        if (L8(L32(base + 4 + 4 * entry) + 0x19) == key) break;
    if (entry >= count) return 0xa;
    skip = entry & 0xff;
    for (position = 0; position < 0xa; ++position) {
        if (L8(owner + position + 0x7ec) != group) continue;
        if (skip == 0) return position;
        skip = (skip - 1) & 0xff;
    }
    return 0xa;
}

uint32_t px_battle_group_entry_position_of(uint32_t object, uint32_t key, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    return px_battle_group_entry_position(L32(object + 4), L32(object + 8), key, api);
}

uint32_t px_battle_dispatch_if_state_3(uint32_t object, uint32_t value, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t entry, adjust, self, target;
    if (L8(object + 0x694) != 3) return object;
    S8(object + 0x694, value);
    entry = api->dispatch_table + 24 * L8(object + 0x694);
    adjust = L32(entry + 4);
    /* The adjustment is shifted right arithmetically. */
    self = object + ((adjust >> 1) | ((adjust & 0x80000000u) ? 0x80000000u : 0));
    if ((adjust & 1) == 0)
        target = L32(entry);
    else
        target = L32(L32(self) + L32(entry));
    return api->call(api->user, target, self, 0, 0, 0, 0);
}

uint32_t px_battle_ratio_fixed_4096(uint32_t object, const struct px_pokemon_api *m)
{
    const uint32_t numerator = (uint32_t)L16(object + 0x10) * 100u;
    const double ratio = (double)numerator / (double)L16(object + 0xe);
    double scaled;
    /* vcmpe then vmlagt/vnmlsle: 0.5 + ratio * 4096 above zero, ratio * 4096 - 0.5 otherwise (zero and NaN). */
    if (ratio > 0.0)
        scaled = 0.5 + ratio * 4096.0;
    else
        scaled = -(0.5) + ratio * 4096.0;
    /* vcvt.s32.f64: toward zero, saturating, NaN to zero. */
    if (scaled != scaled) return 0;
    if (scaled >= 2147483648.0) return 0x7fffffffu;
    if (scaled <= -2147483649.0) return 0x80000000u;
    return (uint32_t)(int32_t)scaled;
}

void px_battle_sum_offsets(uint32_t handle, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t holder = L32(api->global_8328 + 0xc);
    const uint32_t record = api->call(api->user, 0x1080081c, handle, 0, 0, 0, 0);
    const uint32_t stop = L32(api->call(api->user, 0x108008fc, handle, 0, 0, 0, 0) + 0x10);
    float x = to_float(L32(record + 0x28)), y = to_float(L32(record + 0x2c)), z = to_float(L32(record + 0x30));
    uint32_t current = L32(record + 0xc), target;
    while (current != 0 && current != stop) {
        x += to_float(L32(current + 0x28));
        y += to_float(L32(current + 0x2c));
        z += to_float(L32(current + 0x30));
        current = L32(current + 0xc);
    }
    target = api->call(api->user, 0x108004d4, L32(holder + 0xc), 0, 0, 0, 0);
    S32(target + 0x28, to_bits(x));
    S32(target + 0x2c, to_bits(y));
    S32(target + 0x30, to_bits(z));
    S8(target + 0xb7, L8(target + 0xb7) & 0xcf);
}

void px_battle_release_children(uint32_t object, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    static const uint32_t offsets[3] = {0x7c, 0x80, 0x84};
    if (L8(object + 0xa0) != 1) return;
    S8(object + 0xa0, 0);
    S32(object + 0x88, 0);
    S8(object + 0x93, 0);
    for (int i = 0; i < 3; ++i) {
        const uint32_t child = L32(object + offsets[i]);
        if (child != 0) {
            api->call(api->user, L32(L32(child) + 4), child, 0, 0, 0, 0);
            S32(object + offsets[i], 0);
        }
    }
    S8(object + 8, 1);
}

void px_battle_log_message_1f(uint32_t object, uint32_t record, uint32_t c, uint32_t d, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t slot = object + 0x437c;
    uint32_t saved, result;
    if (d != 0 && api->call(api->user, 0x108007a4, c, 0, 0, 0, 0) != 0) {
        S8(record + 0x16c, L8(record + 0x16c) | 1);
        api->call(api->user, 0x1086c22c, L32(object + 0xc), 0x1f, L8(record + 0x19), 0, 0);
    }
    saved = api->call(api->user, 0x1086b284, slot, 0, 0, 0, 0);
    api->call(api->user, 0x1086bb84, saved, 0, 0, 0, 0);          /* r0 is the result above */
    api->call(api->user, 0x1086bac0, 2, L8(record + 0x19), 0, 0, 0);
    api->call(api->user, 0x1086bac0, 0x2e, c, 0, 0, 0);
    api->call(api->user, 0x1086bac0, 0x52, d, 0, 0, 0);
    result = api->call(api->user, 0x1086b9a4, object, 0x9b, 0, 0, 0);
    api->call(api->user, 0x1086b880, result, 0, 0, 0, 0);         /* r0 is the result above */
    S32(slot, saved);
}

uint32_t px_battle_open_entry_d(uint32_t object, uint32_t a, uint32_t b, uint32_t c, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t first = api->call(api->user, 0x108544a0, object, 0, 0, 0, 0);
    uint32_t entry;
    if (api->call(api->user, 0x108722e8, first, b, c, 0, 0) != 0) {
        uint32_t head, flags;
        entry = api->call(api->user, 0x10869f7c, object, 0xd, a, 0, 0);
        head = L32(entry);
        flags = L8(entry + 0x18);
        S8(entry + 0x16, 1);
        S8(entry + 0xc, a);
        S8(entry + 0x17, c);
        S8(entry + 0x18, flags | 2);
        S32(entry, head | 0x800000);
        S8(entry + 4, b);
    } else {
        entry = api->call(api->user, 0x10869f7c, object, 3, a, 0, 0);
        api->call(api->user, 0x1084d2d4, entry + 4, 2, 0xd2, 0, 0);
        api->call(api->user, 0x1084d29c, entry + 4, a, 0, 0, 0);
        S32(entry, L32(entry) | 0x800000);
    }
    /* One path branches to 10867b48, the other falls through into it. */
    return api->call(api->user, 0x10867b48, object, entry, 0, 0, 0);
}

uint32_t px_battle_open_entry_3_4(uint32_t object, uint32_t a, uint32_t b, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t first = api->call(api->user, 0x108544a0, object, 0, 0, 0, 0);
    uint32_t entry;
    if (api->call(api->user, 0x1084d318, first, 0, 0, 0, 0) != 0) {
        entry = api->call(api->user, 0x10869f7c, object, 3, a, 0, 0);
        api->call(api->user, 0x1084d2d4, entry + 4, 2, 0xd2, 0, 0);
        api->call(api->user, 0x1084d29c, entry + 4, a, 0, 0, 0);
        S32(entry, L32(entry) | 0x800000);
        api->call(api->user, 0x10867b48, object, entry, 0, 0, 0);
    } else {
        uint32_t half;
        entry = api->call(api->user, 0x10869f7c, object, 4, a, 0, 0);
        S8(entry + 6, a);
        half = api->call(api->user, 0x1084d2f4, first, b, 0, 0, 0);
        S16(entry + 4, half);
        S32(entry, L32(entry) | 0x800000);
        api->call(api->user, 0x1084d2d4, entry + 8, 2, 0x183, 0, 0);
        api->call(api->user, 0x1084d29c, entry + 8, a, 0, 0, 0);
        api->call(api->user, 0x10867b48, object, entry, 0, 0, 0);
    }
    return api->call(api->user, 0x108658d4, 0x53, 1, 0, 0, 0);
}

uint32_t px_battle_claim_slot(uint32_t object, uint32_t index, uint32_t a, uint32_t b, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t slot = object + index * 4;
    uint32_t window;
    if (L32(slot + 0x274) != 0) return 0;
    if (L8(object) != 0) {
        const uint32_t handle = api->call(api->user, 0x108bc690, index, b & 0xff, 0, 0, 0);
        S32(slot + 0xc, handle);
        if (handle == 0) return 0;
    }
    S32(slot + 0x64, 0);
    S32(slot + 0x274, 1);
    S32(slot + 0x38, a);
    S32(slot + 0x248, 0);
    S16(object + index * 2 + 0x2a0, b);
    for (uint32_t k = 0; k < 10; ++k)
        S32(object + index * 40 + 0x90 + 4 * k, 0x1f);
    if ((a & 7) == 3)
        window = a << 0x17;
    else if ((a & 7) == 4)
        window = a << 0x11;
    else
        return 1;
    if ((window >> 0x1a) != 0x1f) api->call(api->user, 0x1086f878, object, index, 0, 0, 0);
    return 1;
}

void px_battle_remove_word(uint32_t object, uint32_t key, const struct px_pokemon_api *m)
{
    const uint32_t count = L8(object + 0x6e);
    uint32_t i = 0;
    while (i < count && L32(object + 4 * i) != key) ++i;
    if (i >= count) return;
    /* Shift the later words down by one place. */
    for (uint32_t k = i; k + 1 < count; ++k)
        S32(object + 4 * k, L32(object + 4 * (k + 1)));
    S8(object + 0x6e, L8(object + 0x6e) - 1);
    S8(object + 0x70, L8(object + 0x70) - 1);
}

uint32_t px_battle_byte_for_key(uint32_t object, uint32_t key, const struct px_pokemon_api *m)
{
    const uint32_t count = L8(object + 0x152);
    for (uint32_t i = 0; i < count; ++i)
        if (L16(object + i * 14 + 0x11c) == key) return L8(object + i * 14 + 0x11e);
    return 0;
}

uint32_t px_battle_move_entry_to_free(uint32_t object, uint32_t source, int32_t start, const struct px_pokemon_api *m)
{
    const int32_t count = (int32_t)L8(object + 0x108c);
    int32_t found = -1, free_slot = -1;
    uint32_t saved[4];
    for (int32_t j = start; count > j; ++j)
        if (object + (uint32_t)j * 16 + 0x10bc == source) {
            found = j;
            break;
        }
    for (int32_t j = start; count > j; ++j)
        if (L8(object + (uint32_t)j * 16 + 0x10c9) == 0) {
            free_slot = j;
            break;
        }
    if (found < 0 || free_slot < 0 || found <= free_slot) return 0xffffffffu;
    for (uint32_t w = 0; w < 4; ++w) saved[w] = L32(source + 4 * w);
    for (uint32_t w = 0; w < 4; ++w) S32(object + 0x11fc + 4 * w, saved[w]);
    for (int32_t k = 0; k < found - free_slot; ++k) {
        const uint32_t j = (uint32_t)(found - k);
        uint32_t words[4];
        for (uint32_t w = 0; w < 4; ++w) words[w] = L32(object + j * 16 + 0x10ac + 4 * w);
        for (uint32_t w = 0; w < 4; ++w) S32(object + j * 16 + 0x10bc + 4 * w, words[w]);
    }
    for (uint32_t w = 0; w < 4; ++w) saved[w] = L32(object + 0x11fc + 4 * w);
    for (uint32_t w = 0; w < 4; ++w) S32(object + (uint32_t)free_slot * 16 + 0x10bc + 4 * w, saved[w]);
    return (uint32_t)free_slot;
}

uint32_t px_battle_row_contains(uint32_t index, uint32_t key, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t row, first, second;
    if (index >= 6) api->abort(api->user);
    row = api->row_table + index * 14;
    first = L16(row);
    for (uint32_t i = 0; i < first; ++i)
        if (L8(row + 4 + i) == key) return 1;
    second = L16(row + 2);
    for (uint32_t i = 0; i < second; ++i)
        if (L8(row + 9 + i) == key) return 1;
    return 0;
}

uint32_t px_battle_word_4_continue(uint32_t object, uint32_t a, uint32_t b, uint32_t c, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    return api->call(api->user, 0x1087463c, L32(object + 4), a, b, c, 0);
}

static void mark(uint32_t marker, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (L32(api->trace + 0x6c) != marker) S32(api->trace + 0x6c, marker);
}

uint32_t px_battle_mark_b66_continue(uint32_t object, const struct px_battle_core_8_api *api)
{
    mark(0xb66, api);
    return api->call(api->user, 0x10855830, object, 0, 0, 0, 0);
}

uint32_t px_battle_select_byte_c2_c3(uint32_t object, uint32_t selector, uint32_t d, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t kind, other;
    if (selector == 0) return L8(object + 0xc3);
    if (selector == 1) return L8(object + 0xc2);
    if (selector != 2 && selector != 3) {
        api->abort(api->user);
        return L8(object + 0xc2);
    }
    kind = L8(object + 0x18);
    other = selector == 3 ? L8(object + 0xc2) : L8(object + 0xc3);
    if (kind == 1 || kind == 2 || kind == 4)
        return api->call(api->user, 0x1085dce4, L32(object), other, 1, d, 0);
    return other;
}

uint32_t px_battle_marker_10a8_check(uint32_t object, const struct px_battle_core_8_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t helper;
    mark(0x10a8, api);
    if (L32(object + 0x6b8) == 0xff) return 1;
    helper = L32(object + 0x190) + 0x450;
    return api->call(api->user, 0x10801094, L32(helper + 0x14), L8(helper + 0x88) != 0 ? 1 : 0, 0, 0, 0) != 0;
}
