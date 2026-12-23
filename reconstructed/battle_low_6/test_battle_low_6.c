#include "battle_low_6.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x10000, CTX=0x1000, TBL=0x3000, BTAB=0x5000, STEP=0x5200, ARGS=0x5300, STATE=0x5400, OBJ=0x6000, REC=0x7000, BATS=0x8000, OBJB=0xb000, CODES=0x5600, TABLES=0x5800 };
#define MARKER 0x12345678u
static uint8_t mem[SIZE],expect_mem[SIZE];
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void w8(void *u,uint32_t a,uint8_t v) { (void)u;CHECK(a<SIZE);mem[a]=v; }
static void w16(void *u,uint32_t a,uint16_t v) { w8(u,a,(uint8_t)v);w8(u,a+1,(uint8_t)(v>>8)); }
static void w32(void *u,uint32_t a,uint32_t v) { w16(u,a,(uint16_t)v);w16(u,a+2,(uint16_t)(v>>16)); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
static char log_[2048];static unsigned aborts;static uint32_t ok_flag;
static void notef(const char *f,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ char t[200];snprintf(t,sizeof t,f,a,b,c,d);strncat(log_,t,sizeof log_-strlen(log_)-1); }
static uint32_t hash(uint32_t t,uint32_t a) { return t^(a*0x9e3779b1u); }
static uint32_t service_value(uint32_t t,uint32_t a)
{
    switch(t){case 0x10871850:case 0x1083bdd4:case 0x10872050:case 0x10874a74:case 0x10874c04:case 0x108762f4:return ok_flag;default:return hash(t,a);}
}
static uint32_t call(void *u,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ (void)u;char x[100];snprintf(x,sizeof x,"c%x(%x,%x,%x,%x) ",t,a,b,c,d);strncat(log_,x,sizeof log_-strlen(log_)-1);return service_value(t,a); }
static uint32_t call_stack(void *u,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t s0,uint32_t s1)
{ (void)u;char x[120];snprintf(x,sizeof x,"s%x(%x,%x,%x,%x|%x,%x) ",t,a,b,c,d,s0,s1);strncat(log_,x,sizeof log_-strlen(log_)-1);return service_value(t,a); }
static uint32_t vcall(void *u,uint32_t o,uint32_t off,uint32_t a)
{ (void)u;char x[100];snprintf(x,sizeof x,"v%x(%x,%x) ",o,off,a);strncat(log_,x,sizeof log_-strlen(log_)-1);return ok_flag; }
static const struct px_battle_low_2_api base={&memory,NULL,STATE,call,call_stack,vcall};
static void trap(void *u) { (void)u;++aborts;notef("A ",0,0,0,0); }
static const struct px_battle_low_6_api api={&base,trap,BTAB,MARKER,CODES,TABLES};
static unsigned long long lcg=0x4242;
static uint32_t rnd(void) { lcg=lcg*6364136223846793005ULL+1442695040888963407ULL;return (uint32_t)(lcg>>33); }
static void setup(void)
{
    for(unsigned i=0;i<SIZE;++i)mem[i]=(uint8_t)rnd();
    w32(NULL,CTX+8,TBL);for(unsigned i=0;i<256;++i)w32(NULL,TBL+0x84+4*i,BATS+0x400*(i%8));
    w32(NULL,CTX,OBJ);w32(NULL,CTX+0x40,REC);
    log_[0]=0;aborts=0;ok_flag=rnd()%2;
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
static void cc(char *w,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ char x[100];snprintf(x,sizeof x,"c%x(%x,%x,%x,%x) ",t,a,b,c,d);strcat(w,x); }
static unsigned long cases;
#define TRIALS for(unsigned t=0;t<100;++t)
static void choose_id(uint32_t *id,int *zero_slot)
{
    const uint32_t k=rnd()%4;*zero_slot=0;
    if(k==0)*id=(rnd()%4==0)?0x18u:0x18+rnd()%0xe8;else{*id=rnd()%0x18;if(k==1){*zero_slot=1;w32(NULL,TBL+0x84+4**id,0);}}
    *id|=(rnd()%3==0)?(rnd()&0xffffff00u):0;
}
static uint32_t pick(uint32_t id,int zero,char *want,unsigned *na)
{
    want[0]=0;*na=0;
    if(id%0x100>=0x18){strcat(want,"A ");++*na;}
    if(zero){strcat(want,"A ");++*na;return 0;}
    return BATS+0x400*((id&0xff)%8);
}
int main(void)
{
    char want[2048];
    /* Battler commands. */
    for(unsigned f=0;f<12;++f)TRIALS{
        setup();uint32_t id;int zero;choose_id(&id,&zero);unsigned na;uint32_t p=pick(id,zero,want,&na);
        uint32_t a1=rnd(),a2=rnd();
        w32(NULL,ARGS,id);
        if(f==0){const uint32_t v=r16(NULL,p+0x10);const uint32_t k=rnd()%4;
            if(k==0)a1=(a1&0xffff0000u)|v;else if(k==1)a1=(a1&0xffff0000u)|((v-1)&0xffff);else if(k==2)a1=(a1&0xffff0000u)|((v+1)&0xffff);}
        if(f==4&&rnd()%3==0)a1&=0xffff0000u;
        if(f==5){const uint32_t v=a1&0xff;const uint32_t k=rnd()%4;if(k==0)w8(NULL,p+0x100,v);else if(k==1)w8(NULL,p+0x101,v);}
        w32(NULL,ARGS+4,a1);w32(NULL,ARGS+8,a2);
        if(f==6)for(unsigned i=0;i<6;++i)if(rnd()%3==0)w32(NULL,ARGS+4+4*i,0);
        memcpy(expect_mem,mem,SIZE);
        uint32_t r=0;
        switch(f){
            case 0:{r=px_battle_command_10808434(CTX,ARGS,&api);const uint32_t v=r16(NULL,p+0x10),amount=a1&0xffff;(void)v;
                /* mem was updated: recompute from the saved expectation image. */
                const uint32_t before=(uint32_t)(expect_mem[p+0x10]|expect_mem[p+0x11]<<8);
                if(before>amount)e16(p+0x10,before-amount);else{e16(p+0x10,0);cc(want,0x108003fc,(uint32_t)(expect_mem[p]|expect_mem[p+1]<<8|expect_mem[p+2]<<16|(uint32_t)expect_mem[p+3]<<24),0,0,0);}
                break;}
            case 1:r=px_battle_command_108084b8(CTX,ARGS,&api);cc(want,0x1082ad20,p,a1&0xff,a2&0xff,0);break;
            case 2:r=px_battle_command_108099d8(CTX,ARGS,&api);for(unsigned i=0;i<7;++i)e8(p+0x104+i,6);break;
            case 3:r=px_battle_command_10809a4c(CTX,ARGS,&api);cc(want,0x10871250,p,a1&0xff,a2&0xffff,0);break;
            case 4:r=px_battle_command_10809abc(CTX,ARGS,&api);e16(p+0x150,(a1&0xffff)?(a1&0xffff):1);break;
            case 5:{const uint32_t v=a1&0xff;r=px_battle_command_1080b088(CTX,ARGS,&api);if(expect_mem[p+0x100]!=v&&expect_mem[p+0x101]!=v)e8(p+0x102,v);break;}
            case 6:{r=px_battle_command_1080b1b4(CTX,ARGS,&api);for(unsigned i=0;i<6;++i){const uint32_t w=(uint32_t)(expect_mem[ARGS+4+4*i]|expect_mem[ARGS+5+4*i]<<8|expect_mem[ARGS+6+4*i]<<16|(uint32_t)expect_mem[ARGS+7+4*i]<<24);
                if(w)cc(want,0x108706e4,p,expect_mem[BTAB+i],w&0xff,0);}break;}
            case 7:r=px_battle_command_1080c2ec(CTX,ARGS,&api);e16(p+0x14,a1);e16(p+0x12,0);break;
            case 8:case 9:case 10:{const uint32_t off=f==8?0x169:f==9?0x16c:0x166,v=a1&0xff,address=p+off+(v>>3);
                r=f==8?px_battle_command_1080c49c(CTX,ARGS,&api):f==9?px_battle_command_1080c51c(CTX,ARGS,&api):px_battle_command_1080c598(CTX,ARGS,&api);
                e8(address,expect_mem[address]|(1u<<(v&7)));break;}
            default:r=px_battle_command_1080cabc(CTX,ARGS,&api);
                for(uint32_t i=1;i<6;++i){e32(p+0x1c+4*i,0);e8(p+0xb4+i,0);if(i==2){e32(p+0x40,0);e8(p+0xbd,0);}}break;}
        CHECK(r==1);done(want,na);++cases;}
    /* 1080cba8. */
    TRIALS{setup();const uint32_t code=t<12?0x9+t%4:rnd()%3==0?(rnd()%2?0xb+rnd()%6:0x80+rnd()%0x80):rnd()%0xb;const uint32_t full=code|(rnd()%2?(rnd()&0xffffff00u):0);w32(NULL,ARGS,full);
        if(code<0xb){const uint32_t rec=REC+4*code;if(rnd()%3==0)w32(NULL,rec+0x274,0);if(rnd()%3==0)w32(NULL,rec+0xc,0);}
        memcpy(expect_mem,mem,SIZE);
        const uint32_t pre274=r32(NULL,REC+4*code+0x274),pre_c=r32(NULL,REC+4*code+0xc);
        const uint32_t r=px_battle_command_1080cba8(CTX,ARGS,&api);want[0]=0;unsigned na=0;
        if(code>=0xb){strcat(want,"A A ");na=2;}
        else{
            if(pre274){const uint32_t w=pre_c;
                if(w)cc(want,0x1084d1c8,w,0,0,0);
                cc(want,0x1086fd30,REC,code,0,0);}}
        if(code<0xb){const uint32_t rec=REC+4*code;if(pre274&&pre_c)e32(rec+0xc,0);}
        CHECK(r==1);done(want,na);++cases;}
    /* Stepped commands: 10806ae4, 10806b78, 1080703c, 10809814, 108070b0, 108083c0, 10808634, 1080890c, 1080979c, 10808f84. */
    for(unsigned f=0;f<10;++f)TRIALS{
        setup();static const uint32_t steps[5]={0,1,2,0xffffffffu,7};const uint32_t n=steps[rnd()%5];
        w32(NULL,STEP,n);w32(NULL,ARGS,rnd());w32(NULL,ARGS+4,rnd());w32(NULL,ARGS+8,rnd());
        w32(NULL,CTX+0xc8,(f==9&&rnd()%4==0)?0u:rnd());
        const uint32_t k=rnd()%3;w32(NULL,CTX+0x30,k==0?MARKER:rnd());w32(NULL,CTX+0x34,rnd()%2?0u:rnd());
        memcpy(expect_mem,mem,SIZE);
        const uint32_t obj=r32(NULL,CTX+0xc8),a0=r32(NULL,ARGS),a1=r32(NULL,ARGS+4),a2=r32(NULL,ARGS+8);
        const int marked=r32(NULL,CTX+0x30)==MARKER&&r32(NULL,CTX+0x34)==0;
        const uint32_t x=hash(0x10873164,OBJ);
        uint32_t r=0,ret=0;want[0]=0;
        /* "x" call text of the shared lookup service. */
        char xs[100];snprintf(xs,sizeof xs,"c10873164(%x,%x,%x,0) ",OBJ,TBL,a0&0xff);
        switch(f){
            case 0:case 1:{r=f==0?px_battle_command_10806ae4(CTX,STEP,ARGS,&api):px_battle_command_10806b78(CTX,STEP,ARGS,&api);
                if(marked)ret=1;else if(n==0){cc(want,f==0?0x10872438:0x108723b8,obj,a0&0xffff,0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x10874c04,obj,0,0,0);ret=ok_flag;}
                break;}
            case 2:case 3:{r=f==2?px_battle_command_1080703c(CTX,STEP,ARGS,&api):px_battle_command_10809814(CTX,STEP,ARGS,&api);
                if(n==0){strcat(want,xs);cc(want,0x10872188,obj,x,0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x10872050,obj,0,0,0);ret=ok_flag;}
                break;}
            case 4:r=px_battle_command_108070b0(CTX,STEP,ARGS,&api);
                if(n==0){if(marked)ret=1;else{cc(want,0x1083b3cc,obj,a0&0xff,a1&0xffff,0);e32(STEP,1);}}
                else if(n==1){cc(want,0x10874c04,obj,0,0,0);ret=ok_flag;}
                break;
            case 5:r=px_battle_command_108083c0(CTX,STEP,ARGS,&api);
                if(n==0){strcat(want,xs);cc(want,0x1083c518,obj,x,0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x1083bdd4,obj,0,0,0);ret=ok_flag;}
                break;
            case 6:r=px_battle_command_10808634(CTX,STEP,ARGS,&api);strcat(want,xs);
                if(n==0){cc(want,0x108718d0,obj,x,0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x10871850,obj,x,0,0);ret=ok_flag;}
                break;
            case 7:r=px_battle_command_1080890c(CTX,STEP,ARGS,&api);
                if(n==0){strcat(want,xs);cc(want,0x10874a94,obj,a2&0xffff,x,a1&0xff);e32(STEP,1);}
                else if(n==1){cc(want,0x10874a74,obj,0,0,0);ret=ok_flag;}
                break;
            case 8:r=px_battle_command_1080979c(CTX,STEP,ARGS,&api);
                if(n==0){strcat(want,xs);cc(want,0x10872954,OBJ,x,0,0);cc(want,0x10843538,obj,a1&0xff,hash(0x10872954,OBJ),0);e32(STEP,1);}
                else if(n==1)ret=1;
                break;
            default:r=px_battle_command_10808f84(CTX,STEP,&api);
                if(obj==0)ret=1;
                else if(n==0){cc(want,0x10876308,obj,2,0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x108762f4,obj,0,0,0);ret=ok_flag;}
                break;}
        CHECK(r==ret);done(want,0);++cases;}
    /* 1081cb44: two battlers by index. */
    TRIALS{setup();uint32_t i1=rnd()%0x100,i2=rnd()%0x100;if(rnd()%2){i1%=0x18;i2%=0x18;}if(rnd()%3==0)i2=i1;
        if(t%8==0)i1=0x17+t%3;
        if(t%8==4)i2=0x17+t%3;
        if(rnd()%3==0)w32(NULL,TBL+0x84+4*(i1%0x100),0);
        if(rnd()%3==0)w32(NULL,TBL+0x84+4*(i2%0x100),0);
        const uint32_t value=rnd(),extra=rnd();memcpy(expect_mem,mem,SIZE);want[0]=0;unsigned na=0;
        if(i1>=0x18){strcat(want,"A ");++na;}const uint32_t p1=r32(NULL,TBL+0x84+4*i1);if(p1==0){strcat(want,"A ");++na;}
        if(i2>=0x18){strcat(want,"A ");++na;}const uint32_t p2=r32(NULL,TBL+0x84+4*i2);if(p2==0){strcat(want,"A ");++na;}
        px_battle_service_1081cb44(CTX,i1,i2,value,extra,&api);
        {char x[120];snprintf(x,sizeof x,"s1081edc4(%x,%x,%x,%x|%x,0) ",CTX,p1,p2,value,extra);strcat(want,x);}
        done(want,na);++cases;}
    /* 1083b030. */
    TRIALS{setup();static const uint32_t steps[7]={0,1,2,3,5,7,0x10};const uint32_t step=steps[rnd()%7];
        const uint32_t k=rnd()%3;w32(NULL,STATE+0x6c,k==0?0x194au:k==1?0xfb3u:rnd());memcpy(expect_mem,mem,SIZE);
        const uint32_t word=r32(NULL,TABLES+4*step)&0xffff,code=r32(NULL,CODES+4*step)&0xff;
        px_battle_state_1083b030(OBJB,step,&api);want[0]=0;
        {char x[100];snprintf(x,sizeof x,"v%x(bc,0) ",OBJB);strcat(want,x);}
        if(!ok_flag){e32(STATE+0x6c,0xfb3);cc(want,0x1086fd18,OBJB+0x6ca,0xff,0,0);e8(OBJB+0x25d,0);e8(OBJB+0x6c8,0);e8(OBJB+0x6c9,0);e8(OBJB+0x6ca,0);
            e32(OBJB+0x6e0,word);e32(OBJB+0x6b8,0);cc(want,0x10859464,OBJB,word,0,0);}
        else{e32(STATE+0x6c,0x194a);if(step==0)e32(OBJB+0x6b8,200);else{cc(want,0x108574e8,OBJB,0,0,0);cc(want,0x1083c68c,OBJB,code,0,0);e32(OBJB+0x6b8,100);}}
        done(want,0);++cases;}
    printf("battle_low_6: %lu cases, all tests passed\n",cases);
    return 0;
}
