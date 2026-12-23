108bc710  10402de9  stmdb sp!,{r4,lr}
108bc714  0040a0e1  cpy r4, r0
108bc718  1900d0e5  ldrb r0, [r0,#0x19]
108bc71c  0410a0e3  mov r1, #0x4
108bc720  3ffefeeb  bl 0x1087c024
108bc724  000050e3  cmp r0, #0x0
108bc728  0200001a  bne 0x108bc738
108bc72c  0400a0e1  cpy r0, r4
108bc730  1040bde8  ldmia sp!,{r4,lr}
108bc734  6facfeea  b 0x108678f8
108bc738  1080bde8  ldmia sp!,{r4,pc}
