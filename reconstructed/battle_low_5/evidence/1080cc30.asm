1080cc30  10402de9  stmdb sp!,{r4,lr}
1080cc34  d000c2e1  ldrd r0, r1, [r2,#0x0]
1080cc38  3c209fe5  ldr r2, [0x1080cc7c]
1080cc3c  ff1001e2  and r1, r1, #0xff
1080cc40  0a0051e3  cmp r1, #0xa
1080cc44  ff0000e2  and r0, r0, #0xff
1080cc48  05005033  cmpcc r0, #0x5
1080cc4c  0400002a  bcs 0x1080cc64
1080cc50  003180e0  add r3, r0, r0, lsl #0x2
1080cc54  0000a0e3  mov r0, #0x0
1080cc58  832082e0  add r2, r2, r3, lsl #0x1
1080cc5c  0100c2e7  strb r0, [r2,r1]
1080cc60  030000ea  b 0x1080cc74
1080cc64  0020a0e3  mov r2, #0x0
1080cc68  0210a0e1  cpy r1, r2
1080cc6c  0200a0e1  cpy r0, r2
1080cc70  c7cdffeb  bl 0x10800394
1080cc74  0100a0e3  mov r0, #0x1
1080cc78  1080bde8  ldmia sp!,{r4,pc}
