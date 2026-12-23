#include "battle_core_7.h"

#include <string.h>

#define L32(addr) m->load32(m->user, (addr))
#define L16(addr) m->load16(m->user, (addr))
#define L8(addr) m->load8(m->user, (addr))
#define S32(addr, v) m->store32(m->user, (addr), (v))
#define S8(addr, v) m->store8(m->user, (addr), (uint8_t)(v))

uint32_t px_battle_listed_c808(uint32_t value, const struct px_battle_core_7_api *api)
{
    return px_battle_half_in_array(value, api->list_3116, 3, api->memory);
}

uint32_t px_battle_listed_c720(uint32_t value, const struct px_battle_core_7_api *api)
{
    return px_battle_half_in_array(value, api->list_311c, 3, api->memory);
}

uint32_t px_battle_listed_b3e8(uint32_t value, const struct px_battle_core_7_api *api)
{
    return px_battle_half_in_array(value, api->list_3290, 4, api->memory);
}

uint32_t px_battle_import_7e4_of(uint32_t object, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t inner = L32(L32(object + 4) + 0x10);
    return api->call(api->user, 0x108007e4, inner, 0, 0, 0, 0);
}

uint32_t px_battle_import_98c_of(uint32_t object, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    return api->call(api->user, 0x1080098c, L32(object), 0, 0, 0, 0);
}

uint32_t px_battle_flag_40_of_1b(uint32_t object, const struct px_pokemon_api *m)
{
    return (L8(object + 0x1b) & 0x40) >> 6;
}

uint32_t px_battle_byte_10_of_10(uint32_t object, const struct px_pokemon_api *m)
{
    return L8(L32(L32(object + 4) + 0x10) + 0x10);
}

uint32_t px_battle_byte_0_of_10(uint32_t object, const struct px_pokemon_api *m)
{
    return L8(L32(L32(object + 4) + 0x10));
}

uint32_t px_battle_below_12(uint32_t value)
{
    return value < 0xc;
}

uint32_t px_battle_state_is_3(uint32_t object, const struct px_pokemon_api *m)
{
    return L8(object + 0x694) == 3;
}

uint32_t px_battle_half_150(uint32_t object, const struct px_pokemon_api *m)
{
    return L16(object + 0x150);
}

void px_battle_set_low_bit_b7(uint32_t value, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t flag = L8(api->global_8328);
    const uint32_t holder = L32(L32(api->global_8328 + 0xc) + 0xc);
    uint32_t record, bits;
    if (holder == 0) return;
    record = api->call(api->user, 0x1080081c, holder, 0, 0, 0, 0);
    bits = L8(record + 0xb7) & 0xfe;
    if (flag == 0) bits |= value;
    S8(record + 0xb7, bits);
}

void px_battle_store_abs_vector(uint32_t object, uint32_t source, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t first = L32(source);
    const uint32_t second = L32(source + 4), third = L32(source + 8);
    float value;
    uint32_t target;
    memcpy(&value, &first, sizeof value);
    /* vcmpe against 0.0f, then bcs: the branch is taken for >= and for unordered. */
    if (value < 0.0f) {
        first ^= UINT32_C(0x80000000);
        S8(L32(object + 0x2ac) + 0x1f4, 1);
    }
    target = L32(object + 0x2ac);
    S32(target + 0x1e4, first);
    S32(target + 0x1e8, second);
    S32(target + 0x1ec, third);
}

uint32_t px_battle_record_35(uint32_t object, uint32_t a, uint32_t b, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    return api->call(api->user, 0x1086c22c, L32(object + 0xc), 0x35, a, b, 0);
}

void px_battle_reset_pair(uint32_t object, uint32_t value, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    for (int32_t i = 0; i < 2; ++i)
        if (api->call(api->user, 0x10800b1c, L32(object + 0x65c), (uint32_t)i, 0, 0, 0) != 0)
            api->call(api->user, 0x10800864, L32(object + 0x65c), (uint32_t)i, 0, 0, 0);
    api->call(api->user, 0x10800874, L32(object + 0x65c), value, 1, 0, 0);
    api->call(api->user, 0x1080096c, L32(object + 0x65c), value, 1, 0, 0);
    /* The last call is a tail branch; s0 holds 0.0f. */
    api->call(api->user, 0x10800964, L32(object + 0x65c), value, 0, 0, 0);
}

uint32_t px_battle_prior_equal_count(uint32_t object, uint32_t index, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t entry, count = 0, j;
    if (index >= 0xa) api->abort(api->user);
    entry = L8(object + index + 0x7ec);
    if (entry == 4 || index == 0) return 0;
    j = (index - 1) & 0xff;
    for (;;) {
        if (L8(object + j + 0x7ec) == entry) count = (count + 1) & 0xff;
        if (j == 0) break;
        j = (j - 1) & 0xff;
    }
    return count;
}

void px_battle_find_in_list(uint32_t object, uint32_t source, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t value = L8(source + 0x4a);
    uint32_t index = 0;
    S8(object + 0x815, value);
    while (L8(object + index + 0x7ec) != value) {
        index = (index + 1) & 0xff;
        if (index >= 0xa) {
            index = 0xa;
            break;
        }
    }
    S8(object + 0x816, index);
    api->next(api->user, 0x1086dcf8, object, source, index, value);
}

static uint32_t entry_at(uint32_t object, uint32_t index, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t slot = L32(object + 8) + index * 4;
    if (index >= 0x18) api->abort(api->user);
    if (L32(slot + 0x84) == 0) api->abort(api->user);
    return L32(slot + 0x84);
}

void px_battle_entry_continue_68(uint32_t object, uint32_t index, uint32_t a, uint32_t b, const struct px_battle_core_7_api *api)
{
    api->next(api->user, 0x1086844c, object, entry_at(object, index, api), a, b);
}

void px_battle_entry_continue_71(uint32_t object, uint32_t index, uint32_t a, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t entry = entry_at(object, index, api);
    api->next(api->user, 0x10871c0c, L32(object + 4), L32(object + 8), entry, a);
}

void px_battle_log_entry_slot(uint32_t object, uint32_t index, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t entry;
    if (api->call(api->user, 0x1086c2cc, object + 0x120c, 0, 0, 0, 0) == 0xa) return;
    entry = entry_at(object, index, api);
    api->call(api->user, 0x1086c22c, L32(object + 0xc), 0x38, index, 0, 0);
    api->call(api->user, 0x1086b5e0, L32(object + 0xc), 0x6a, 0x46b, L8(entry + 0x19), 0xffff0000u);
}

void px_battle_clear_target(uint32_t record, uint32_t object, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t owner = L32(object + 0x80);
    uint32_t value;
    if (L32(record + 8) != 0) {
        api->call(api->user, 0x10800b7c, owner, L32(record + 8), 0, 0, 0);
        S32(record + 8, 0);
    }
    value = L32(record + 4);
    if (value != 0xffff) {
        api->call(api->user, 0x10800b84, owner, value, 0, 0, 0);
        S32(record + 4, 0xffff);
    }
    S32(record + 0x14, 0);
    S32(record + 0x18, 0);
    S32(record + 0x1c, 0);
    S32(record + 0x20, 0);
    if (L32(record + 0xc) != 0) {
        const uint32_t result = api->call(api->user, 0x10801434, L32(record + 0xc), 0, 0, 0, 0);
        api->call(api->user, 0x108001c4, result, 0, 0, 0, 0);
        S32(record + 0xc, 0);
    }
    if (L32(record + 0x10) != 0) {
        const uint32_t result = api->call(api->user, 0x10801434, L32(record + 0x10), 0, 0, 0, 0);
        api->call(api->user, 0x108001c4, result, 0, 0, 0, 0);
        S32(record + 0x10, 0);
    }
}

void px_battle_set_slot_value(uint32_t writer_object, uint32_t record, uint32_t index, uint32_t value, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t byte19 = L8(record + 0x19);
    if (index < 6) {
        for (uint32_t i = 1; i < 6; ++i) {
            S32(record + 0x1c + 4 * i, 0);
            S8(record + i + 0xb4, 0);
            if ((i & 0xffff) == 2) {
                S32(record + 0x40, 0);
                S8(record + 0xbd, 0);
            }
        }
    }
    S32(record + 0x1c + 4 * index, value);
    S8(record + index + 0xb4, 0);
    api->call(api->user, 0x1086c22c, L32(writer_object + 0xc), 0x10, byte19, index & 0xff, value);
    if (index >= 6) return;
    if (index == 5 && (value & 7) == 1 && (value & 0x1f8) == 0x78) index = 6;
    api->call(api->user, 0x1086c22c, L32(writer_object + 0xc), 0x3c, byte19, index & 0xff, 0);
}

void px_battle_clear_idle_35(uint32_t object, const struct px_battle_core_7_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    for (int32_t i = 0; i < 6; ++i) {
        uint32_t record = L32(object + 4 * (uint32_t)i + 0x798);
        const uint32_t slot = (uint32_t)i & 0xff;
        if (record == 0) continue;
        {
            const uint32_t owner = L32(object);
            if (L8(owner + 0x877) != 0) {
                const uint32_t kind = api->call(api->user, L32(L32(owner) + 0x44), owner, 0, 0, 0, 0);
                if (kind == 4) {
                    if (slot != 0) continue;
                } else if (slot & 1) {
                    continue;
                }
            }
        }
        record = L32(object + 4 * (uint32_t)i + 0x798);
        if (api->call(api->user, 0x1085f844, L32(record + 0xc), 0, 0, 0, 0) == 0 || L32(record + 0x3c) != 0)
            S8(record + 0x35, 0);
    }
}

uint32_t px_battle_combine_packed_3(uint32_t object, uint32_t packed, const struct px_battle_core_7_api *api)
{
    const uint32_t first = packed & 0x1f;
    const uint32_t second = (packed << 22) >> 27;
    const uint32_t third = (packed << 17) >> 27;
    uint32_t result = api->call(api->user, 0x10860c80, object, first, 0, 0, 0);
    if (second != 0x12 && second != first)
        result = api->call(api->user, 0x10860b80, result, api->call(api->user, 0x10860c80, object, second, 0, 0, 0), 0, 0, 0);
    if (third != 0x12 && third != first && third != second)
        result = api->call(api->user, 0x10860b80, result, api->call(api->user, 0x10860c80, object, third, 0, 0, 0), 0, 0, 0);
    return result;
}
