#ifndef PX_BATTLE_LOW_7_H
#define PX_BATTLE_LOW_7_H

#include "../battle_low_2/battle_low_2.h"

/* DllBattle low-address command handlers, seventh batch: 24 more handlers of
 * the command table whose parts battle_low_5 and battle_low_6 reconstructed,
 * and one helper they lead to (static analysis addresses; runtime addresses
 * are module-relative). A handler takes the battle context ('ctx') and the
 * command's argument words ('args'; the stepped ones also take a pointer to a
 * step counter) and returns 1 when it is done (the stepped ones return 0 until
 * their last step). Where the original traps on a bad argument, the abort
 * helper 10800394(0, 0, 0) is called and the code goes on, as in the original
 * (REA lists it as FAULT). The names are analyst interpretations; the
 * functions are named by address.
 *
 * 'battler(ctx, args)': the low byte of the first argument word picks an entry
 * of the pointer table at ctx+8 (24 entries from +0x84), as in battle_low_5.
 * Services are called through the low_2 API. 'marker' is the value that
 * 1080d694 and 1080bda8 compare with the word at ctx+0x30 (literals 1080d6fc
 * and 1080be44: the relocated code pointer 108072e4, which with the zero word
 * at +0x34 looks like a member-function pointer test). 'object' is the logical
 * address of the relocated data object 108d10d8 (battle_low_5's data table)
 * that 10811984 and 10811a3c read two words from (literals 10811a1c and
 * 10811ad4). 1080d8f4 builds a seven-byte
 * record on its stack and passes its address to 1086fbcc: 'call_bytes' is that
 * call, with the record's bytes. */
struct px_battle_low_7_api {
    const struct px_battle_low_2_api *base;
    void (*abort)(void *user);   /* 10800394(0, 0, 0) */
    uint32_t marker;
    uint32_t object;
    uint32_t (*call_bytes)(void *user, uint32_t target, uint32_t a, const uint8_t *bytes, uint32_t count);
};

/* 'args' commands (the battler's record is the one the first argument names). */
uint32_t px_battle_command_10808584(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_10808c24(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_10808d18(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080afdc(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080b0fc(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080c244(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080c354(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080c3ec(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080d8f4(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080d984(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080d9ec(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080da6c(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080daec(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080e824(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080e8b0(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080e9a0(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080f804(uint32_t ctx, uint32_t args, const struct px_battle_low_7_api *api);
/* Stepped commands: 'step' points at the step counter. */
uint32_t px_battle_command_1080bda8(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080d694(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080d7ac(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_1080d840(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_10810c3c(uint32_t ctx, uint32_t step, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_10811984(uint32_t ctx, uint32_t step, const struct px_battle_low_7_api *api);
uint32_t px_battle_command_10811a3c(uint32_t ctx, uint32_t step, const struct px_battle_low_7_api *api);

/* The helper battle_low_6's 108084b8 calls ('object' is the battler record: the byte count at +0x152 bounds the
 * index; the original returns whatever its tail call or its last register holds, which nothing reads). */
void px_battle_service_1082ad20(uint32_t object, uint32_t index, uint32_t amount, const struct px_battle_low_7_api *api);

#endif
