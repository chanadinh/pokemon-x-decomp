10882cb4  30402de9  stmdb sp!,{r4,r5,lr}
10882cb8  14d04de2  sub sp, sp, #0x14
10882cbc  0140a0e1  cpy r4, r1
10882cc0  0050a0e1  cpy r5, r0
10882cc4  0120a0e3  mov r2, #0x1
10882cc8  0d10a0e1  cpy r1, sp
10882ccc  78fbfdeb  bl 0x10801ab4
10882cd0  0120a0e3  mov r2, #0x1
10882cd4  0c108de2  add r1, sp, #0xc
10882cd8  0500a0e1  cpy r0, r5
10882cdc  08f6fdeb  bl 0x10800504
10882ce0  0c009de5  ldr r0, [sp,#0xc]
10882ce4  010050e3  cmp r0, #0x1
10882ce8  0500001a  bne 0x10882d04
10882cec  5d02d4e5  ldrb r0, [r4,#0x25d]
10882cf0  000050e3  cmp r0, #0x0
10882cf4  0200000a  beq 0x10882d04
10882cf8  020a9ded  vldr.32 s0, [sp,#0x8]
10882cfc  400ab1ee  vneg.f32 s0, s0
10882d00  020a8ded  vstr.32 s0, [sp,#0x8]
10882d04  c80094e5  ldr r0, [r4,#0xc8]
10882d08  0d10a0e1  cpy r1, sp
10882d0c  a8f8fdeb  bl 0x10800fb4
10882d10  14d08de2  add sp, sp, #0x14
10882d14  3080bde8  ldmia sp!,{r4,r5,pc}
