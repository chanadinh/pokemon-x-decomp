#include "battle_core_6.h"

static void mark(uint32_t marker, const struct px_battle_core_6_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    if (m->load32(m->user, api->trace + 0x6c) != marker) m->store32(m->user, api->trace + 0x6c, marker);
}

void px_ui_mark_a51(const struct px_battle_core_6_api *api) { mark(0xa51, api); }
void px_ui_mark_133b(const struct px_battle_core_6_api *api) { mark(0x133b, api); }
void px_ui_mark_15a3(const struct px_battle_core_6_api *api) { mark(0x15a3, api); }
void px_ui_mark_889(const struct px_battle_core_6_api *api) { mark(0x889, api); }
void px_ui_mark_136d(const struct px_battle_core_6_api *api) { mark(0x136d, api); }
void px_ui_mark_1360(const struct px_battle_core_6_api *api) { mark(0x1360, api); }
void px_ui_mark_137c(const struct px_battle_core_6_api *api) { mark(0x137c, api); }

uint32_t px_ui_true_15a9(const struct px_battle_core_6_api *api)
{
    mark(0x15a9, api);
    return 1;
}

uint32_t px_ui_true_646(const struct px_battle_core_6_api *api)
{
    mark(0x646, api);
    return 1;
}

void px_ui_reset_14f8(uint32_t object, const struct px_battle_core_6_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    mark(0x14f8, api);
    m->store32(m->user, object + 0x6b4, 0);
    m->store32(m->user, object + 0x6b8, 0);
    m->store32(m->user, object + 0x6bc, 0);
    m->store8(m->user, object + 0x875, 0);
    m->store8(m->user, object + 0x874, 0);
}

uint32_t px_ui_half_220(uint32_t object, const struct px_battle_core_6_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    mark(0x1341, api);
    return m->load32(m->user, m->load32(m->user, object + 0x190) + 0x220) & UINT32_C(0xffff);
}

void px_ui_set_742(uint32_t object, const struct px_battle_core_6_api *api)
{
    mark(0xb4a, api);
    api->memory->store8(api->memory->user, object + 0x742, 1);
}

uint32_t px_ui_byte_224(uint32_t object, const struct px_battle_core_6_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    mark(0x1350, api);
    return m->load8(m->user, m->load32(m->user, object + 0x190) + 0x224);
}

uint32_t px_ui_byte_225(uint32_t object, const struct px_battle_core_6_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    mark(0x1358, api);
    return m->load8(m->user, m->load32(m->user, object + 0x190) + 0x225);
}

uint32_t px_ui_clear_byte_1375(uint32_t object, uint32_t pointer, const struct px_battle_core_6_api *api)
{
    (void)object;
    api->memory->store8(api->memory->user, pointer, 0);
    mark(0x1375, api);
    return 1;
}

void px_ui_set_state_712(uint32_t object, uint32_t first, uint32_t second, uint32_t third,
                         const struct px_battle_core_6_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    mark(0x712, api);
    m->store32(m->user, object + 0x6c0, second);
    m->store32(m->user, object + 0x6b8, 0);
    m->store32(m->user, object + 0x754, first);
    m->store32(m->user, object + 0x758, third);
    m->store8(m->user, m->load32(m->user, object + 0x190) + 0x40, (uint8_t)second);
    m->store8(m->user, object + 0x25e, 0);
}

uint32_t px_ui_free_93(uint32_t object, const struct px_battle_core_6_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    mark(0x89a, api);
    return m->load8(m->user, m->load32(m->user, object + 0x190) + 0x93) == 0;
}

void px_ui_reset_f96(uint32_t object, const struct px_battle_core_6_api *api)
{
    const struct px_pokemon_api *m = api->memory;
    mark(0xf96, api);
    m->store8(m->user, object + 0x740, 0);
    m->store32(m->user, object + 0x6b8, 0);
}

uint32_t px_ui_signed_byte_840(uint32_t object, const struct px_pokemon_api *m)
{
    return (uint32_t)(int32_t)(int8_t)m->load8(m->user, m->load32(m->user, object + 0x840) + 4);
}

uint32_t px_ui_entry_key(uint32_t entry, const struct px_pokemon_api *m)
{
    const uint32_t key = m->load32(m->user, entry + 4);
    if (key != 0 && (m->load8(m->user, entry + 0x1b) & 0x40)) return key;
    return m->load32(m->user, entry);
}

void px_ui_clear_19(uint32_t address, const struct px_pokemon_api *m)
{
    for (uint32_t offset = 0; offset <= 0x14; offset += 4) m->store32(m->user, address + offset, 0);
    m->store8(m->user, address + 0x18, 0);
}

uint32_t px_ui_group_list(uint32_t base, uint32_t group, const struct px_battle_core_6_api *api)
{
    if (group >= 4) api->abort(api->user);
    return base + group * 28 + 4;
}

uint32_t px_ui_above(uint32_t unused, uint32_t pointer, const struct px_battle_core_6_api *api)
{
    (void)unused;
    return api->value_100(api->user) > api->memory->load32(api->memory->user, pointer);
}

uint32_t px_ui_equals(uint32_t unused, uint32_t pointer, const struct px_battle_core_6_api *api)
{
    (void)unused;
    return api->value_100(api->user) == api->memory->load32(api->memory->user, pointer);
}

uint32_t px_ui_differs(uint32_t unused, uint32_t pointer, const struct px_battle_core_6_api *api)
{
    (void)unused;
    return api->value_100(api->user) != api->memory->load32(api->memory->user, pointer);
}

uint32_t px_ui_state_is_68(uint32_t object, const struct px_battle_core_6_api *api)
{
    const uint32_t id = api->object_id(api->user, object);
    if (id == 0x67) return 0;
    return id == 0x68;
}

uint32_t px_ui_state_is_a0(uint32_t object, const struct px_battle_core_6_api *api)
{
    const uint32_t id = api->object_id(api->user, object);
    return id == 0xa0 || id == 0xa1;
}

uint32_t px_ui_state_is_67(uint32_t object, const struct px_battle_core_6_api *api)
{
    const uint32_t id = api->object_id(api->user, object);
    return id == 0x67 || id == 0x68;
}
