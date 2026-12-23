#ifndef PX_BATTLE_LOW_5_H
#define PX_BATTLE_LOW_5_H

#include "../battle_low_2/battle_low_2.h"

/* DllBattle low-address command handlers, fifth batch: 22 small handlers of a
 * command table in 10807814-10839ba4 (static analysis addresses; runtime
 * addresses are module-relative). A handler takes the battle context ('ctx')
 * and, for most, a pointer to the command's argument words ('args'; the
 * stepped ones take a pointer to a step counter instead) and returns 1 when it
 * is done (the stepped ones return 0 until their last step). Where the
 * original traps on a bad argument, the abort helper 10800394(0, 0, 0) is
 * called and the code goes on, as in the original (REA lists it as FAULT).
 * The names are analyst interpretations; the functions are named by address.
 *
 * 'battler(ctx, args)': the low byte of the first argument word picks an entry
 * of the pointer table at ctx+8 (24 entries from +0x84). Services and virtual
 * methods are called through the low_2 API; 'flag_table' is the logical address
 * of the 5 x 10 flag bytes at 10b07aa6 and 'data_table' that of the data object
 * 108d10d8 (both relocated pointers). */
struct px_battle_low_5_api {
    const struct px_battle_low_2_api *base;
    void (*abort)(void *user);   /* 10800394(0, 0, 0) */
    uint32_t flag_table;
    uint32_t data_table;
};

uint32_t px_battle_command_10807814(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_10808524(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_108086b0(uint32_t ctx, uint32_t step, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_10808ab4(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_10809888(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080b244(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080c020(uint32_t ctx, uint32_t step, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080c074(uint32_t ctx, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080c618(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080c960(uint32_t ctx, uint32_t step, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080cb44(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080cc30(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080e940(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080ea24(uint32_t ctx, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080f3fc(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080f420(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1080fec8(uint32_t ctx, uint32_t args, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_10816aa0(uint32_t ctx, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_10816bf0(uint32_t ctx, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_10816ce0(uint32_t ctx, const struct px_battle_low_5_api *api);
uint32_t px_battle_command_1081701c(uint32_t ctx, const struct px_battle_low_5_api *api);
void px_battle_command_10839ba4(uint32_t ctx, const struct px_battle_low_5_api *api);

#endif
