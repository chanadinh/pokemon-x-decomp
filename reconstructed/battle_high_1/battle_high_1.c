#include "battle_high_1.h"

#define L32(addr) m->load32(m->user, (addr))
#define L16(addr) m->load16(m->user, (addr))
#define L8(addr) m->load8(m->user, (addr))
#define S32(addr, v) m->store32(m->user, (addr), (v))
#define S16(addr, v) m->store16(m->user, (addr), (uint16_t)(v))
#define S8(addr, v) m->store8(m->user, (addr), (uint8_t)(v))

/* Virtual call: the method pointer at `offset` of the table at the object's first word, called with the object. */
static uint32_t vcall(const struct px_battle_high_1_api *api, uint32_t object, uint32_t offset)
{
    const struct px_pokemon_api *m = api->memory;
    return api->call(api->user, L32(L32(object) + offset), object, 0, 0, 0, 0);
}

uint32_t px_battle_high_init_self_pointer(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t result = api->call(api->user, 0x10801cac, object, 0, 0, 0, 0);
    S32(object + 0x48, object);
    return result;
}

uint32_t px_battle_high_call_066c_then_01c4(uint32_t object, const struct px_battle_high_1_api *api)
{
    const uint32_t result = api->call(api->user, 0x1080066c, object, 0, 0, 0, 0);
    return api->call(api->user, 0x108001c4, result, 0, 0, 0, 0);
}

uint32_t px_battle_high_reset_table_free_buffer(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t buffer = L32(object + 0x14);
    S32(object, api->table_db930);
    if (buffer != 0) {
        api->call(api->user, 0x10800234, buffer, 0, 0, 0, 0);
        S32(object + 0x14, 0);
    }
    return object;
}

uint32_t px_battle_high_reset_table_free_buffer_delete(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t buffer = L32(object + 0x14);
    S32(object, api->table_db930);
    if (buffer != 0) {
        api->call(api->user, 0x10800234, buffer, 0, 0, 0, 0);
        S32(object + 0x14, 0);
    }
    return api->call(api->user, 0x108001c4, object, 0, 0, 0, 0);
}

/* Release the children at +0x34, +0x38 and +0x3c with their method +4; the last is a tail call in three of the callers, so its result is returned (0 when it is absent). */
static uint32_t release_children(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    static const uint32_t offsets[3] = {0x34, 0x38, 0x3c};
    uint32_t result = 0;
    for (int i = 0; i < 3; ++i) {
        const uint32_t child = L32(object + offsets[i]);
        if (child == 0) continue;
        const uint32_t value = api->call(api->user, L32(L32(child) + 4), child, 0, 0, 0, 0);
        if (i == 2) result = value;
    }
    return result;
}

uint32_t px_battle_high_reset_table_release_children(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    S32(object, api->table_db898);
    release_children(object, api);
    return object;
}

uint32_t px_battle_high_release_children_a(uint32_t object, const struct px_battle_high_1_api *api)
{
    return release_children(object, api);
}

uint32_t px_battle_high_release_children_b(uint32_t object, const struct px_battle_high_1_api *api)
{
    return release_children(object, api);
}

uint32_t px_battle_high_release_children_c(uint32_t object, const struct px_battle_high_1_api *api)
{
    return release_children(object, api);
}

uint32_t px_battle_high_clear_word_and_byte(uint32_t object, const struct px_pokemon_api *m)
{
    S32(object, 0);
    S8(object + 4, 0);
    return object;
}

uint32_t px_battle_high_byte_5_nonzero(uint32_t object, const struct px_pokemon_api *m)
{
    return L8(object + 5) != 0;
}

uint32_t px_battle_high_slot_838_empty(uint32_t object, uint32_t index, const struct px_pokemon_api *m)
{
    return L32(object + index * 56 + 0x838) == 0;
}

uint32_t px_battle_high_pool_address(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t holder = api->call(api->user, 0x1080019c, object, 0, 0, 0, 0);
    return L32(L32(holder + 0x1c)) + 0x12800 + 0x1a8;
}

uint32_t px_battle_high_kind_is_1_or_3(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (L32(object + 0xc) == 0) return 0;
    if (vcall(api, object, 0x5c) == 1) return 1;
    return vcall(api, object, 0x5c) == 3;
}

uint32_t px_battle_high_kind_not_4(uint32_t object, const struct px_battle_high_1_api *api)
{
    return vcall(api, object, 0x60) != 4;
}

uint32_t px_battle_high_both_flags_set(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (vcall(api, object, 0x98) == 0) return 0;
    if (L8(object + 0x4e) == 0) return 0;
    return L8(object + 0x15a) != 0;
}

uint32_t px_battle_high_flags_match_815(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t flag = vcall(api, object, 0x110) & 1;
    return (L8(L32(object + 0xc) + 0x815) & 1) == flag;
}

uint32_t px_battle_high_flag_by_index_84(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t index = vcall(api, object, 0x5c);
    const uint32_t other = L32(object + 0xc);
    if (index >= 4) {
        api->abort(api->user);
        return 1;
    }
    return L8(other + index + 0x84) != 0;
}

uint32_t px_battle_high_select_flag_or_value(uint32_t object, uint32_t value, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (L32(object + 0xc) != 0 && vcall(api, object, 0x54) != 0) return value;
    return value & 1;
}

uint32_t px_battle_high_limit_below_virtual(uint32_t object, uint32_t index, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t entry = object + index * 5 + 8;
    uint32_t partner, method, limit;
    if (index >= 6) api->abort(api->user);
    partner = L32(object + 4);
    method = L32(L32(partner) + (L8(entry) == 0 ? 0x94 : 0x98));
    limit = api->call(api->user, method, partner, 0, 0, 0, 0);
    return L8(entry + 2) < limit;
}

uint32_t px_battle_high_condition_kind_5(uint32_t object, uint32_t a, uint32_t kind, uint32_t d, uint32_t e, uint32_t f, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    (void)a;
    (void)d;
    if (kind != 5) return 0;
    if (api->call(api->user, 0x1084c5a8, L8(object + 0x3b), f, 0, 0, 0) != 0) return 0;
    return api->call(api->user, 0x108007a4, e, 0, 0, 0, 0) != 0;
}

uint32_t px_battle_high_condition_kind_2(uint32_t object, uint32_t a, uint32_t kind, uint32_t d, uint32_t e, uint32_t f, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (kind != 2) return 0;
    if (api->call(api->user, 0x1084bfc0, L8(object + 0x3b), a, kind, d, 0) == f) return 0;
    return e <= 3;
}

uint32_t px_battle_high_side_code(uint32_t object, uint32_t value, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t code = (L8(object + 0x815) & 1) ^ 1;
    if (value != 0) {
        const uint32_t candidate = (code + ((value & 1) << 1)) & 0xff;
        if (api->call(api->user, 0x10870368, object, candidate, 0, 0, 0) != 0) code = candidate;
    }
    return code;
}

uint32_t px_battle_high_find_recent_entry(uint32_t table, uint32_t key, const struct px_pokemon_api *m)
{
    const uint32_t start = L32(table);
    int32_t index = (int32_t)start;
    for (;;) {
        uint32_t entry;
        index = index - 1;
        if (index < 0) index = 0x18f;
        if (start == (uint32_t)index) return 0;
        entry = table + (uint32_t)index * 8;
        if (L16(entry + 8) == 0) return 0;
        if (L8(entry + 0xb) == 0) continue;
        if (L32(entry + 4) == key) return L16(entry + 8);
    }
}

uint32_t px_battle_high_halfword_of_79b0(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    return api->call(api->user, 0x108c79b0, L32(object + 0xc), 0, 0, 0, 0) & 0xffff;
}

uint32_t px_battle_high_forward_82f4_to_6670(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t result = api->call(api->user, 0x108c82f4, L32(object + 0xc), 0, 0, 0, 0);
    return api->call(api->user, 0x10856670, L32(object + 0x14), result, 0, 0, 0);
}

uint32_t px_battle_high_forward_vcall_110_to_707d0(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t result = vcall(api, object, 0x110);
    return api->call(api->user, 0x108707d0, L32(object + 0x14), result, 0, 0, 0);
}

uint32_t px_battle_high_forward_vcall_5c_to_f7c4(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t result = vcall(api, object, 0x5c);
    return api->call(api->user, 0x1086f7c4, L32(object + 0xc), result, 0, 0, 0);
}

uint32_t px_battle_high_adjust_f7c8_by_kind_3(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t result = api->call(api->user, 0x1086f7c8, object, 0, 0, 0, 0);
    if (L8(L32(object + 0x10) + 1) == 3) result = (result + 2) & 0xff;
    return result;
}

uint32_t px_battle_high_forward_vcall_5c_to_8288(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    (void)vcall(api, object, 0x5c);   /* r1 for the next function; it does not read it */
    return px_battle_high_adjust_f7c8_by_kind_3(L32(object + 0xc), api);
}

uint32_t px_battle_high_forward_when_active(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t active = vcall(api, object, 0x98);
    uint32_t target, holder;
    if (active == 0) return 0;
    target = L32(object + 0xb0);
    if (target == 0) return active;
    holder = L32(object + 0x68) + 0x7c;
    return api->call(api->user, 0x10801d14, target, L32(holder), L32(holder + 0x174), 0, 0);
}

uint32_t px_battle_high_clear_flag_64_when_active(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (vcall(api, object, 0x98) != 0 && L8(object + 0x64) != 0) {
        api->call(api->user, 0x10800a74, L32(L32(object + 0x68) + 0x1ec), L32(object + 0xa4), 0, 0, 0);
        S8(object + 0x64, 0);
    }
    return 0;
}

uint32_t px_battle_high_byte_19_tail_4(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    return api->call(api->user, 0x10880264, L8(object + 0x19), 4, 0, 0, 0);
}

uint32_t px_battle_high_check_then_forward(uint32_t object, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    const uint32_t result = api->call(api->user, 0x1087c024, L8(object + 0x19), 4, 0, 0, 0);
    if (result != 0) return result;
    return api->call(api->user, 0x108678f8, object, 0, 0, 0, 0);
}

uint32_t px_battle_high_position_or_ff(uint32_t object, uint32_t groups, uint32_t key, const struct px_battle_high_1_api *api)
{
    const uint32_t position = api->call(api->user, 0x10873164, object, groups, key, 0, 0);
    if (position == 0xa) return 0xff;
    return api->call(api->user, 0x10872954, object, position, 0, 0, 0);
}

void px_battle_high_record_slot(uint32_t object, uint32_t record, uint32_t extra, const struct px_battle_high_1_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    uint32_t key, group = 0, offset, side, slot_index, base, slot, own;
    if (L8(L32(object + 0x10)) != 3) return;
    key = L8(record + 0x19);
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
    offset = key - L8(api->group_bounds + group);
    if ((int32_t)offset < 0) {
        api->abort(api->user);
        offset = 0;
    }
    side = L8(object + 0x815);
    if (group == side) {
        own = 1;
        slot_index = 0;
    } else if (((side + 2) & 3) == group) {
        own = 1;
        slot_index = 3;
    } else {
        own = 0;
        slot_index = group < 2 ? 0 : 3;
    }
    slot_index = (slot_index + offset) & 0xff;
    if (slot_index >= 6) {
        api->abort(api->user);
        slot_index = 5;
    }
    base = L32(object + 0x10) + (own != 0 ? 0x18c : 0x1c8);
    slot = base + slot_index * 10;
    S16(slot, L16(record + 0xc));
    S16(slot + 2, L8(record + 0x153));
    if (extra != 0) {
        const uint32_t other = L32(extra);
        const uint32_t other_key = L8(other + 0x19);
        if (key != 0x1f && other_key != 0x1f && ((key >= 0xc) == (other_key >= 0xc))) goto clear;
        S16(slot + 6, L16(other + 0xc));
        S16(slot + 8, L8(L32(extra) + 0x153));
        S16(slot + 4, L16(extra + 4));
        return;
    }
clear:
    S16(slot + 6, 0);
    S16(slot + 8, 0);
    S16(slot + 4, 0);
}
