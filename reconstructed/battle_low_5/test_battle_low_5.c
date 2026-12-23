#include "battle_low_5.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x10000, CTX=0x1000, TBL=0x3000, FLAG=0x5000, DATA=0x5100, STEP=0x5200, ARGS=0x5300, STATE=0x5400, OBJ=0x6000, P2=0x7000, BATS=0x8000 };
static uint8_t mem[SIZE],expect_mem[SIZE];
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void w8(void *u,uint32_t a,uint8_t v) { (void)u;CHECK(a<SIZE);mem[a]=v; }
static void w16(void *u,uint32_t a,uint16_t v) { w8(u,a,(uint8_t)v);w8(u,a+1,(uint8_t)(v>>8)); }
static void w32(void *u,uint32_t a,uint32_t v) { w16(u,a,(uint16_t)v);w16(u,a+2,(uint16_t)(v>>16)); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
static char log_[1024];static unsigned aborts;static uint32_t ok_flag,alloc_ret;
static void notef(const char *f,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t g,uint32_t h)
{ char t[200];snprintf(t,sizeof t,f,a,b,c,d,e,g,h);strncat(log_,t,sizeof log_-strlen(log_)-1); }
static uint32_t hash(uint32_t t,uint32_t a) { return t^(a*0x9e3779b1u); }
static uint32_t service_value(uint32_t t,uint32_t a)
{
    switch(t){case 0x108762f4:case 0x1083c984:case 0x1083ef8c:return ok_flag;case 0x108001f4:return alloc_ret;default:return hash(t,a);}
}
static uint32_t call(void *u,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ (void)u;notef("c%x(%x,%x,%x,%x) ",t,a,b,c,d,0,0);return service_value(t,a); }
static uint32_t call_stack(void *u,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t s0,uint32_t s1)
{ (void)u;notef("s%x(%x,%x,%x,%x|%x,%x) ",t,a,b,c,d,s0,s1);return service_value(t,a); }
static uint32_t vcall(void *u,uint32_t o,uint32_t off,uint32_t a) { (void)u;(void)o;(void)off;(void)a;CHECK(0);return 0; }
static const struct px_battle_low_2_api base={&memory,NULL,STATE,call,call_stack,vcall};
static void trap(void *u) { (void)u;++aborts;notef("A ",0,0,0,0,0,0,0); }
static const struct px_battle_low_5_api api={&base,trap,FLAG,DATA};
static unsigned long long lcg=0x4242;
static uint32_t rnd(void) { lcg=lcg*6364136223846793005ULL+1442695040888963407ULL;return (uint32_t)(lcg>>33); }
static void setup(void)
{
    for(unsigned i=0;i<SIZE;++i)mem[i]=(uint8_t)rnd();
    w32(NULL,CTX+8,TBL);for(unsigned i=0;i<256;++i)w32(NULL,TBL+0x84+4*i,BATS+0x400*(i%8));
    w32(NULL,CTX,OBJ);w32(NULL,OBJ+0x10,P2);
    log_[0]=0;aborts=0;ok_flag=rnd()%2;alloc_ret=rnd()%2?0u:(rnd()|1);
    memcpy(expect_mem,mem,SIZE);
}
static void e8(uint32_t a,uint32_t v) { expect_mem[a]=(uint8_t)v; }
static void e16(uint32_t a,uint32_t v) { e8(a,v);e8(a+1,v>>8); }
static void e32(uint32_t a,uint32_t v) { e16(a,v);e16(a+2,v>>16); }
static void done(const char *want,unsigned want_aborts)
{
    if(strcmp(log_,want)){fprintf(stderr,"got  %s\nwant %s\n",log_,want);CHECK(0);}
    if(memcmp(mem,expect_mem,SIZE)){for(unsigned i=0;i<SIZE;++i)if(mem[i]!=expect_mem[i]){fprintf(stderr,"byte %x = %x want %x\n",i,mem[i],expect_mem[i]);break;}CHECK(0);}
    CHECK(aborts==want_aborts);
}
static void cat(char *w,const char *f,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ char t[200];snprintf(t,sizeof t,f,a,b,c,d);strcat(w,t); }
static unsigned long cases;
#define TRIALS for(unsigned t=0;t<100;++t)
/* The battler an id picks, and the aborts and log text the lookup causes. */
static uint32_t pick(uint32_t id,char *want,unsigned *aborts_expected)
{
    uint32_t p=BATS+0x400*(id%8);
    if(id>=0x18){strcat(want,"A ");++*aborts_expected;}
    return p;
}
static void choose_id(uint32_t *id,int *zero_slot)
{
    const uint32_t k=rnd()%4;*zero_slot=0;
    if(k==0)*id=(rnd()%4==0)?0x18u:0x18+rnd()%0xe8;else{*id=rnd()%0x18;if(k==1){*zero_slot=1;w32(NULL,TBL+0x84+4**id,0);}}
    *id|=(rnd()%3==0)?(rnd()&0xffffff00u):0;
}
int main(void)
{
    char want[1024];
    /* Battler commands: 10807814, 10808524, 10808ab4, 1080cb44, 1080e940, 1080fec8. */
    for(unsigned f=0;f<6;++f)TRIALS{setup();uint32_t id;int zero;choose_id(&id,&zero);const uint32_t a1=rnd();w32(NULL,ARGS,id);w32(NULL,ARGS+4,a1);memcpy(expect_mem,mem,SIZE);
        want[0]=0;unsigned na=0;uint32_t p;
        if(id%0x100>=0x18){strcat(want,"A ");++na;}
        if(zero){strcat(want,"A ");++na;p=0;}else p=BATS+0x400*((id&0xff)%8);
        if(id%0x100<0x18&&!zero&&0){}
        uint32_t r;
        switch(f){
            case 0:r=px_battle_command_10807814(CTX,ARGS,&api);e16(p+0x10,0);cat(want,"c108003fc(%x,0,0,0) ",r32(NULL,p),0,0,0);break;
            case 1:r=px_battle_command_10808524(CTX,ARGS,&api);e16(p+0x12,a1);break;
            case 2:r=px_battle_command_10808ab4(CTX,ARGS,&api);cat(want,"c1082a974(%x,0,0,0) ",p,0,0,0);break;
            case 3:r=px_battle_command_1080cb44(CTX,ARGS,&api);cat(want,"c1086fd8c(%x,%x,0,0) ",p,a1&0xffff,0,0);break;
            case 4:r=px_battle_command_1080e940(CTX,ARGS,&api);e16(p+0x208,0);break;
            default:r=px_battle_command_1080fec8(CTX,ARGS,&api);e16(p+0x14,0);break;}
        CHECK(r==1);(void)pick;done(want,na);++cases;}
    /* Two-step commands: 108086b0 and 1080c020, then 1080c960. */
    for(unsigned f=0;f<3;++f)TRIALS{setup();static const uint32_t steps[5]={0,1,2,0xffffffffu,7};const uint32_t n=steps[rnd()%5];w32(NULL,STEP,n);w32(NULL,ARGS,rnd());
        w32(NULL,CTX+0xc8,rnd());memcpy(expect_mem,mem,SIZE);const uint32_t obj=r32(NULL,CTX+0xc8);const uint32_t a0=r32(NULL,ARGS)&0xff;
        uint32_t r;want[0]=0;uint32_t ret=0;
        if(f==0){r=px_battle_command_108086b0(CTX,STEP,&api);
            if(n==0){cat(want,"c10876308(%x,2,0,0) ",obj,0,0,0);e32(STEP,1);}else if(n==1){cat(want,"c108762f4(%x,0,0,0) ",obj,0,0,0);ret=ok_flag?1:0;}}
        else if(f==1){r=px_battle_command_1080c020(CTX,STEP,&api);
            if(n==0){cat(want,"c1083e800(%x,0,0,0) ",obj,0,0,0);e32(STEP,1);}else if(n==1){cat(want,"c1083c984(%x,0,0,0) ",obj,0,0,0);ret=ok_flag?1:0;}}
        else{r=px_battle_command_1080c960(CTX,STEP,ARGS,&api);
            if(n==0){cat(want,"c1083b030(%x,%x,0,0) ",obj,a0,0,0);e32(STEP,1);}else{cat(want,"c1083ef8c(%x,0,0,0) ",obj,0,0,0);ret=ok_flag?1:0;}}
        CHECK(r==ret);done(want,0);++cases;}
    /* 10809888. */
    TRIALS{setup();const uint32_t code=rnd()%3==0?0xa+rnd()%8:rnd()%0xb;const uint32_t full=code|(rnd()%2?(rnd()&0xffffff00u):0),v=rnd();w32(NULL,ARGS,full);w32(NULL,ARGS+4,v);memcpy(expect_mem,mem,SIZE);
        const uint32_t obj=r32(NULL,CTX+0x40);const uint32_t r=px_battle_command_10809888(CTX,ARGS,&api);want[0]=0;unsigned na=0;
        if(code>=0xb){strcat(want,"A ");++na;}if(code==0xa){strcat(want,"A ");++na;}
        cat(want,"c108712c0(%x,%x,%x,0) ",obj,code,v,0);CHECK(r==1);done(want,na);++cases;}
    /* 1080b244. */
    TRIALS{setup();const uint32_t code=rnd()%8;const uint32_t full=code|(rnd()%2?(rnd()&0xffffff00u):0);w32(NULL,ARGS,full);memcpy(expect_mem,mem,SIZE);
        const uint32_t r=px_battle_command_1080b244(CTX,ARGS,&api);want[0]=0;unsigned na=0;if(code>=4){strcat(want,"A ");++na;}
        cat(want,"c10870554(%x,",r32(NULL,CTX),0,0,0);cat(want,"%x,%x,0) ",TBL+28*code+4,code,0,0);CHECK(r==1);done(want,na);++cases;}
    /* 1080c074. */
    TRIALS{setup();const uint32_t r=px_battle_command_1080c074(CTX,&api);e8(OBJ+0x7d8,1);e8(OBJ+0x7d9,1);e32(OBJ+0x7e0,r32(NULL,P2+0x40));
        CHECK(r==1);done("c1080046c(a,0,0,0) ",0);++cases;}
    /* 1080c618 and 1080cc30. */
    for(unsigned f=0;f<2;++f)TRIALS{setup();const uint32_t a=rnd()%7,b=rnd()%13;const uint32_t fa=a|(rnd()%2?(rnd()&0xffffff00u):0),fb=b|(rnd()%2?(rnd()&0xffffff00u):0);
        w32(NULL,ARGS,fa);w32(NULL,ARGS+4,fb);memcpy(expect_mem,mem,SIZE);
        const uint32_t r=f?px_battle_command_1080cc30(CTX,ARGS,&api):px_battle_command_1080c618(CTX,ARGS,&api);want[0]=0;unsigned na=0;
        if(a<5&&b<10)e8(FLAG+10*a+b,f?0:1);else{strcat(want,"A ");++na;}
        CHECK(r==1);done(want,na);++cases;}
    /* 1080ea24, 1080f3fc, 1080f420. */
    TRIALS{setup();const uint32_t a=rnd(),b=rnd();w32(NULL,ARGS,a);w32(NULL,ARGS+4,b);memcpy(expect_mem,mem,SIZE);const uint32_t o=r32(NULL,CTX+0x40);
        CHECK(px_battle_command_1080ea24(CTX,&api)==1);snprintf(want,sizeof want,"c108298ec(%x,0,0,0) ",o);
        CHECK(px_battle_command_1080f3fc(CTX,ARGS,&api)==1);cat(want,"c1086f878(%x,%x,%x,0) ",o,a&0xff,b&0xff,0);
        CHECK(px_battle_command_1080f420(CTX,ARGS,&api)==1);cat(want,"c10829658(%x,%x,0,0) ",o,a&0xff,0,0);done(want,0);++cases;}
    /* 10816aa0 and 10816bf0. */
    TRIALS{setup();CHECK(px_battle_command_10816aa0(CTX,&api)==1);snprintf(want,sizeof want,"c1086dcc0(%x,%x,0,0) ",CTX,r32(NULL,CTX+0x10));
        CHECK(px_battle_command_10816bf0(CTX,&api)==1);cat(want,"c1086de9c(%x,%x,0,0) ",CTX+0x88,CTX,0,0);cat(want,"c1086de9c(%x,%x,1,0) ",CTX+0x428,CTX,0,0);done(want,0);++cases;}
    /* 10816ce0. */
    TRIALS{setup();const uint32_t heap=r32(NULL,CTX);CHECK(px_battle_command_10816ce0(CTX,&api)==1);snprintf(want,sizeof want,"c108001f4(18ac,%x,0,0) ",heap);
        uint32_t made=alloc_ret;if(alloc_ret){cat(want,"s1086d6f8(%x,",alloc_ret,0,0,0);cat(want,"%x,%x,%x|",CTX,CTX+0x28,CTX+0x428,0);cat(want,"%x,0) ",heap,0,0,0);made=hash(0x1086d6f8,alloc_ret);}
        e32(CTX+0x820,made);e8(CTX+0x817,1);done(want,0);++cases;}
    /* 1081701c. */
    TRIALS{setup();const uint32_t obj=r32(NULL,CTX+0x820);const uint32_t w1=r32(NULL,DATA+0xb8),w2=r32(NULL,DATA+0xbc);
        CHECK(px_battle_command_1081701c(CTX,&api)==1);snprintf(want,sizeof want,"c1086d8fc(%x,0,0,0) ",obj);e32(CTX+0x50,w1);e32(CTX+0x54,w2);done(want,0);++cases;}
    /* 10839ba4. */
    TRIALS{setup();px_battle_command_10839ba4(CTX,&api);e32(CTX+0x6b8,0);done("",0);++cases;}
    printf("battle_low_5: %lu cases, all tests passed\n",cases);
    return 0;
}
