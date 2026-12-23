1084aaac  f0412de9  stmdb sp!,{r4,r5,r6,r7,r8,lr}
1084aab0  0260a0e1  cpy r6, r2
1084aab4  0070a0e1  cpy r7, r0
1084aab8  0150a0e1  cpy r5, r1
1084aabc  772600eb  bl 0x108544a0
1084aac0  0080a0e1  cpy r8, r0
1084aac4  130a00eb  bl 0x1084d318
1084aac8  000050e3  cmp r0, #0x0
1084aacc  0520a0e1  cpy r2, r5
1084aad0  1400000a  beq 0x1084ab28
1084aad4  0310a0e3  mov r1, #0x3
1084aad8  0700a0e1  cpy r0, r7
1084aadc  267d00eb  bl 0x10869f7c
1084aae0  0040a0e1  cpy r4, r0
1084aae4  d220a0e3  mov r2, #0xd2
1084aae8  0210a0e3  mov r1, #0x2
1084aaec  040080e2  add r0, r0, #0x4
1084aaf0  f70900eb  bl 0x1084d2d4
1084aaf4  0510a0e1  cpy r1, r5
1084aaf8  040084e2  add r0, r4, #0x4
1084aafc  e60900eb  bl 0x1084d29c
1084ab00  000094e5  ldr r0, [r4,#0x0]
1084ab04  0410a0e1  cpy r1, r4
1084ab08  020580e3  orr r0, r0, #0x800000
1084ab0c  000084e5  str r0, [r4,#0x0]
1084ab10  0700a0e1  cpy r0, r7
1084ab14  0b7400eb  bl 0x10867b48
1084ab18  f041bde8  ldmia sp!,{r4,r5,r6,r7,r8,lr}
1084ab1c  0110a0e3  mov r1, #0x1
1084ab20  5300a0e3  mov r0, #0x53
1084ab24  6a6b00ea  b 0x108658d4
1084ab28  0410a0e3  mov r1, #0x4
1084ab2c  0700a0e1  cpy r0, r7
1084ab30  117d00eb  bl 0x10869f7c
1084ab34  0040a0e1  cpy r4, r0
1084ab38  0650c0e5  strb r5, [r0,#0x6]
1084ab3c  0610a0e1  cpy r1, r6
1084ab40  0800a0e1  cpy r0, r8
1084ab44  ea0900eb  bl 0x1084d2f4
1084ab48  0010a0e1  cpy r1, r0
1084ab4c  000094e5  ldr r0, [r4,#0x0]
1084ab50  b410c4e1  strh r1, [r4,#0x4]
1084ab54  34209fe5  ldr r2, [0x1084ab90]
1084ab58  020580e3  orr r0, r0, #0x800000
1084ab5c  000084e5  str r0, [r4,#0x0]
1084ab60  0210a0e3  mov r1, #0x2
1084ab64  080084e2  add r0, r4, #0x8
1084ab68  d90900eb  bl 0x1084d2d4
1084ab6c  0510a0e1  cpy r1, r5
1084ab70  080084e2  add r0, r4, #0x8
1084ab74  c80900eb  bl 0x1084d29c
1084ab78  0410a0e1  cpy r1, r4
1084ab7c  0700a0e1  cpy r0, r7
1084ab80  f07300eb  bl 0x10867b48
1084ab84  00f020e3  nop
1084ab88  00f020e3  nop
1084ab8c  e1ffffea  b 0x1084ab18
