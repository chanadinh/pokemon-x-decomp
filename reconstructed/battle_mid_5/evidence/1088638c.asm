1088638c  10402de9  stmdb sp!,{r4,lr}
10886390  08d04de2  sub sp, sp, #0x8
10886394  0040a0e1  cpy r4, r0
10886398  0120a0e3  mov r2, #0x1
1088639c  0d10a0e1  cpy r1, sp
108863a0  57e8fdeb  bl 0x10800504
108863a4  0120a0e3  mov r2, #0x1
108863a8  04108de2  add r1, sp, #0x4
108863ac  0400a0e1  cpy r0, r4
108863b0  53e8fdeb  bl 0x10800504
108863b4  08d08de2  add sp, sp, #0x8
108863b8  1080bde8  ldmia sp!,{r4,pc}
