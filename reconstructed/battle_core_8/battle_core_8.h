#ifndef PX_BATTLE_CORE_8_H
#define PX_BATTLE_CORE_8_H

#include "../battle_core_7/battle_core_7.h"

/* DllBattle frontier helpers, eighth batch: 18 functions of 8 to 264 bytes in
 * 10840000-10880000 and 108a6000 and up that committed code already calls
 * (static analysis addresses; runtime addresses are module-relative). The
 * names are analyst interpretations.
 *
 * Calls to import thunks (1080xxxx), to helpers reconstructed elsewhere or
 * not at all, and virtual calls go through one callback, `call`, with the
 * target address and up to five word arguments (r0-r3 and the first stack
 * word); it returns r0. Argument registers the listing does not set are
 * passed as 0, except where a comment says that r0 is the previous call's
 * result. A function that ends by branching to such a target, or by falling
 * through into the function that follows it, returns its result. The abort
 * helper 10800394 (REA lists its call as "FAULT") is `abort`; the original
 * does not return from it, the host continues with the code that follows the
 * fault idiom, as the neighbouring reconstructions do. */
struct px_battle_core_8_api {
    const struct px_pokemon_api *memory;
    void *user;
    uint32_t (*call)(void *user, uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
    void (*abort)(void *user);                                                  /* 10800394 */
    /* Static addresses reached through relocated literals. */
    uint32_t trace;          /* 108fcb18: word +0x6c holds the method marker (literals 10874a8c, 108718c8) */
    uint32_t global_8328;    /* 108f8328: the word at +0xc leads to a record (literal 10853da4) */
    uint32_t group_bounds;   /* 108d10db: four bytes, the lower bound of each key group (literal 10873258) */
    uint32_t dispatch_table; /* 108d6b98: 24-byte entries with a member-function pointer (literal 1087635c) */
    uint32_t row_table;      /* 108d1d14: 14-byte rows of two byte lists (literal 10867500) */
};

/* Entry lookups. */
uint32_t px_battle_group_entry_position(uint32_t owner, uint32_t groups, uint32_t key, const struct px_battle_core_8_api *api);   /* 10873164 */
uint32_t px_battle_group_entry_position_of(uint32_t object, uint32_t key, const struct px_battle_core_8_api *api);               /* 10873158: falls into 10873164 */
uint32_t px_battle_byte_for_key(uint32_t object, uint32_t key, const struct px_pokemon_api *memory);                            /* 10869eb8 */
uint32_t px_battle_row_contains(uint32_t index, uint32_t key, const struct px_battle_core_8_api *api);                          /* 108673f8 */

/* Dispatch and arithmetic. */
uint32_t px_battle_dispatch_if_state_3(uint32_t object, uint32_t value, const struct px_battle_core_8_api *api);               /* 10876308: tail call through a member pointer */
uint32_t px_battle_ratio_fixed_4096(uint32_t object, const struct px_pokemon_api *memory);                                      /* 108713a0 */
void px_battle_sum_offsets(uint32_t handle, const struct px_battle_core_8_api *api);                                            /* 10853d20 */

/* Updates. */
void px_battle_release_children(uint32_t object, const struct px_battle_core_8_api *api);                                       /* 10856954 */
void px_battle_log_message_1f(uint32_t object, uint32_t record, uint32_t c, uint32_t d, const struct px_battle_core_8_api *api); /* 1086b098 */
uint32_t px_battle_open_entry_d(uint32_t object, uint32_t a, uint32_t b, uint32_t c, const struct px_battle_core_8_api *api);  /* 10867a88: tail call of 10867b48 */
uint32_t px_battle_open_entry_3_4(uint32_t object, uint32_t a, uint32_t b, const struct px_battle_core_8_api *api);            /* 1084aaac: tail call of 108658d4 */
uint32_t px_battle_claim_slot(uint32_t object, uint32_t index, uint32_t a, uint32_t b, const struct px_battle_core_8_api *api); /* 108712c0 */
void px_battle_remove_word(uint32_t object, uint32_t key, const struct px_pokemon_api *memory);                                 /* 10869784 */
uint32_t px_battle_move_entry_to_free(uint32_t object, uint32_t source, int32_t start, const struct px_pokemon_api *memory);   /* 1086a7fc */

/* Marker and selector helpers. */
uint32_t px_battle_word_4_continue(uint32_t object, uint32_t a, uint32_t b, uint32_t c, const struct px_battle_core_8_api *api); /* 10874634: falls into 1087463c */
uint32_t px_battle_mark_b66_continue(uint32_t object, const struct px_battle_core_8_api *api);                                  /* 10874a74: tail call of 10855830 */
uint32_t px_battle_select_byte_c2_c3(uint32_t object, uint32_t selector, uint32_t d, const struct px_battle_core_8_api *api);   /* 1085dc68: falls into 1085dce4 */
uint32_t px_battle_marker_10a8_check(uint32_t object, const struct px_battle_core_8_api *api);                                  /* 10871850 */

#endif
