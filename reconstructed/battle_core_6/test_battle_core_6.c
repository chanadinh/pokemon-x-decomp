#include "battle_core_6.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x20000, TRACE=0x2000, OBJ=0x8000, HELPER=0xa000, HELPER2=0xa800, BUF=0xc000 };
static uint8_t mem[SIZE];
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void w8(void *u,uint32_t a,uint8_t v) { (void)u;CHECK(a<SIZE);mem[a]=v; }
static void w16(void *u,uint32_t a,uint16_t v) { w8(u,a,(uint8_t)v);w8(u,a+1,(uint8_t)(v>>8)); }
static void w32(void *u,uint32_t a,uint32_t v) { w16(u,a,(uint16_t)v);w16(u,a+2,(uint16_t)(v>>16)); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
static unsigned aborts;static uint32_t id_value,hundred;
static uint32_t object_id(void *u,uint32_t object) { (void)u;CHECK(object==OBJ);return id_value; }
static uint32_t value_100(void *u) { (void)u;return hundred; }
static void abort_battle(void *u) { (void)u;++aborts; }
static const struct px_battle_core_6_api api={&memory,NULL,TRACE,object_id,value_100,abort_battle};
static void reset(void)
{
    memset(mem,0,sizeof mem);aborts=0;id_value=0;hundred=0;w32(NULL,OBJ+0x190,HELPER);w32(NULL,OBJ+0x840,HELPER2);
}
static uint32_t rnd(uint32_t *s) { *s=*s*1103515245u+12345u;return *s>>8; }
#define MARKER CHECK(r32(NULL,TRACE+0x6c)==expected)
int main(void)
{
    unsigned cases=0;
    for(uint32_t old=0;old<3;++old){
        const uint32_t olds[3]={0,0x1234,0xffffffffu};uint32_t expected;
        reset();w32(NULL,TRACE+0x6c,olds[old]);w32(NULL,TRACE+0x70,0x55);
        expected=0xa51;px_ui_mark_a51(&api);MARKER;
        expected=0x133b;px_ui_mark_133b(&api);MARKER;
        expected=0x15a3;px_ui_mark_15a3(&api);MARKER;
        expected=0x889;px_ui_mark_889(&api);MARKER;
        expected=0x136d;px_ui_mark_136d(&api);MARKER;
        expected=0x1360;px_ui_mark_1360(&api);MARKER;
        expected=0x137c;px_ui_mark_137c(&api);MARKER;
        w32(NULL,TRACE+0x6c,olds[old]);
        expected=0x15a9;CHECK(px_ui_true_15a9(&api)==1);MARKER;
        expected=0x646;CHECK(px_ui_true_646(&api)==1);MARKER;
        CHECK(r32(NULL,TRACE+0x70)==0x55&&r32(NULL,TRACE+0x68)==0);
        /* Objects. */
        for(uint32_t i=0;i<0x900;i+=4){w32(NULL,OBJ+i,0xa5a5a5a5u);}
        w32(NULL,OBJ+0x190,HELPER);
        w32(NULL,TRACE+0x6c,olds[old]);expected=0x14f8;px_ui_reset_14f8(OBJ,&api);MARKER;
        CHECK(r32(NULL,OBJ+0x6b4)==0&&r32(NULL,OBJ+0x6b8)==0&&r32(NULL,OBJ+0x6bc)==0&&r8(NULL,OBJ+0x875)==0&&r8(NULL,OBJ+0x874)==0&&r8(NULL,OBJ+0x873)==0xa5&&r8(NULL,OBJ+0x876)==0xa5&&r32(NULL,OBJ+0x6c0)==0xa5a5a5a5u);
        w32(NULL,TRACE+0x6c,olds[old]);expected=0xb4a;px_ui_set_742(OBJ,&api);MARKER;CHECK(r8(NULL,OBJ+0x742)==1&&r8(NULL,OBJ+0x743)==0xa5&&r8(NULL,OBJ+0x741)==0xa5);
        w32(NULL,OBJ+0x6b8,0x77);w32(NULL,OBJ+0x6bc,0x78);w8(NULL,OBJ+0x740,9);w32(NULL,TRACE+0x6c,olds[old]);expected=0xf96;px_ui_reset_f96(OBJ,&api);MARKER;CHECK(r8(NULL,OBJ+0x740)==0&&r32(NULL,OBJ+0x6b8)==0&&r32(NULL,OBJ+0x6bc)==0x78&&r8(NULL,OBJ+0x741)==0xa5);
        ++cases;
    }
    reset();w32(NULL,HELPER+0x220,0xdeadbeefu);w8(NULL,HELPER+0x224,0x77);w8(NULL,HELPER+0x225,0x88);w8(NULL,HELPER+0x93,0);
    { uint32_t expected=0x1341;CHECK(px_ui_half_220(OBJ,&api)==0xbeef);MARKER;
      expected=0x1350;CHECK(px_ui_byte_224(OBJ,&api)==0x77);MARKER;
      expected=0x1358;CHECK(px_ui_byte_225(OBJ,&api)==0x88);MARKER;
      expected=0x89a;CHECK(px_ui_free_93(OBJ,&api)==1);MARKER;
      w8(NULL,HELPER+0x93,5);CHECK(px_ui_free_93(OBJ,&api)==0);
      w8(NULL,BUF,0x99);expected=0x1375;CHECK(px_ui_clear_byte_1375(OBJ,BUF,&api)==1&&r8(NULL,BUF)==0);MARKER;
      for(uint32_t i=0;i<0x800;++i){w8(NULL,OBJ+i,0xa5);}
      w32(NULL,OBJ+0x190,HELPER);
      expected=0x712;px_ui_set_state_712(OBJ,0x11223344u,0x55667788u,0x99aabbccu,&api);MARKER;
      CHECK(r32(NULL,OBJ+0x6c0)==0x55667788u&&r32(NULL,OBJ+0x6b8)==0&&r32(NULL,OBJ+0x754)==0x11223344u&&r32(NULL,OBJ+0x758)==0x99aabbccu
            &&r8(NULL,HELPER+0x40)==0x88&&r8(NULL,OBJ+0x25e)==0&&r8(NULL,OBJ+0x25f)==0xa5);++cases; }
    /* Plain accessors. */
    for(uint32_t v=0;v<0x100;++v){reset();w8(NULL,HELPER2+4,(uint8_t)v);CHECK(px_ui_signed_byte_840(OBJ,&memory)==(uint32_t)(int32_t)(int8_t)v);++cases;}
    for(uint32_t flag=0;flag<2;++flag)for(uint32_t key=0;key<2;++key){reset();w32(NULL,BUF,0x111);w32(NULL,BUF+4,key?0x222:0);w8(NULL,BUF+0x1b,(uint8_t)(flag?0x40:0));
        CHECK(px_ui_entry_key(BUF,&memory)==((flag&&key)?0x222u:0x111u));++cases;}
    reset();for(uint32_t i=0;i<0x20;++i){w8(NULL,BUF+i,0xa5);}px_ui_clear_19(BUF,&memory);for(uint32_t i=0;i<0x20;++i){CHECK(r8(NULL,BUF+i)==(i<0x19?0:0xa5));}
    for(uint32_t group=0;group<6;++group){reset();CHECK(px_ui_group_list(BUF,group,&api)==BUF+28*group+4&&aborts==(unsigned)(group>=4));++cases;}
    for(uint32_t seed=1;seed<200;++seed){reset();uint32_t s=seed;hundred=rnd(&s)%5;w32(NULL,BUF,rnd(&s)%5);const uint32_t t=r32(NULL,BUF);
        CHECK(px_ui_above(1,BUF,&api)==(hundred>t)&&px_ui_equals(1,BUF,&api)==(hundred==t)&&px_ui_differs(1,BUF,&api)==(hundred!=t));++cases;}
    for(uint32_t id=0;id<0x120;++id){reset();id_value=id;
        CHECK(px_ui_state_is_68(OBJ,&api)==(id==0x68)&&px_ui_state_is_a0(OBJ,&api)==(id==0xa0||id==0xa1)&&px_ui_state_is_67(OBJ,&api)==(id==0x67||id==0x68));++cases;}
    printf("battle_core_6: %u cases, all tests passed\n",cases);
    return 0;
}
