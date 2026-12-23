#include "battle_low_7.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x10000, CTX=0x1000, TBL=0x3000, STEP=0x5200, ARGS=0x5300, OBJ=0x6000, OBJX=0x6800, BATS=0x8000, OBJB=0xb000 };
#define MARKER 0x12345678u
static uint8_t mem[SIZE],expect_mem[SIZE];
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void w8(void *u,uint32_t a,uint8_t v) { (void)u;CHECK(a<SIZE);mem[a]=v; }
static void w16(void *u,uint32_t a,uint16_t v) { w8(u,a,(uint8_t)v);w8(u,a+1,(uint8_t)(v>>8)); }
static void w32(void *u,uint32_t a,uint32_t v) { w16(u,a,(uint16_t)v);w16(u,a+2,(uint16_t)(v>>16)); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
static char log_[4096];static unsigned aborts;static uint32_t ok_flag;static int use_override;static uint32_t override_code;
static void notef(const char *f,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ char t[200];snprintf(t,sizeof t,f,a,b,c,d);strncat(log_,t,sizeof log_-strlen(log_)-1); }
static uint32_t hash(uint32_t t,uint32_t a) { return t^(a*0x9e3779b1u); }
static uint32_t service_value(uint32_t t,uint32_t a)
{
    switch(t){case 0x10839818:case 0x10874a74:case 0x10872050:case 0x10874c04:case 0x1086ed7c:return ok_flag;
        case 0x10873164:return use_override?override_code:hash(t,a);
        default:return hash(t,a);}
}
static uint32_t call(void *u,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ (void)u;char x[100];snprintf(x,sizeof x,"c%x(%x,%x,%x,%x) ",t,a,b,c,d);strncat(log_,x,sizeof log_-strlen(log_)-1);return service_value(t,a); }
static uint32_t call_stack(void *u,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t s0,uint32_t s1)
{ (void)u;char x[120];snprintf(x,sizeof x,"s%x(%x,%x,%x,%x|%x,%x) ",t,a,b,c,d,s0,s1);strncat(log_,x,sizeof log_-strlen(log_)-1);return service_value(t,a); }
static uint32_t vcall(void *u,uint32_t o,uint32_t off,uint32_t a)
{ (void)u;char x[100];snprintf(x,sizeof x,"v%x(%x,%x) ",o,off,a);strncat(log_,x,sizeof log_-strlen(log_)-1);return ok_flag; }
static uint32_t call_bytes(void *u,uint32_t t,uint32_t a,const uint8_t *b,uint32_t n)
{ (void)u;char x[120];snprintf(x,sizeof x,"b%x(%x|",t,a);strncat(log_,x,sizeof log_-strlen(log_)-1);
  for(uint32_t i=0;i<n;++i){snprintf(x,sizeof x,"%02x",b[i]);strncat(log_,x,sizeof log_-strlen(log_)-1);}
  snprintf(x,sizeof x,",%u) ",n);strncat(log_,x,sizeof log_-strlen(log_)-1);return service_value(t,a); }
static const struct px_battle_low_2_api base={&memory,NULL,0x5400,call,call_stack,vcall};
static void trap(void *u) { (void)u;++aborts;notef("A ",0,0,0,0); }
static const struct px_battle_low_7_api api={&base,trap,MARKER,OBJX,call_bytes};
static unsigned long long lcg=0x4242;
static uint32_t rnd(void) { lcg=lcg*6364136223846793005ULL+1442695040888963407ULL;return (uint32_t)(lcg>>33); }
static void setup(void)
{
    for(unsigned i=0;i<SIZE;++i)mem[i]=(uint8_t)rnd();
    w32(NULL,CTX+8,TBL);for(unsigned i=0;i<256;++i)w32(NULL,TBL+0x84+4*i,BATS+0x400*(i%8));
    w32(NULL,CTX,OBJ);w32(NULL,CTX+0x40,0x7000);
    log_[0]=0;aborts=0;ok_flag=rnd()%2;use_override=0;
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
    if(strcmp(log_,want)){fprintf(stderr,"got  %s\nwant %s\n",log_,want);CHECK(0);}
    if(memcmp(mem,expect_mem,SIZE)){for(unsigned i=0;i<SIZE;++i)if(mem[i]!=expect_mem[i]){fprintf(stderr,"f=%u byte %x = %x want %x\n",cur_f,i,mem[i],expect_mem[i]);break;}CHECK(0);}
    CHECK(aborts==want_aborts);
}
static void cc(char *w,uint32_t t,uint32_t a,uint32_t b,uint32_t c,uint32_t d)
{ char x[100];snprintf(x,sizeof x,"c%x(%x,%x,%x,%x) ",t,a,b,c,d);strcat(w,x); }
static unsigned long cases;
#define TRIALS for(unsigned t=0;t<100;++t)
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
    static const uint32_t v[]={0,1,2,3,4,5,6,7,0x7f,0x80,0xff};
    return rnd()%2?v[rnd()%11]:rnd()&0xff;
}
int main(void)
{
    char want[4096];
    /* Battler commands. */
    for(unsigned f=0;f<17;++f)TRIALS{
        cur_f=f;setup();const uint32_t id=choose_id();unsigned na=0;want[0]=0;
        uint32_t a[9];for(unsigned i=1;i<9;++i)a[i]=rnd();
        const uint32_t p0=r32(NULL,TBL+0x84+4*(id&0xff));
        uint32_t id2=0;
        if(f==0){uint32_t idx=rnd()%2?rnd()%8:rnd()%0x200;if(rnd()%5==0)idx=5+rnd()%2;a[1]=(a[1]&0xffff0000u)|idx;}
        if(f==1){a[8]=(a[8]&~0xffu)|(rnd()%2?rnd()%6:rnd()&0xff);}
        if(f==2){const uint32_t e=p0+0x116+14*(a[1]&0xff);
            {static const uint32_t hi[]={0x00,0x80,0x10,0x70,0x40,0xf0};const uint32_t k=rnd()%8;if(k<6)w8(NULL,e+0xb,(r8(NULL,e+0xb)&0x0f)|hi[k]);}
            if(rnd()%2)w8(NULL,e+0xc,0);}
        if(f==3){id2=choose_id();a[1]=id2;}
        if(f==4){const uint32_t idx=rnd()%4==0?rnd()&0xff:rnd()%6;a[1]=(a[1]&~0xffu)|idx;a[2]=(a[2]&~0xffu)|byte_pick();
            const uint32_t e=p0+0x116+14*idx,e2=r8(NULL,e+2),amt=a[2]&0xff,k=rnd()%4;
            if(k==0)w8(NULL,e+3,e2+amt);else if(k==1)w8(NULL,e+3,e2+amt-1);else if(k==2)w8(NULL,e+3,e2+amt+1);
            if(rnd()%2)w8(NULL,e+0xc,0);}
        if(f==5){static const uint32_t words[]={0,1,2,3,4,5,0xff,0x100,0x7fffffffu,0xffffffffu,0xfffffffeu,0xfffffffdu,0xfffffffcu,0x80000000u,0x80000001u,0xffffff00u};
            a[1]=rnd()%3?words[rnd()%16]:rnd();w8(NULL,p0+0x155,rnd()%3?rnd()%6:rnd()&0xff);}
        if(f==6){const uint32_t idx=rnd()&0xff;a[1]=(a[1]&~0xffu)|idx;const uint32_t amt=a[2]&0xff,e=p0+14*idx,k=rnd()%4;
            if(k==0)w8(NULL,e+0x118,amt);else if(k==1)w8(NULL,e+0x118,amt-1);else if(k==2)w8(NULL,e+0x118,amt+1);
            if(rnd()%2)w8(NULL,e+0x122,0);}
        if(f==7)for(unsigned i=0;i<7;++i)if(rnd()%2){static const uint32_t b[]={5,6,7,0,0x80,0xff,0x7f};w8(NULL,p0+0x104+i,b[rnd()%7]);}
        if(f==12){if(rnd()%2)w16(NULL,p0+0x160,a[4]);if(rnd()%3==0)a[2]=0;if(rnd()%4==0)w16(NULL,p0+0x15c,0xffff);}
        if(f==14){const uint32_t k=rnd()%4;if(k==0)w16(NULL,p0+0x208,0);else if(k==1)w16(NULL,p0+0x208,0x100|(rnd()&0xff00));}
        if(f==15){const uint32_t idx=rnd()%8==0?rnd()&0xff:rnd()%7;a[1]=(a[1]&~0xffu)|idx;}
        if(f==16){const uint32_t idx=rnd()&0xff;a[1]=(a[1]&~0xffu)|idx;if(rnd()%2)a[3]=0;}
        w32(NULL,ARGS,id);for(unsigned i=1;i<9;++i)w32(NULL,ARGS+4*i,a[i]);
        memcpy(expect_mem,mem,SIZE);
        uint32_t r=0,p=pick(id,want,&na);
        switch(f){
            case 0:{r=px_battle_command_10808584(CTX,ARGS,&api);const uint32_t idx=a[1]&0xffff;
                if(idx<6)for(uint32_t i=1;i<6;++i){e32(p+0x1c+4*i,0);e8(p+0xb4+i,0);if(i==2){e32(p+0x40,0);e8(p+0xbd,0);}}
                e32(p+0x1c+4*idx,a[2]);e8(p+0xb4+idx,0);break;}
            case 1:r=px_battle_command_10808c24(CTX,ARGS,&api);for(uint32_t k=1;k<=7;++k)cc(want,0x108714fc,p,k,a[k]&0xff,0);
                if((a[8]&0xff)<=3){e8(p+0x155,a[8]&0xff);}
                break;
            case 2:{r=px_battle_command_10808d18(CTX,ARGS,&api);const uint32_t e=p+0x116+14*(a[1]&0xff);
                if((X8(e+0xb)&0xf0)==0){e8(e+0xb,(X8(e+0xb)&0x0f)|0x10);e8(p+0x156,X8(p+0x156)+1);}
                const uint32_t b=(X8(e+0xb)&0xf0)|1;e8(e+0xb,b);
                if(X8(e+0xc)!=0){ /* the original's nibble merge */
                    const uint32_t lo=b&0xf,five=X8(e+5)&0xf0;uint32_t m=lo|five;e8(e+5,(m&0x0f)|(b&0xf0));}
                break;}
            case 3:{r=px_battle_command_1080afdc(CTX,ARGS,&api);const uint32_t p2=pick(id2,want,&na);cc(want,0x1082aea4,p2,p,0,0);break;}
            case 4:{const uint32_t idx=a[1]&0xff;r=px_battle_command_1080b0fc(CTX,ARGS,&api);if(idx>=4){strcat(want,"A ");++na;}
                const uint32_t e=p+0x116+14*idx,limit=X8(e+3);uint32_t v=(X8(e+2)+(a[2]&0xff))&0xff;e8(e+2,v);if(v>limit)e8(e+2,limit);
                if(X8(e+0xc)!=0){e8(e+8,X8(e+2));}
                break;}
            case 5:{r=px_battle_command_1080c244(CTX,ARGS,&api);const int64_t w=(int32_t)a[1];const int64_t cur=X8(p+0x155);
                if(w>0){if(cur<3){int64_t s=(w+cur)&0xff;e8(p+0x155,(uint32_t)s);if(s>3)e8(p+0x155,3);}}
                else if(cur!=0){const int64_t down=(int32_t)(0u-a[1]); /* rsb wraps: -INT_MIN is INT_MIN */
                    e8(p+0x155,(uint32_t)(cur>down?cur-down:0));}
                break;}
            case 6:{const uint32_t idx=a[1]&0xff,amt=a[2]&0xff,e=p+14*idx;const uint32_t w0=X32(p);r=px_battle_command_1080c354(CTX,ARGS,&api);
                if(X8(e+0x122)==0){int v=(int)X8(e+0x118)-(int)amt;if(v<0)v=0;e8(e+0x118,(uint32_t)v);cc(want,0x1080047c,w0,idx,(uint32_t)v,0);}
                break;}
            case 7:r=px_battle_command_1080c3ec(CTX,ARGS,&api);for(unsigned i=0;i<7;++i)if((int8_t)X8(p+0x104+i)<6)e8(p+0x104+i,6);break;
            case 8:{r=px_battle_command_1080d8f4(CTX,ARGS,&api);char x[120];
                snprintf(x,sizeof x,"b1086fbcc(%x|%02x%02x%02x%02x%02x%02x%02x,7) ",p,a[4]&0xff,(a[4]>>8)&0xff,a[5]&0xff,(a[5]>>8)&0xff,a[3]&0xff,a[1]&0xff,a[2]&0xff);
                strcat(want,x);break;}
            case 9:r=px_battle_command_1080d984(CTX,ARGS,&api);e16(p+0x14e,a[1]&0xff);break;
            case 10:case 11:{const uint32_t off=f==10?0x169:0x166,v=a[1]&0xff,address=p+off+(v>>3);
                r=f==10?px_battle_command_1080d9ec(CTX,ARGS,&api):px_battle_command_1080da6c(CTX,ARGS,&api);
                e8(address,X8(address)&~(1u<<(v&7)));break;}
            case 12:{const uint32_t before=X16(p+0x160);r=px_battle_command_1080daec(CTX,ARGS,&api);
                e16(p+0x162,a[5]);e16(p+0x160,a[4]);e8(p+0x15e,a[1]);e8(p+0x157,a[3]);
                const uint32_t flag=a[2]!=0;
                if(before!=(a[4]&0xffff))e16(p+0x15c,flag);else if(flag)e16(p+0x15c,X16(p+0x15c)+1);else e16(p+0x15c,0);
                break;}
            case 13:r=px_battle_command_1080e824(CTX,ARGS,&api);e8(p+0x100,a[1]&0x1f);e8(p+0x101,(a[1]>>5)&0x1f);e8(p+0x102,(a[1]>>10)&0x1f);break;
            case 14:{const uint32_t was=X16(p+0x208);r=px_battle_command_1080e8b0(CTX,ARGS,&api);if(was!=0){strcat(want,"A ");++na;}
                e16(p+0x208,a[1]&0xffff);cc(want,0x1086fd8c,p,8,0,0);break;}
            case 15:{r=px_battle_command_1080e9a0(CTX,ARGS,&api);const uint32_t idx=a[1]&0xff;if(idx>=5){strcat(want,"A ");++na;}e8(p+0x16d+idx,a[2]&0xff);break;}
            default:{r=px_battle_command_1080f804(CTX,ARGS,&api);char x[120];
                snprintf(x,sizeof x,"s1082b064(%x,%x,%x,%x|%x,0) ",p,p+0x116+14*(a[1]&0xff),a[4]&0xffff,a[2]&0xff,a[3]!=0);strcat(want,x);break;}
        }
        CHECK(r==1);done(want,na);++cases;}
    /* 1080c244: the signed word and the byte it moves, over their boundaries. */
    {static const uint32_t words[]={0,1,2,3,4,5,0x7e,0x7f,0x80,0xfd,0xfe,0xff,0x100,0x101,0x7fffffffu,0x80000000u,0x80000001u,0xffffffffu,0xfffffffeu,0xfffffffdu,0xfffffffcu,0xffffff80u,0xffffff00u};
     static const uint32_t bytes[]={0,1,2,3,4,0x7f,0xff};
     for(unsigned wi=0;wi<sizeof words/sizeof *words;++wi)for(unsigned bi=0;bi<sizeof bytes/sizeof *bytes;++bi){
        cur_f=50;setup();const uint32_t id=rnd()%0x18;w32(NULL,ARGS,id);w32(NULL,ARGS+4,words[wi]);w8(NULL,BATS+0x400*(id%8)+0x155,bytes[bi]);
        memcpy(expect_mem,mem,SIZE);want[0]=0;
        const uint32_t p=BATS+0x400*(id%8);const int64_t cur=bytes[bi];const int64_t w=(int32_t)words[wi];
        const uint32_t r=px_battle_command_1080c244(CTX,ARGS,&api);
        if(w>0){if(cur<3){int64_t sum=(w+cur)&0xff;e8(p+0x155,(uint32_t)sum);if(sum>3)e8(p+0x155,3);}}
        else if(cur!=0){const int64_t down=(int32_t)(0u-words[wi]);e8(p+0x155,(uint32_t)(cur>down?cur-down:0));}
        CHECK(r==1);done(want,0);++cases;}}
    /* Stepped commands: 1080d694, 1080d7ac, 1080bda8, 1080d840, 10810c3c, 10811984, 10811a3c. */
    for(unsigned f=0;f<7;++f)TRIALS{
        cur_f=100+f;setup();static const uint32_t steps[8]={0,0,0,1,2,3,0xffffffffu,7};const uint32_t n=steps[rnd()%8];
        w32(NULL,STEP,n);w32(NULL,ARGS,rnd());w32(NULL,ARGS+4,rnd()%3?rnd():0);
        w32(NULL,CTX+0xc8,rnd());
        {const uint32_t k=rnd()%4;w32(NULL,CTX+0x30,k<2?MARKER:rnd());w32(NULL,CTX+0x34,(k==0||k==2)?0u:(rnd()|1));}
        if(f==1&&rnd()%2){use_override=1;static const uint32_t codes[]={0xa,9,0xb};override_code=rnd()%2?0xa:codes[rnd()%3];}
        memcpy(expect_mem,mem,SIZE);
        const uint32_t obj=X32(CTX+0xc8),a0=X32(ARGS),a1=X32(ARGS+4);
        const int marked=X32(CTX+0x30)==MARKER&&X32(CTX+0x34)==0;
        const uint32_t x=use_override?override_code:hash(0x10873164,OBJ);
        uint32_t r=0,ret=0;want[0]=0;
        char xs[100];snprintf(xs,sizeof xs,"c10873164(%x,%x,%x,0) ",OBJ,TBL,a0&0xff);
        switch(f){
            case 0:r=px_battle_command_1080d694(CTX,STEP,ARGS,&api);
                if(n!=0){cc(want,0x10839818,obj,0,0,0);ret=ok_flag;}
                else if(marked)ret=1;else{cc(want,0x108395d8,obj,a0&0xffff,0,0);e32(STEP,1);}
                break;
            case 1:r=px_battle_command_1080d7ac(CTX,STEP,ARGS,&api);
                if(n==0){strcat(want,xs);uint32_t res=0xff;if(x!=0xa){cc(want,0x10872954,OBJ,x,0,0);res=hash(0x10872954,OBJ);}
                    cc(want,0x1083e3dc,obj,res,a1==0?1:0,0);e32(STEP,1);}
                else if(n==1)ret=1;
                break;
            case 2:r=px_battle_command_1080bda8(CTX,STEP,ARGS,&api);
                if(marked)ret=1;
                else if(n==0){strcat(want,xs);cc(want,0x10874a94,obj,1,x,1);e32(STEP,1);}
                else if(n==1){cc(want,0x10874a74,obj,0,0,0);ret=ok_flag;}
                break;
            case 3:r=px_battle_command_1080d840(CTX,STEP,ARGS,&api);
                if(n==0){strcat(want,xs);cc(want,0x10872188,obj,x,0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x10872050,obj,0,0,0);if(ok_flag){cc(want,0x108723b8,obj,0x64,ARGS,0);e32(STEP,2);}}
                else if(n==2){cc(want,0x10874c04,obj,0,0,0);ret=ok_flag;}
                break;
            case 4:r=px_battle_command_10810c3c(CTX,STEP,&api);
                if(n==0){cc(want,0x1086eef4,CTX,0x11,0,0);e32(STEP,1);}
                else if(n==1){cc(want,0x1086ed7c,CTX,0,0,0);if(ok_flag){cc(want,0x1086ed04,CTX,0,0,0);e32(STEP,2);}}
                else if(n==2)ret=1;
                break;
            default:{const uint32_t num=f==5?0xb:0xe;
                r=f==5?px_battle_command_10811984(CTX,STEP,&api):px_battle_command_10811a3c(CTX,STEP,&api);
                if(n==0){cc(want,0x1086eef4,CTX,num,CTX+0xa6,4);e32(STEP,1);}
                else if(n==1){cc(want,0x1086ed7c,CTX,0,0,0);if(ok_flag){cc(want,0x1086ed04,CTX,0,0,0);e32(STEP,2);}}
                else if(n==2){const uint32_t w0=X32(OBJX+0x138),w1=X32(OBJX+0x13c);e32(CTX,w0);e32(CTX+4,w1);e32(CTX+8,0);}
                break;}}
        CHECK(r==ret);done(want,0);++cases;}
    /* 1082ad20: the entry 'index' of a record. */
    TRIALS{setup();const uint32_t idx=rnd()%3==0?rnd()&0xff:rnd()%8;
        const uint32_t k=rnd()%4;w8(NULL,OBJB+0x152,k==0?idx:k==1?idx+1:k==2?idx-1:rnd());
        const uint32_t e=OBJB+14*idx;const uint32_t amount=rnd()%4==0?rnd():rnd()&0xff;
        const uint32_t c=rnd()%3;if(c==0)w8(NULL,e+0x11e,amount);else if(c==1)w8(NULL,e+0x11e,amount-1);else if(c==2)w8(NULL,e+0x11e,amount+1);
        if(rnd()%2)w8(NULL,e+0x122,0);
        memcpy(expect_mem,mem,SIZE);want[0]=0;unsigned na=0;
        px_battle_service_1082ad20(OBJB,idx,amount,&api);
        if(X8(OBJB+0x152)<=idx){strcat(want,"A ");++na;}
        const uint32_t cur=X8(e+0x11e),v=cur>=amount?cur-amount:0;e8(e+0x11e,v);
        if(X8(e+0x122)!=0){e8(e+0x118,v);cc(want,0x1080047c,X32(OBJB),idx,v&0xff,0);}
        done(want,na);++cases;}
    printf("battle_low_7: %lu cases, all tests passed\n",cases);
    return 0;
}
