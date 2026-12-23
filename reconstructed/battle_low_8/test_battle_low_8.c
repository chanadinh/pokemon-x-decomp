#include "battle_low_8.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x10000, CTX=0x1000, TBL=0x3000, STEP=0x5200, ARGS=0x5300, FLAGS=0x5600, TEXT=0x5800, TABLE=0x5a00,
       OBJ=0x6000, OBJ2=0x6400, OBJC=0x7000, SCR=0x7400, BASE=0x7c00, BATS=0x8000, BUF=0xb000, PTRS=0xc000 };
#define MARKER 0x12345678u
static uint8_t mem[SIZE],expect_mem[SIZE];
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void w8(void *u,uint32_t a,uint8_t v) { (void)u;CHECK(a<SIZE);mem[a]=v; }
static void w16(void *u,uint32_t a,uint16_t v) { w8(u,a,(uint8_t)v);w8(u,a+1,(uint8_t)(v>>8)); }
static void w32(void *u,uint32_t a,uint32_t v) { w16(u,a,(uint16_t)v);w16(u,a+2,(uint16_t)(v>>16)); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
static char log_[8192];static unsigned aborts;static uint32_t ok_flag,ok_flag2;static unsigned use_override;static uint32_t roll_value;
static void notef(const char *f,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ char t[200];snprintf(t,sizeof t,f,a,b,c,d);strncat(log_,t,sizeof log_-strlen(log_)-1); }
static uint32_t hash(uint32_t t,uint32_t a,uint32_t b,uint32_t c) { return (t^(a*0x9e3779b1u))*0x85ebca6bu^(b*0xc2b2ae35u)^(c*0x27d4eb2fu); }
/* The answer of a service, a pure function of its target and arguments, the 'ok_flag' of the trial and the trial's overrides. */
static uint32_t service_value(uint32_t t,uint32_t a,uint32_t b,uint32_t c)
{
    switch(t){
        case 0x10839bb0:case 0x10871e3c:case 0x10871a28:case 0x108399ec:case 0x10874c04:case 0x10874c7c:case 0x10842074:
        case 0x108724b8:case 0x1083e628:case 0x10844d48:case 0x1087198c:case 0x1086fe6c:
        case 0x10807138:case 0x10871590:case 0x108749bc:case 0x1083c424:case 0x1083b17c:
            return ok_flag?(hash(t,a,b,c)|1):0;
        case 0x10871440:case 0x108717dc:case 0x1087168c:   /* independent of the other answers of a trial */
            return ok_flag2?(hash(t,a,b,c)|1):0;
        case 0x10873164:
            if(use_override==1)return 0xa;
            if(use_override==2)return (c&1)?0xa:hash(t,a,b,c);
            return hash(t,a,b,c);
        case 0x10871b10:return hash(t,a,b,c)%8;
        case 0x108707d4:return PTRS+0x100*(hash(t,a,b,c)%8);
        case 0x108003dc:return roll_value;
        default:return hash(t,a,b,c);}
}
static uint32_t call(void *u,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ (void)u;char x[100];snprintf(x,sizeof x,"c%x(%x,%x,%x,%x) ",t,a,b,c,d);strncat(log_,x,sizeof log_-strlen(log_)-1);return service_value(t,a,b,c); }
static uint32_t call_stack(void *u,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t s0,uint32_t s1)
{ (void)u;char x[120];snprintf(x,sizeof x,"s%x(%x,%x,%x,%x|%x,%x) ",t,a,b,c,d,s0,s1);strncat(log_,x,sizeof log_-strlen(log_)-1);return service_value(t,a,b,c); }
static uint32_t vcall(void *u,uint32_t o,uint32_t off,uint32_t a)
{ (void)u;char x[100];snprintf(x,sizeof x,"v%x(%x,%x) ",o,off,a);strncat(log_,x,sizeof log_-strlen(log_)-1);return ok_flag; }
static uint32_t call_record(void *u,uint32_t t,uint32_t a,uint32_t b,const uint8_t *bytes,uint32_t n)
{ (void)u;char x[120];snprintf(x,sizeof x,"r%x(%x,%x|",t,a,b);strncat(log_,x,sizeof log_-strlen(log_)-1);
  for(uint32_t i=0;i<n;++i){snprintf(x,sizeof x,"%02x",bytes[i]);strncat(log_,x,sizeof log_-strlen(log_)-1);}
  snprintf(x,sizeof x,",%u) ",n);strncat(log_,x,sizeof log_-strlen(log_)-1);return service_value(t,a,b,0); }
static uint32_t out_count(uint32_t a) { return hash(0x10874810,a,0,0)%14; }
static uint32_t out_pointer(uint32_t a) { return PTRS+hash(0x10874811,a,0,0)%0x100; }
static uint32_t call_out(void *u,uint32_t t,uint32_t a,uint32_t *out)
{ (void)u;char x[100];snprintf(x,sizeof x,"o%x(%x) ",t,a);strncat(log_,x,sizeof log_-strlen(log_)-1);*out=out_pointer(a);return out_count(a); }
static const struct px_battle_low_2_api base={&memory,NULL,0x5400,call,call_stack,vcall};
static void trap(void *u) { (void)u;++aborts;notef("A ",0,0,0,0); }
static const struct px_battle_low_8_api api={&base,trap,MARKER,FLAGS,TEXT,TABLE,call_record,call_out};
static unsigned long long lcg=0x4242;
static uint32_t rnd(void) { lcg=lcg*6364136223846793005ULL+1442695040888963407ULL;return (uint32_t)(lcg>>33); }
static void setup(void)
{
    for(unsigned i=0;i<SIZE;++i)mem[i]=(uint8_t)rnd();
    w32(NULL,CTX+8,TBL);for(unsigned i=0;i<256;++i)w32(NULL,TBL+0x84+4*i,BATS+0x400*(i%8));
    w32(NULL,CTX,OBJ);w32(NULL,CTX+0x40,OBJC);w32(NULL,CTX+0xc8,rnd()|0x100);
    w32(NULL,CTX+0x1c,SCR);w32(NULL,SCR,BASE);w32(NULL,CTX+0x18,BUF);w32(NULL,OBJ+0x10,OBJ2);
    log_[0]=0;aborts=0;ok_flag=rnd()%2;ok_flag2=rnd()%2;use_override=0;roll_value=0;
    memcpy(expect_mem,mem,SIZE);
}
static uint32_t X8(uint32_t a) { return expect_mem[a]; }
static uint32_t X16(uint32_t a) { return (uint32_t)(expect_mem[a]|expect_mem[a+1]<<8); }
static uint32_t X32(uint32_t a) { return X16(a)|X16(a+2)<<16; }
static void e8(uint32_t a,uint32_t v) { expect_mem[a]=(uint8_t)v; }
static void e16(uint32_t a,uint32_t v) { e8(a,v);e8(a+1,v>>8); }
static void e32(uint32_t a,uint32_t v) { e16(a,v);e16(a+2,v>>16); }
static unsigned cur_f;
static void done(const char *want,unsigned want_aborts)
{
    if(strcmp(log_,want)){fprintf(stderr,"f=%u\ngot  %s\nwant %s\n",cur_f,log_,want);CHECK(0);}
    if(memcmp(mem,expect_mem,SIZE)){for(unsigned i=0;i<SIZE;++i)if(mem[i]!=expect_mem[i]){fprintf(stderr,"f=%u byte %x = %x want %x\n",cur_f,i,mem[i],expect_mem[i]);break;}CHECK(0);}
    CHECK(aborts==want_aborts);
}
static void cc(char *w,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ char x[100];snprintf(x,sizeof x,"c%x(%x,%x,%x,%x) ",t,a,b,c,d);strcat(w,x); }
static uint32_t sv(uint32_t t,uint32_t a,uint32_t b,uint32_t c) { return service_value(t,a,b,c); }
static unsigned long cases;
#define TRIALS(n) for(unsigned t=0;t<(n);++t)
/* An id word: the battler index in the low byte (below and above 0x18, and an empty table slot), random high bits. */
static uint32_t choose_id(void)
{
    const uint32_t k=rnd()%4;uint32_t id;
    if(k==0)id=(rnd()%4==0)?0x18u:0x18+rnd()%0xe8;else{id=rnd()%0x18;if(k==1)w32(NULL,TBL+0x84+4*id,0);}
    return id|((rnd()%3==0)?(rnd()&0xffffff00u):0);
}
/* The battler an id names and the traps the original takes on the way (read from the memory image). */
static uint32_t pick(uint32_t id,char *want,unsigned *na)
{
    const uint32_t i=id&0xff;
    if(i>=0x18){strcat(want,"A ");++*na;}
    const uint32_t v=r32(NULL,TBL+0x84+4*i);
    if(v==0){strcat(want,"A ");++*na;}
    return v;
}
static uint32_t byte_pick(void)
{
    static const uint32_t v[]={0,1,2,3,4,5,6,7,8,0x7f,0x80,0xff};
    return rnd()%2?v[rnd()%12]:rnd()&0xff;
}
/* The message builder calls. */
static void msg(char *w,uint32_t number,unsigned count,uint32_t w0,uint32_t w1)
{
    const uint32_t obj=X32(CTX+0xc8);
    cc(w,0x10874010,CTX+0x1f8,1,number,0);
    if(count>0)cc(w,0x10873fd8,CTX+0x1f8,w0,0,0);
    if(count>1)cc(w,0x10873fd8,CTX+0x1f8,w1,0,0);
    cc(w,0x1087405c,obj,CTX+0x1f8,0,0);
}
static uint32_t marker_state(void)
{
    const uint32_t k=rnd()%4;w32(NULL,CTX+0x30,k<2?MARKER:rnd());w32(NULL,CTX+0x34,(k==0||k==2)?0u:(rnd()|1));
    return k==0;
}
static int is_marked(void) { return X32(CTX+0x30)==MARKER&&X32(CTX+0x34)==0; }
int main(void)
{
    char want[8192];
    /* Battler commands: 0 10807878, 1 10807930, 2 10808b0c, 3 108098e4, 4 10809b2c, 5 1080ffc4, 6 10808994. */
    for(unsigned f=0;f<7;++f)TRIALS(200){
        cur_f=f;setup();unsigned na=0;want[0]=0;
        uint32_t id=choose_id();
        uint32_t a[9];for(unsigned i=1;i<9;++i)a[i]=rnd();
        const uint32_t p0=r32(NULL,TBL+0x84+4*(id&0xff));
        if(f==0){const uint32_t idx=rnd()%4==0?rnd()&0xff:rnd()%6;a[1]=(a[1]&~0xffu)|idx;a[2]=(a[2]&~0xffu)|byte_pick();
            const uint32_t e=p0+0x116+14*idx,e8v=r8(NULL,e+8),amt=a[2]&0xff,k=rnd()%4;
            if(k==0)w8(NULL,e+9,(e8v+amt)&0xff);else if(k==1)w8(NULL,e+9,(e8v+amt-1)&0xff);else if(k==2)w8(NULL,e+9,(e8v+amt+1)&0xff);
            if(rnd()%2)w8(NULL,e+0xc,0);}
        if(f==1||f==2){static const uint32_t stages[]={0x80,0xf3,0xf4,0xff,0,1,5,6,7,10,11,12,13,0x7f};
            const uint32_t number=rnd()%10==0?rnd()&0xff:rnd()%9;a[1]=(a[1]&~0xffu)|number;a[2]=(a[2]&~0xffu)|byte_pick();
            if(p0!=0&&rnd()%4)w8(NULL,p0+0x103+number,stages[rnd()%14]);}
        if(f==3){const uint32_t k=rnd()%3;if(k==0)a[1]=0x1f;else if(k==1)a[1]=0x1f|(rnd()|0x100);else a[1]=choose_id();
            if(rnd()%3==0)a[2]=0;
            if(rnd()%2)w32(NULL,TBL+0x84+4*(a[1]&0xff),(rnd()<<16)^rnd());
            if(rnd()%2)w32(NULL,TBL+0x84+4*(id&0xff),(rnd()<<16)^rnd());}
        if(f==4){if(rnd()%3==0)w16(NULL,p0+0x158,rnd()%2?9998:9999+rnd()%2);{static const uint32_t cur[]={0x7e,0x7f,0x80,0x81,0x82,0xfe,0xff};const uint32_t k=rnd()%3;if(k==0)w8(NULL,p0+0x205,rnd()%5);else if(k==1)w8(NULL,p0+0x205,cur[rnd()%7]);}
            if(rnd()%3==0)w8(NULL,p0+0x20c,0x1f);}
        if(f==5){const uint32_t field=rnd()%5==0?0x1f:rnd()%6==0?0x1e:rnd()%0x40;const uint32_t wanted=rnd()%4==0?(field|0x80):field;a[1]=(a[1]&~0xffu)|wanted;
            for(int k=-1;k<=0x26;++k){const uint32_t t=rnd()%8;uint32_t v=0;
                if(t==0)v=rnd()&~7u;else if(t<3)v=rnd()%2?(field<<3)|3:(field<<9)|4;else if(t==3)v=(field<<3)|3|(rnd()&~0x1ffu);
                else if(t==4)v=(field<<9)|4|(rnd()&0x1f8);else v=rnd();
                w32(NULL,p0+0x1c+4*(uint32_t)k,v);}}
        uint32_t side=0,first=0,second=0;
        if(f==6){static const uint32_t big[]={0x7f,0x80,0x81,0x84,0xff};side=rnd()%5==0?(rnd()%2?rnd()%10:big[rnd()%5]):rnd()%4;first=rnd()%6;second=rnd()%3==0?first:rnd()%6;
            w32(NULL,CTX+0x120,side|(rnd()&0xffffff00u));w32(NULL,CTX+0x124,first|(rnd()&0xffffff00u));w32(NULL,CTX+0x128,second|(rnd()&0xffffff00u));
            const uint32_t part=TBL+28*side+4;for(unsigned i=0;i<6;++i)w32(NULL,part+4*i,BATS+0x400*(rnd()%8));
            w8(NULL,part+0x18,rnd()%7);
            static const uint32_t nums[]={0,1,9998,9999,10000,0xffff,0xfffe};a[3]=rnd()%2?nums[rnd()%7]:rnd();
            if(rnd()%2)a[3]|=rnd()&0xffff0000u;}
        w32(NULL,ARGS,id);for(unsigned i=1;i<9;++i)w32(NULL,ARGS+4*i,a[i]);
        memcpy(expect_mem,mem,SIZE);
        uint32_t r=0;
        const uint32_t obj0=X32(CTX);
        switch(f){
            case 0:{const uint32_t p=pick(id,want,&na);r=px_battle_command_10807878(CTX,ARGS,&api);const uint32_t idx=a[1]&0xff;
                if(idx>=4){strcat(want,"A ");++na;}
                const uint32_t e=p+0x116+14*idx,limit=X8(e+9);const uint32_t v=(X8(e+8)+(a[2]&0xff))&0xff;e8(e+8,v);if(v>limit)e8(e+8,limit);
                if(X8(e+0xc)!=0)e8(e+2,X8(e+8));
                break;}
            case 1:case 2:{const uint32_t p=pick(id,want,&na);r=f==1?px_battle_command_10807930(CTX,ARGS,&api):px_battle_command_10808b0c(CTX,ARGS,&api);
                const uint32_t number=a[1]&0xff,delta=a[2]&0xff;
                if(number==0||number>=8){strcat(want,"A ");++na;break;}
                const uint32_t q=p+0x103+number;const int s=(int8_t)X8(q);
                if(f==1){if(s<12){int d=(int)delta;if(s+d>12)d=12-s;e8(q,(uint32_t)(s+d));}}
                else{if(s>0){int d=(int)delta;if(s-d<0)d=s;e8(q,(uint32_t)(s-d));}}
                break;}
            case 3:{const uint32_t p=pick(id,want,&na);r=px_battle_command_108098e4(CTX,ARGS,&api);char x[160];
                if(a[1]!=0x1f&&a[2]!=0){const uint32_t p2=pick(a[1],want,&na);
                    snprintf(x,sizeof x,"r108c76b0(%x,%x|%02x%02x%02x%02x%02x%02x,6) ",obj0,p,p2&0xff,(p2>>8)&0xff,(p2>>16)&0xff,p2>>24,a[2]&0xff,(a[2]>>8)&0xff);}
                else snprintf(x,sizeof x,"r108c76b0(%x,%x|,0) ",obj0,p);
                strcat(want,x);break;}
            case 4:{const uint32_t p=pick(id,want,&na);r=px_battle_command_10809b2c(CTX,ARGS,&api);
                e16(p+0x166,0);e8(p+0x168,0);if(X16(p+0x158)<9999)e16(p+0x158,X16(p+0x158)+1);
                uint32_t c=(X8(p+0x205)+1)&0xff;e8(p+0x205,c);if(c>=3)e8(p+0x205,0);
                e8(p+0x202+X8(p+0x205),0);
                if(X8(p+0x20c)!=0x1f){e8(p+0x20c,0x1f);e16(p+0x20a,0);}
                break;}
            case 5:{const uint32_t p=pick(id,want,&na);r=px_battle_command_1080ffc4(CTX,ARGS,&api);const uint32_t wanted=a[1]&0xff;
                if(wanted==0x1f)break;
                for(unsigned k=0;k<0x26;++k){const uint32_t v=X32(p+0x1c+4*k);if((v&7)==0)continue;uint32_t field;
                    if((v&7)==3)field=(v>>3)&0x3f;else if((v&7)==4)field=(v>>9)&0x3f;else field=0x1f;
                    if(field==wanted){e32(p+0x1c+4*k,0);if(k==2){e32(p+0x40,0);e8(p+0xbd,0);}}}
                break;}
            default:{r=px_battle_command_10808994(CTX,ARGS,&api);
                const uint32_t part=TBL+28*(side)+4;
                if(side>=4){strcat(want,"A ");++na;}
                if(first!=second){if(!(X8(part+0x18)>first)){strcat(want,"A ");++na;}if(!(X8(part+0x18)>second)){strcat(want,"A ");++na;}
                    const uint32_t x=X32(part+4*first),y=X32(part+4*second);e32(part+4*first,y);e32(part+4*second,x);}
                const uint32_t number=a[3]&0xffff;
                const uint32_t pk=X8(part+0x18)>first?X32(part+4*first):0;
                if(!(number<9999)){strcat(want,"A ");++na;}
                e16(pk+0x15a,number);e16(pk+0x158,0);e8(pk+0x1b,X8(pk+0x1b)|0x80);cc(want,0x10800414,pk+0x172,0x90,0,0);
                e16(pk+0x202,0);e8(pk+0x204,0);e8(pk+0x205,0);e8(pk+0x206,0);cc(want,0x1082a8bc,pk,0,0,0);
                break;}
        }
        CHECK(r==1);done(want,na);++cases;}
    /* 10807930 and 10808b0c: every stage against every delta and number, with a battler. */
    {static const uint32_t stages[]={0x80,0x81,0xf3,0xf4,0xf5,0xff,0,1,2,5,6,7,10,11,12,13,0x7e,0x7f};
     static const uint32_t deltas[]={0,1,2,5,6,7,11,12,13,14,24,25,26,0x7f,0x80,0xff};
     for(unsigned g=0;g<2;++g)for(unsigned si=0;si<18;++si)for(unsigned di=0;di<16;++di)for(uint32_t number=0;number<10;++number){
        cur_f=20+g;setup();const uint32_t id=rnd()%0x18;const uint32_t p=BATS+0x400*(id%8);
        w32(NULL,ARGS,id);w32(NULL,ARGS+4,number);w32(NULL,ARGS+8,deltas[di]);if(number>=1&&number<8)w8(NULL,p+0x103+number,stages[si]);
        memcpy(expect_mem,mem,SIZE);want[0]=0;unsigned na=0;
        const uint32_t r=g==0?px_battle_command_10807930(CTX,ARGS,&api):px_battle_command_10808b0c(CTX,ARGS,&api);
        if(number==0||number>=8){strcat(want,"A ");++na;}
        else{const uint32_t q=p+0x103+number;const int s=(int8_t)X8(q);const int d0=(int)deltas[di];
            if(g==0){if(s<12){int d=d0;if(s+d>12)d=12-s;e8(q,(uint32_t)(s+d));}}else{if(s>0){int d=d0;if(s-d<0)d=s;e8(q,(uint32_t)(s-d));}}}
        CHECK(r==1);done(want,na);++cases;}}
    /* Commands on ctx alone: 0 10807e78, 1 1080bb98, 2 1080eb3c. */
    for(unsigned f=0;f<2;++f)TRIALS(300){
        cur_f=30+f;setup();unsigned na=0;want[0]=0;uint32_t r=0;
        if(f==0){w32(NULL,CTX+0xc8,rnd()%3==0?0:rnd()|1);w8(NULL,CTX+0x90,rnd()&0xff);
            const uint32_t cursor=SCR+8+4*(r8(NULL,CTX+0x90));const uint32_t pos=rnd()%0x200;w32(NULL,cursor,pos);
            static const uint32_t bytes[]={0x20,0xa0,0x2f,0xaf,0x00,0x10,0x30,0x40,0x70,0xf0,0x80,0x22,0xa2,0x5f};
            w8(NULL,BASE+pos,rnd()%4?bytes[rnd()%14]:rnd()&0xff);w8(NULL,CTX+0x22,rnd()&0xff);}
        else{w32(NULL,CTX+0xc4,rnd()%3==0?0:rnd()|1);
            static const uint32_t fills[]={0,1,0xbf0,0xbf4,0xbfe,0xbff,0xc00,0xc01,0xc0c,0xc0d,0xc10,0xffff,0xfe,0xff,0x100,0x1ff,0x2fe};
            w16(NULL,BUF,rnd()%3?fills[rnd()%17]:rnd()&0xffff);w8(NULL,BUF+2,rnd()%3==0?rnd()&0xff:0);
            if(rnd()%5==0)w32(NULL,CTX+0x18,0);}
        memcpy(expect_mem,mem,SIZE);
        const uint32_t obj=X32(CTX+0xc8);
        if(f==0){r=px_battle_command_10807e78(CTX,&api);
            uint32_t ret=1;if(obj!=0){cc(want,0x10807138,CTX,0,0,0);ret=sv(0x10807138,CTX,0,0);}
            if(!(obj!=0&&ret==0)){const uint32_t cursor=X32(CTX+0x1c)+X8(CTX+0x90)*4+8;const uint32_t pos=X32(cursor);const uint32_t b=X8(X32(X32(CTX+0x1c))+pos);
                if(((b>>4)&7)==2){e32(cursor,pos+1);if(obj!=0&&(b>>7)!=0)e8(CTX+0x22,X8(CTX+0x22)|8);}}
            CHECK(r==ret);}
        else{r=px_battle_command_1080bb98(CTX,&api);const uint32_t target=X32(CTX+0x54);char x[100];
            snprintf(x,sizeof x,"o10874810(%x) ",target);strcat(want,x);
            const uint32_t count=out_count(target),ptr=out_pointer(target),buf=X32(CTX+0x18);
            if(buf!=0&&X8(buf+2)==0){const uint32_t fill=X16(buf),total=fill+(count-1);
                if(total>0xc00)e8(buf+2,1);else{cc(want,0x1080042c,buf+4+fill,ptr+1,count-1,0);e16(buf,total);}}
            if(X32(CTX+0xc4)!=0){cc(want,0x10811714,X32(CTX+0xc4),ptr,count,0);e8(CTX+0x97,X8(ptr));}
            CHECK(r==1);}
        done(want,na);++cases;}
    /* 1080eb3c: every state against every roll. */
    {static const uint32_t states[]={0,1,2,3,4,0x80,0xff};
     for(unsigned si=0;si<7;++si)for(uint32_t roll=0;roll<=100;++roll){
        cur_f=40;setup();w8(NULL,CTX+0xcc,states[si]);roll_value=roll;memcpy(expect_mem,mem,SIZE);want[0]=0;
        const uint32_t r=px_battle_command_1080eb3c(CTX,&api);
        cc(want,0x108003dc,CTX+0x58,100,0,0);
        uint32_t v=states[si];
        if(v==0){if(roll<30)v=2;else if(roll<60)v=1;}
        else if(v==1)v=roll<40?2:0;else if(v==2)v=roll<40?1:0;else v=roll<50?1:2;
        e8(CTX+0xcc,v);e32(CTX+0xa8,CTX+0xcc);e32(CTX+0xac,1);
        CHECK(r==1);done(want,0);++cases;}}
    /* Stepped commands: 0 10806f70, 1 10807a4c, 2 10807f20, 3 10808054, 4 10808300, 5 10808708, 6 10808810, 7 10808fec,
     * 8 1080c8a0, 9 1080c9ac, 10 1080d3d0, 11 1080d594, 12 1080ed7c, 13 1080fdb0, 14 1080ff24, 15 10810384. */
    for(unsigned f=0;f<16;++f)TRIALS(300){
        cur_f=100+f;setup();static const uint32_t steps[12]={0,0,0,1,1,2,3,4,5,0xffffffffu,7,2};const uint32_t n=steps[rnd()%12];
        unsigned na=0;want[0]=0;uint32_t a0=choose_id(),a1=rnd(),a2=rnd();
        marker_state();
        if(rnd()%2)use_override=1+rnd()%2;
        w8(NULL,OBJ+0x81c,rnd()%2?rnd()&0xff:4);w8(NULL,CTX+0x90,rnd()&0xff);w8(NULL,OBJ+0x815,rnd()&0xff);
        if(f==2){static const uint32_t sides[]={0,1,2,3,4,4,5,0xff};const uint32_t side=rnd()%3==0?sides[rnd()%8]:rnd()%4;a0=side|(rnd()%3==0?rnd()&0xffffff00u:0);
            a1=rnd()%2?rnd()&0xff:rnd();a2=rnd()%2?rnd()&0xff:rnd();
            w8(NULL,TBL+28*side+0x1c,rnd()%8);}
        if(f==3)a1=choose_id();
        if(f==5)w32(NULL,OBJ2+0xa8,rnd()%2?rnd()|0x200:rnd()&~0x200u);
        if(f==6)a1=rnd()%3?rnd():0;
        if(f==8){a1=rnd()%4?rnd():rnd()&0xffff;}
        if(f==11){static const uint32_t nums[]={0x80,0x81,0x82,0x83,0x84,0x85,0xff,0x100};a0=(a0&~0xffu)|(rnd()%2?1+rnd()%4:rnd()%2?nums[rnd()%8]&0xff:rnd()&0xff);}
        if(f==12){a0=(a0&~0xffu)|(rnd()%2?rnd()%7:rnd()&0xff);}
        if(f==13)a1=rnd()%2?rnd()%4:rnd();
        if(f==14)a1=rnd()%3?rnd():0;
        if(f==15){w8(NULL,OBJ2+0xb0,rnd()%2?0:rnd()&0xff);}
        w32(NULL,STEP,n);w32(NULL,ARGS,a0);w32(NULL,ARGS+4,a1);w32(NULL,ARGS+8,a2);
        memcpy(expect_mem,mem,SIZE);
        const uint32_t obj=X32(CTX+0xc8),server=X32(CTX);
        const uint32_t id0=a0&0xff;
        uint32_t r=0,ret=0;
        switch(f){
            case 0:{r=px_battle_command_10806f70(CTX,STEP,ARGS,&api);
                if(n==0){const uint32_t code=sv(0x10873164,server,TBL,id0);cc(want,0x10873164,server,TBL,id0,0);cc(want,0x1083b268,obj,code,0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x10839bb0,obj,0,0,0);if(sv(0x10839bb0,obj,0,0)!=0){const uint32_t p=pick(a0,want,&na);cc(want,0x108721b4,p,0,0,0);ret=1;}}
                break;}
            case 1:{r=px_battle_command_10807a4c(CTX,STEP,ARGS,&api);
                const uint32_t code=sv(0x10873164,server,TBL,id0);cc(want,0x10873164,server,TBL,id0,0);
                if(n==0){if(is_marked())ret=1;else{cc(want,0x10871ed8,obj,code,1,0);e32(STEP,1);}}
                else if(n==1){cc(want,0x10871e3c,obj,code,0,0);if(sv(0x10871e3c,obj,code,0)!=0){
                    if(id0<0x18)e8(FLAGS+id0,1);else{strcat(want,"A ");++na;}e32(STEP,2);}}
                else ret=1;
                break;}
            case 2:{r=px_battle_command_10807f20(CTX,STEP,ARGS,&api);
                if(n==0){const uint32_t side=a0&0xff,fi=a1&0xff,se=a2&0xff;
                    const uint32_t sf=sv(0x10871b10,server,fi,0),ss=sv(0x10871b10,server,se,0);
                    cc(want,0x10871b10,server,fi,0,0);cc(want,0x10871b10,server,se,0,0);
                    const uint32_t kf=sv(0x10872954,server,fi,0),ks=sv(0x10872954,server,se,0);
                    cc(want,0x10872954,server,fi,0,0);cc(want,0x10872954,server,se,0,0);
                    const uint32_t part=TBL+28*side;
                    if(side>=4){strcat(want,"A ");++na;}
                    if(!(X8(part+0x1c)>sf)){strcat(want,"A ");++na;}
                    if(!(X8(part+0x1c)>ss)){strcat(want,"A ");++na;}
                    const uint32_t x=X32(part+4+4*ss),y=X32(part+4+4*sf);e32(part+4+4*sf,x);e32(part+4+4*ss,y);
                    char t[160];snprintf(t,sizeof t,"s10871a58(%x,%x,%x,%x|%x,%x) ",obj,side,kf,ks,sf,ss);strcat(want,t);
                    e32(STEP,1);}
                else if(n==1){cc(want,0x10871a28,obj,0,0,0);ret=sv(0x10871a28,obj,0,0)!=0;}
                break;}
            case 3:{r=px_battle_command_10808054(CTX,STEP,ARGS,&api);
                if(n==0){const uint32_t p1=pick(a0,want,&na),p2=pick(a1,want,&na);
                    const uint32_t c1=sv(0x10873164,server,TBL,a0&0xff);cc(want,0x10873164,server,TBL,a0&0xff,0);uint32_t k1=0xff;
                    if(c1!=0xa){cc(want,0x10872954,server,c1,0,0);k1=sv(0x10872954,server,c1,0);}
                    const uint32_t c2=sv(0x10873164,server,TBL,a1&0xff);cc(want,0x10873164,server,TBL,a1&0xff,0);uint32_t k2=0xff;
                    if(c2!=0xa){cc(want,0x10872954,server,c2,0,0);k2=sv(0x10872954,server,c2,0);}
                    cc(want,0x1082a720,p1,p2,0,0);cc(want,0x1083b110,obj,k1,k2,0);e32(STEP,1);}
                else if(n==1){cc(want,0x108399ec,obj,0,0,0);ret=sv(0x108399ec,obj,0,0)!=0;}
                break;}
            case 4:{r=px_battle_command_10808300(CTX,STEP,ARGS,&api);
                const uint32_t code=sv(0x10873164,server,TBL,id0);cc(want,0x10873164,server,TBL,id0,0);
                cc(want,0x10872954,server,code,0,0);const uint32_t kind=sv(0x10872954,server,code,0);
                if(n==0){if(is_marked()||(X8(OBJ+0x81c)&4)==0)ret=1;else{cc(want,0x1083f2b4,obj,kind,0,0);e32(STEP,1);}}
                else if(n==1){cc(want,0x108749bc,obj,kind,0,0);ret=sv(0x108749bc,obj,kind,0)!=0;}
                break;}
            case 5:{r=px_battle_command_10808708(CTX,STEP,&api);uint32_t m=n;
                if(n==0){if((X32(OBJ2+0xa8)&0x200)==0){cc(want,0x108717dc,server,0,0,0);const uint32_t v=sv(0x108717dc,server,0,0);
                        if(v!=0)msg(want,0x3d,2,X8(OBJ+0x815),v);}
                    e32(STEP,1);m=1;}
                if(m==1){cc(want,0x10874c04,obj,0,0,0);if(sv(0x10874c04,obj,0,0)!=0){cc(want,0x10871718,CTX,0,0,0);cc(want,0x1087168c,CTX,0,0,0);
                        if(sv(0x1087168c,CTX,0,0)==0)ret=1;else e32(STEP,X32(STEP)+1);}}
                else if(m==2){cc(want,0x10871590,CTX,0,0,0);ret=sv(0x10871590,CTX,0,0)!=0;}
                break;}
            case 6:{r=px_battle_command_10808810(CTX,STEP,ARGS,&api);
                const uint32_t code=sv(0x10873164,server,TBL,id0);cc(want,0x10873164,server,TBL,id0,0);
                if(n==0){if(is_marked()||(X8(OBJ+0x81c)&4)==0)ret=1;
                    else if(a1!=0){cc(want,0x1083c770,obj,code,0,0);e32(STEP,1);}
                    else{cc(want,0x1083b9f0,obj,code,0,0);e32(STEP,2);}}
                else if(n==1){cc(want,0x1083c424,obj,code,0,0);ret=sv(0x1083c424,obj,code,0)!=0;}
                else if(n==2){cc(want,0x1083b17c,obj,code,0,0);ret=sv(0x1083b17c,obj,code,0)!=0;}
                break;}
            case 7:{r=px_battle_command_10808fec(CTX,STEP,&api);const uint32_t b=X8(CTX+0x90);
                if(n>3)ret=1;
                else if(n==0){msg(want,0x38,1,b,0);e32(STEP,1);}
                else{cc(want,0x10874c04,obj,0,0,0);if(sv(0x10874c04,obj,0,0)!=0){
                        if(n==1){cc(want,0x10871440,server,0,0,0);const uint32_t v=sv(0x10871440,server,0,0);if(v!=0)msg(want,0x39,2,b,v);}
                        else if(n==2)msg(want,0x3b,1,b,0);
                        e32(STEP,n+1);}}
                break;}
            case 8:{r=px_battle_command_1080c8a0(CTX,STEP,ARGS,&api);
                cc(want,0x10872954,server,id0,0,0);const uint32_t kind=sv(0x10872954,server,id0,0);const uint32_t h=a1&0xffff;
                if(n!=0){cc(want,0x108724b8,obj,0,0,0);ret=sv(0x108724b8,obj,0,0)!=0;}
                else if(is_marked())ret=1;
                else{int finished=0;
                    if((X8(OBJ+0x81c)&4)==0){cc(want,0x1086fe6c,h,TEXT,0x17,0);if(sv(0x1086fe6c,h,TEXT,0x17)!=0)finished=1;}
                    if(finished)ret=1;else{cc(want,0x10872524,obj,kind,h,0);e32(STEP,1);}}
                break;}
            case 9:{r=px_battle_command_1080c9ac(CTX,STEP,ARGS,&api);
                if(n==0){const uint32_t code=sv(0x10873164,server,TBL,id0);cc(want,0x10873164,server,TBL,id0,0);
                    const uint32_t p=pick(a0,want,&na);
                    e8(p+0x1b,X8(p+0x1b)&~0x40u);e32(p+4,0);cc(want,0x1083f078,obj,code,is_marked()?1:0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x1083e628,obj,0,0,0);if(sv(0x1083e628,obj,0,0)!=0)e32(STEP,2);}
                else ret=1;
                break;}
            case 10:{r=px_battle_command_1080d3d0(CTX,STEP,&api);
                if(n==0){cc(want,0x10874dd4,obj,0,0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x10874c7c,obj,0,0,0);if(sv(0x10874c7c,obj,0,0)!=0)e32(STEP,2);}
                else if(n==2){msg(want,0xbd,0,0,0);e32(STEP,3);}
                else if(n==3){cc(want,0x10874c04,obj,0,0,0);if(sv(0x10874c04,obj,0,0)!=0)e32(STEP,4);}
                else ret=1;
                break;}
            case 11:{r=px_battle_command_1080d594(CTX,STEP,ARGS,&api);
                if(n==0){uint32_t code=0;if(id0==1)code=0x5c;else if(id0==2)code=0x5d;else if(id0==3)code=0x5f;else if(id0==4)code=0x5e;
                    if(code==0){strcat(want,"A ");++na;ret=1;}else{cc(want,0x108723b8,obj,code,0,0);e32(STEP,1);}}
                else if(n==1){cc(want,0x10874c04,obj,0,0,0);if(sv(0x10874c04,obj,0,0)!=0){cc(want,0x1083c2d4,obj,0,0,0);e32(STEP,2);}}
                else if(n==2){cc(want,0x10842074,obj,0,0,0);if(sv(0x10842074,obj,0,0)!=0){const uint32_t o=X32(CTX+0x40);e8(o+1,0);e32(o+4,0);ret=1;}}
                break;}
            case 12:{r=px_battle_command_1080ed7c(CTX,STEP,ARGS,&api);
                if(n==0){const uint32_t o=X32(CTX+0x40);e8(o+1,id0);e32(o+4,a1&0xffff);
                    if(id0<5)cc(want,0x1083c2d4,obj,id0,0,0);
                    if(is_marked())ret=1;else e32(STEP,1);}
                else if(n==1){cc(want,0x10842074,obj,0,0,0);if(sv(0x10842074,obj,0,0)!=0){cc(want,0x108723b8,obj,X16(TABLE+4*id0),0,0);e32(STEP,2);}}
                else if(n==2){cc(want,0x10874c04,obj,0,0,0);ret=sv(0x10874c04,obj,0,0)!=0;}
                break;}
            case 13:{r=px_battle_command_1080fdb0(CTX,STEP,ARGS,&api);
                if(is_marked()){ret=1;break;}
                const uint32_t code=sv(0x10873164,server,TBL,id0);cc(want,0x10873164,server,TBL,id0,0);
                if(n==0){if(code==0xa){ret=1;break;}
                    cc(want,0x108707d4,X32(CTX+8),code,0,0);const uint32_t rec=sv(0x108707d4,X32(CTX+8),code,0);
                    cc(want,0x1087198c,rec,0,0,0);if(sv(0x1087198c,rec,0,0)==0){ret=1;break;}
                    cc(want,0x10872954,server,code,0,0);const uint32_t kind=sv(0x10872954,server,code,0);
                    if(a1==1||a1==2)cc(want,0x10872524,obj,kind,0x278,0);
                    if(a1==0||a1==2)cc(want,0x10872524,obj,kind,0x275,0);
                    e32(STEP,1);}
                else if(n==1){cc(want,0x108724b8,obj,0,0,0);if(sv(0x108724b8,obj,0,0)!=0)e32(STEP,2);}
                else ret=1;
                break;}
            case 14:{r=px_battle_command_1080ff24(CTX,STEP,ARGS,&api);
                if(n==0){if(a1==0)e32(STEP,2);else{cc(want,0x108707d4,X32(CTX+8),id0,0,0);const uint32_t rec=sv(0x108707d4,X32(CTX+8),id0,0);
                        msg(want,0x44,1,X8(rec+0x19),0);e32(STEP,1);}}
                else if(n==1){cc(want,0x10874c04,obj,0,0,0);if(sv(0x10874c04,obj,0,0)!=0)e32(STEP,2);}
                else ret=1;
                break;}
            default:{r=px_battle_command_10810384(CTX,STEP,ARGS,&api);
                if(n==0){if(X8(OBJ2+0xb0)!=0)e32(STEP,2);
                    else{cc(want,0x10872954,server,id0,0,0);const uint32_t kind=sv(0x10872954,server,id0,0);
                        cc(want,0x10843a1c,obj,kind,a1&0xffff,0);e32(STEP,1);}}
                else if(n==1){cc(want,0x10844d48,obj,0,0,0);if(sv(0x10844d48,obj,0,0)==0)e32(STEP,2);}
                else if(n==2){msg(want,0x45,0,0,0);e32(STEP,3);}
                else if(n==3){cc(want,0x10874c04,obj,0,0,0);ret=sv(0x10874c04,obj,0,0)!=0;}
                break;}
        }
        CHECK(r==ret);done(want,na);++cases;}
    /* 10807a4c: the flag table for every battler number around 0x18. */
    static const uint32_t flag_ids[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,0x18,0x19,0x1f,0x20,0x7f,0x80,0x81,0x97,0x98,0x99,0xff};
    for(unsigned fi=0;fi<35;++fi)for(unsigned ok=0;ok<2;++ok){const uint32_t id=flag_ids[fi];
        cur_f=200;setup();ok_flag=ok;w32(NULL,STEP,1);w32(NULL,ARGS,id|0x300);w32(NULL,CTX+0x30,MARKER);w32(NULL,CTX+0x34,5);
        memcpy(expect_mem,mem,SIZE);want[0]=0;unsigned na=0;
        const uint32_t r=px_battle_command_10807a4c(CTX,STEP,ARGS,&api);
        const uint32_t obj=X32(CTX+0xc8),code=sv(0x10873164,OBJ,TBL,id);
        cc(want,0x10873164,OBJ,TBL,id,0);cc(want,0x10871e3c,obj,code,0,0);
        if(ok){if(id<0x18)e8(FLAGS+id,1);else{strcat(want,"A ");++na;}e32(STEP,2);}
        CHECK(r==0);done(want,na);++cases;}
    printf("battle_low_8: %lu cases, all tests passed\n",cases);
    return 0;
}
