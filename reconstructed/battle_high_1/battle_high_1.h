#ifndef PX_BATTLE_HIGH_1_H
#define PX_BATTLE_HIGH_1_H

#include "../pokemon_constructor/pokemon_constructor.h"

/* DllBattle high-address functions, first batch: 35 functions of 16 to 504
 * bytes at 108a6000 and up (static analysis addresses; runtime addresses are
 * module-relative). The names are analyst interpretations.
 *
 * Calls to import thunks (1080xxxx), to functions reconstructed elsewhere or
 * not at all, and virtual calls go through one callback, `call`, with the
 * target address and up to five word arguments (r0-r3 and the first stack
 * word); it returns r0. A virtual call reads the method pointer from the
 * object's table in memory and calls it with the object. Argument registers
 * the listing does not set are passed as 0, except that registers still
 * holding an input of the function are passed on. A function that ends by
 * branching to such a target returns its result. Where a function falls
 * through into code of another function of this batch, that code is called
 * directly. The abort helper 10800394 (REA lists its call as "FAULT") is
 * `abort`; the original does not return from it, the host continues with the
 * code that follows the fault idiom, as the neighbouring reconstructions do. */
struct px_battle_high_1_api {
    const struct px_pokemon_api *memory;
    void *user;
    uint32_t (*call)(void *user, uint32_t function, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
    void (*abort)(void *user);                                                  /* 10800394 */
    /* Static addresses reached through relocated literals. */
    uint32_t table_db930;    /* 108db930: stored at +0 by 108c6d9c and 108c6d64 (literals 108c6dcc, 108c6d98) */
    uint32_t table_db898;    /* 108db898: stored at +0 by 108ccebc (literal 108ccf1c) */
    uint32_t group_bounds;   /* 108d10db: four bytes, the lower bound of each key group (literal 108c78a8) */
};

/* Object set-up and tear-down. */
uint32_t px_battle_high_init_self_pointer(uint32_t object, const struct px_battle_high_1_api *api);       /* 108c6d24 */
uint32_t px_battle_high_call_066c_then_01c4(uint32_t object, const struct px_battle_high_1_api *api);     /* 108c6d4c */
uint32_t px_battle_high_reset_table_free_buffer(uint32_t object, const struct px_battle_high_1_api *api); /* 108c6d9c */
uint32_t px_battle_high_reset_table_free_buffer_delete(uint32_t object, const struct px_battle_high_1_api *api); /* 108c6d64 */
uint32_t px_battle_high_reset_table_release_children(uint32_t object, const struct px_battle_high_1_api *api); /* 108ccebc */
uint32_t px_battle_high_release_children_a(uint32_t object, const struct px_battle_high_1_api *api);      /* 108cc8a4 */
uint32_t px_battle_high_release_children_b(uint32_t object, const struct px_battle_high_1_api *api);      /* 108ccb84 */
uint32_t px_battle_high_release_children_c(uint32_t object, const struct px_battle_high_1_api *api);      /* 108ccf20 */
uint32_t px_battle_high_clear_word_and_byte(uint32_t object, const struct px_pokemon_api *memory);        /* 108c9e58 */

/* Small queries. */
uint32_t px_battle_high_byte_5_nonzero(uint32_t object, const struct px_pokemon_api *memory);             /* 108c8440 */
uint32_t px_battle_high_slot_838_empty(uint32_t object, uint32_t index, const struct px_pokemon_api *memory); /* 108c758c */
uint32_t px_battle_high_pool_address(uint32_t object, const struct px_battle_high_1_api *api);            /* 108c7424 */
uint32_t px_battle_high_kind_is_1_or_3(uint32_t object, const struct px_battle_high_1_api *api);          /* 108c8f08 */
uint32_t px_battle_high_kind_not_4(uint32_t object, const struct px_battle_high_1_api *api);              /* 108c8f94 */
uint32_t px_battle_high_both_flags_set(uint32_t object, const struct px_battle_high_1_api *api);          /* 108c8760 */
uint32_t px_battle_high_flags_match_815(uint32_t object, const struct px_battle_high_1_api *api);         /* 108c75e0 */
uint32_t px_battle_high_flag_by_index_84(uint32_t object, const struct px_battle_high_1_api *api);        /* 108c7638: vcall, then the table lookup inside the same body */
uint32_t px_battle_high_select_flag_or_value(uint32_t object, uint32_t value, const struct px_battle_high_1_api *api); /* 108c924c */
uint32_t px_battle_high_limit_below_virtual(uint32_t object, uint32_t index, const struct px_battle_high_1_api *api); /* 108c8e4c */
uint32_t px_battle_high_condition_kind_5(uint32_t object, uint32_t a, uint32_t kind, uint32_t d, uint32_t e, uint32_t f, const struct px_battle_high_1_api *api); /* 108c4e70 */
uint32_t px_battle_high_condition_kind_2(uint32_t object, uint32_t a, uint32_t kind, uint32_t d, uint32_t e, uint32_t f, const struct px_battle_high_1_api *api); /* 108c45d0 */
uint32_t px_battle_high_side_code(uint32_t object, uint32_t value, const struct px_battle_high_1_api *api); /* 108c7924 */
uint32_t px_battle_high_find_recent_entry(uint32_t table, uint32_t key, const struct px_pokemon_api *memory); /* 108c9b28 */

/* Forwarding helpers (tail calls). */
uint32_t px_battle_high_halfword_of_79b0(uint32_t object, const struct px_battle_high_1_api *api);        /* 108c8f80 */
uint32_t px_battle_high_forward_82f4_to_6670(uint32_t object, const struct px_battle_high_1_api *api);    /* 108c91fc */
uint32_t px_battle_high_forward_vcall_110_to_707d0(uint32_t object, const struct px_battle_high_1_api *api); /* 108c9018 */
uint32_t px_battle_high_forward_vcall_5c_to_f7c4(uint32_t object, const struct px_battle_high_1_api *api); /* 108c9220 */
uint32_t px_battle_high_forward_vcall_5c_to_8288(uint32_t object, const struct px_battle_high_1_api *api); /* 108c825c: falls into 108c8288 */
uint32_t px_battle_high_adjust_f7c8_by_kind_3(uint32_t object, const struct px_battle_high_1_api *api);   /* 108c8288 */
uint32_t px_battle_high_forward_when_active(uint32_t object, const struct px_battle_high_1_api *api);     /* 108c5df4: tail call of 10801d14 */
uint32_t px_battle_high_clear_flag_64_when_active(uint32_t object, const struct px_battle_high_1_api *api); /* 108c5cc8 */
uint32_t px_battle_high_byte_19_tail_4(uint32_t object, const struct px_battle_high_1_api *api);          /* 108bc73c: tail call of 10880264 */
uint32_t px_battle_high_check_then_forward(uint32_t object, const struct px_battle_high_1_api *api);      /* 108bc710 */
uint32_t px_battle_high_position_or_ff(uint32_t object, uint32_t groups, uint32_t key, const struct px_battle_high_1_api *api); /* 108c78c0 */

/* Slot table update. */
void px_battle_high_record_slot(uint32_t object, uint32_t record, uint32_t extra, const struct px_battle_high_1_api *api); /* 108c76b0 */

#endif
