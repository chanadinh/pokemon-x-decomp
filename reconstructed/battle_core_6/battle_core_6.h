#ifndef PX_BATTLE_CORE_6_H
#define PX_BATTLE_CORE_6_H

#include "../battle_core_5/battle_core_5.h"

/* DllBattle client-side screen methods, sixth batch: 28 small functions in
 * 10840000-10880000 and 108a6000 and up (static analysis addresses; runtime
 * addresses are module-relative). The names are analyst interpretations.
 *
 * Most of these are methods of the battle screen objects. Each begins with a
 * trace marker: word +0x6c of a global (108fcb18) is set to a constant unique to
 * the method, unless it already has it. The constant is part of each
 * function's identity, so it appears in the names below. A screen object keeps
 * a helper object at +0x190 and a second one at +0x840; its own virtual methods
 * (such as the one at +0x80 that returns a state id) are callbacks here. */
struct px_battle_core_6_api {
    const struct px_pokemon_api *memory;
    void *user;
    uint32_t trace;                                                  /* 108fcb18 */
    uint32_t (*object_id)(void *user, uint32_t object);               /* the virtual method at +0x80 */
    uint32_t (*value_100)(void *user);                                /* 10800484 with 0x100 */
    void (*abort)(void *user);                                        /* 10800394 */
};

/* Trace-only methods. */
void px_ui_mark_a51(const struct px_battle_core_6_api *api);          /* 10842270 */
void px_ui_mark_133b(const struct px_battle_core_6_api *api);         /* 10843000 */
void px_ui_mark_15a3(const struct px_battle_core_6_api *api);         /* 108435a0 */
void px_ui_mark_889(const struct px_battle_core_6_api *api);          /* 1084397c */
void px_ui_mark_136d(const struct px_battle_core_6_api *api);         /* 10843ac8 */
void px_ui_mark_1360(const struct px_battle_core_6_api *api);         /* 108444bc */
void px_ui_mark_137c(const struct px_battle_core_6_api *api);         /* 1084456c */
uint32_t px_ui_true_15a9(const struct px_battle_core_6_api *api);     /* 1084224c: marks, returns 1 */
uint32_t px_ui_true_646(const struct px_battle_core_6_api *api);      /* 10844060 */

/* Methods with a body. */
void px_ui_reset_14f8(uint32_t object, const struct px_battle_core_6_api *api);                                  /* 10842290 */
uint32_t px_ui_half_220(uint32_t object, const struct px_battle_core_6_api *api);                                /* 10843020 */
void px_ui_set_742(uint32_t object, const struct px_battle_core_6_api *api);                                     /* 108410c8 */
uint32_t px_ui_byte_224(uint32_t object, const struct px_battle_core_6_api *api);                                /* 10843aa0 */
uint32_t px_ui_byte_225(uint32_t object, const struct px_battle_core_6_api *api);                                /* 108435c0 */
uint32_t px_ui_clear_byte_1375(uint32_t object, uint32_t pointer, const struct px_battle_core_6_api *api);       /* 1084399c */
void px_ui_set_state_712(uint32_t object, uint32_t first, uint32_t second, uint32_t third,
                         const struct px_battle_core_6_api *api);                                                /* 10842660 */
uint32_t px_ui_free_93(uint32_t object, const struct px_battle_core_6_api *api);                                 /* 10874f4c */
void px_ui_reset_f96(uint32_t object, const struct px_battle_core_6_api *api);                                   /* 10872188 */

/* Plain accessors. */
uint32_t px_ui_signed_byte_840(uint32_t object, const struct px_pokemon_api *memory);                           /* 108439c8 */
uint32_t px_ui_entry_key(uint32_t entry, const struct px_pokemon_api *memory);                                  /* 1085fa68 */
void px_ui_clear_19(uint32_t address, const struct px_pokemon_api *memory);                                     /* 10876360 */
uint32_t px_ui_group_list(uint32_t base, uint32_t group, const struct px_battle_core_6_api *api);               /* 10856670 */
uint32_t px_ui_above(uint32_t unused, uint32_t pointer, const struct px_battle_core_6_api *api);                /* 10878668 */
uint32_t px_ui_equals(uint32_t unused, uint32_t pointer, const struct px_battle_core_6_api *api);               /* 10878c70 */
uint32_t px_ui_differs(uint32_t unused, uint32_t pointer, const struct px_battle_core_6_api *api);              /* 10879624 */
uint32_t px_ui_state_is_68(uint32_t object, const struct px_battle_core_6_api *api);                            /* 1084344c: 0x68 only */
uint32_t px_ui_state_is_a0(uint32_t object, const struct px_battle_core_6_api *api);                            /* 10842c0c: 0xa0 or 0xa1 */
uint32_t px_ui_state_is_67(uint32_t object, const struct px_battle_core_6_api *api);                            /* 10842c30: 0x67 or 0x68 */

#endif
