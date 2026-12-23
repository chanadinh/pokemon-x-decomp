#ifndef PX_BATTLE_CORE_9_H
#define PX_BATTLE_CORE_9_H

#include "../battle_core_8/battle_core_8.h"

/* DllBattle frontier helpers, ninth batch: 20 functions of 72 to 264 bytes in
 * 10840000-10880000 and 108a6000 and up that committed code already calls
 * (static analysis addresses; runtime addresses are module-relative). Eight
 * of them dispatch through a jump table (a `ldrcc pc, [pc, rN, lsl #2]` over a
 * small index); the tables are modelled as `switch` statements from the
 * relocated words of the original module. The names are analyst
 * interpretations.
 *
 * Calls to import thunks (1080xxxx), to helpers reconstructed elsewhere or
 * not at all, and virtual calls go through one callback, `call`, with the
 * target address and up to five word arguments (r0-r3 and the first stack
 * word); it returns r0. Argument registers the listing does not set are
 * passed as 0. A function that ends by branching to such a target, or by
 * falling through into the function that follows it, returns its result. The
 * abort helper 10800394 (REA lists its call as "FAULT") is `abort`; the
 * original does not return from it, the host continues with the code that
 * follows the fault idiom, as the neighbouring reconstructions do. */
struct px_battle_core_9_api {
    const struct px_pokemon_api *memory;
    void *user;
    uint32_t (*call)(void *user, uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
    void (*abort)(void *user);                                                  /* 10800394 */
    /* Static addresses reached through relocated literals. */
    uint32_t trace;       /* 108fcb18: word +0x6c holds the method marker (literals 10871ecc, 10871b04, 10874b60) */
    uint32_t global_ca00; /* 108fca00: byte +0 and word +0x54 (literals 10860e70, 1086eff4) */
    uint32_t table_1d00;  /* 108d1d00: five-byte rows (literal 108729f4) */
    uint32_t table_1d0a;  /* 108d1d0a: five-byte rows (literal 108729f8) */
    uint32_t data_7ad8;   /* 10b07ad8: a data block with a byte at +0x11 and a halfword at +0x1ab0 (literal 10874874) */
    uint32_t table_f44c;  /* 108cf44c: 24-byte entries with a word at +8 (literal 10850a48) */
    uint32_t table_f908;  /* 108cf908: 24-byte entries with a word at +8 (literal 1084fef0) */
};

/* Jump-table helpers. */
uint32_t px_battle_stat_half_for_kind(uint32_t object, const struct px_battle_core_9_api *api);                                /* 108743a8: falls into 10874420 */
uint32_t px_battle_kind_flags(uint32_t kind, const struct px_battle_core_9_api *api);                                           /* 10860e00 */
uint32_t px_battle_parity_value(uint32_t object, uint32_t value, const struct px_battle_core_9_api *api);                       /* 10872954 */
uint32_t px_battle_kind_count_code(uint32_t kind, uint32_t value, uint32_t count, const struct px_battle_core_9_api *api);      /* 1086de1c */
uint32_t px_battle_twelve_minus_byte(uint32_t object, uint32_t index, const struct px_battle_core_9_api *api);                  /* 1084b82c */
uint32_t px_battle_apply_offsets_f44c(uint32_t object, const struct px_battle_core_9_api *api);                                 /* 10850998: tail call of 10853d20 */
uint32_t px_battle_apply_offsets_f908(uint32_t object, const struct px_battle_core_9_api *api);                                 /* 1084fe30: tail call of 10853d20 */
void px_battle_add_clamped(uint32_t object, uint32_t index, uint32_t amount, const struct px_battle_core_9_api *api);          /* 108706e4 */

/* Lookups and tests. */
uint32_t px_battle_entry_half(uint32_t object, uint32_t out, const struct px_battle_core_9_api *api);                           /* 10874810 */
uint32_t px_battle_prune_halves(uint32_t object, const struct px_battle_core_9_api *api);                                       /* 1087168c */
uint32_t px_battle_marker_1085_check(uint32_t object, const struct px_battle_core_9_api *api);                                  /* 10871e3c */
uint32_t px_battle_slots_compatible(uint32_t object, uint32_t a, uint32_t b, uint32_t flag, const struct px_battle_core_9_api *api); /* 1084b67c */

/* Updates. */
void px_battle_clear_ready_flags(uint32_t object, const struct px_battle_core_9_api *api);                                      /* 1086ed04 */
uint32_t px_battle_switch_slot_owner(uint32_t object, uint32_t owner, uint32_t a, const struct px_battle_core_9_api *api);      /* 1086fde0 */
uint32_t px_battle_reset_and_start(uint32_t object, uint32_t b, uint32_t c, const struct px_battle_core_9_api *api);            /* 10871a58: tail call of 1080024c */
void px_battle_push_history(uint32_t object, uint32_t value, const struct px_battle_core_9_api *api);                           /* 1086fbcc */
void px_battle_collect_halves(uint32_t object, const struct px_pokemon_api *memory);                                            /* 10871718 */
void px_battle_reset_and_query(uint32_t object, uint32_t index, uint32_t value, const struct px_battle_core_9_api *api);        /* 10874a94 */
uint32_t px_battle_load_stats(uint32_t object, uint32_t flag, const struct px_battle_core_9_api *api);                          /* 1086fff0: tail call of 108009b4 */
void px_battle_queue_message(uint32_t object, uint32_t kind, uint32_t source, uint32_t length, const struct px_battle_core_9_api *api); /* 1086eef4 */

#endif
