10869eb8  04402de5  str r4, [sp,#-0x4]!
10869ebc  52c1d0e5  ldrb r12, [r0,#0x152]
10869ec0  00005ce3  cmp r12, #0x0
10869ec4  2900000a  beq 0x10869f70
10869ec8  01200ce2  and r2, r12, #0x1
10869ecc  000052e3  cmp r2, #0x0
10869ed0  0030a0e3  mov r3, #0x0
10869ed4  0d00009a  bls 0x10869f10
10869ed8  834163e0  rsb r4, r3, r3, lsl #0x3
10869edc  844080e0  add r4, r0, r4, lsl #0x1
10869ee0  014c84e2  add r4, r4, #0x100
10869ee4  bc41d4e1  ldrh r4, [r4,#0x1c]
10869ee8  010054e1  cmp r4, r1
10869eec  0400001a  bne 0x10869f04
10869ef0  831163e0  rsb r1, r3, r3, lsl #0x3
10869ef4  810080e0  add r0, r0, r1, lsl #0x1
10869ef8  1e01d0e5  ldrb r0, [r0,#0x11e]
10869efc  04409de4  ldr r4, [sp],#0x4
10869f00  1eff2fe1  bx lr
10869f04  013083e2  add r3, r3, #0x1
10869f08  030052e1  cmp r2, r3
10869f0c  f1ffff8a  bhi 0x10869ed8
10869f10  0c0052e1  cmp r2, r12
10869f14  1500002a  bcs 0x10869f70
10869f18  823162e0  rsb r3, r2, r2, lsl #0x3
10869f1c  833080e0  add r3, r0, r3, lsl #0x1
10869f20  013c83e2  add r3, r3, #0x100
10869f24  bc41d3e1  ldrh r4, [r3,#0x1c]
10869f28  010054e1  cmp r4, r1
10869f2c  0400001a  bne 0x10869f44
10869f30  821162e0  rsb r1, r2, r2, lsl #0x3
10869f34  810080e0  add r0, r0, r1, lsl #0x1
10869f38  1e01d0e5  ldrb r0, [r0,#0x11e]
10869f3c  04409de4  ldr r4, [sp],#0x4
10869f40  1eff2fe1  bx lr
10869f44  ba32d3e1  ldrh r3, [r3,#0x2a]
10869f48  010053e1  cmp r3, r1
10869f4c  0400001a  bne 0x10869f64
10869f50  821162e0  rsb r1, r2, r2, lsl #0x3
10869f54  810080e0  add r0, r0, r1, lsl #0x1
10869f58  2c01d0e5  ldrb r0, [r0,#0x12c]
10869f5c  04409de4  ldr r4, [sp],#0x4
10869f60  1eff2fe1  bx lr
10869f64  022082e2  add r2, r2, #0x2
10869f68  02005ce1  cmp r12, r2
10869f6c  e9ffff8a  bhi 0x10869f18
10869f70  04409de4  ldr r4, [sp],#0x4
10869f74  0000a0e3  mov r0, #0x0
10869f78  1eff2fe1  bx lr
