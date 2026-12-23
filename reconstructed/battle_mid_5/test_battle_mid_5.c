#include "battle_mid_5.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { CTX=0xd000, ARGS=0xd400, SIZE=0x10000, READER=0x1000, OBJ=0x2000, CMD=0x3000, SCR=0x4000, ARR=0x5000, ENT=0x6000, VT=0x7000, PAIR=0x8000, LISTG=0x8200,
       TABLE=0x8400, WORD=0x8500, NODES=0x9000, TARGET=0xa000, SLOT=0xe000, OTHER=0xe400, TEAM=0xb800, MEMBERS=0xc000 };
static uint8_t mem[SIZE];
static char log_[8192];
static void note(const char *s) { strncat(log_,s,sizeof log_-strlen(log_)-1); }
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void set8(uint32_t a,uint32_t v) { CHECK(a<SIZE);mem[a]=(uint8_t)v; }
static void set16(uint32_t a,uint32_t v) { set8(a,v);set8(a+1,v>>8); }
static void set32(uint32_t a,uint32_t v) { set16(a,v);set16(a+2,v>>16); }
static void w8(void *u,uint32_t a,uint8_t v) { char t[40];(void)u;snprintf(t,sizeof t,"b%x=%x ",a,v);note(t);set8(a,v); }
static void w16(void *u,uint32_t a,uint16_t v) { (void)u;(void)a;(void)v;CHECK(0); }
static void w32(void *u,uint32_t a,uint32_t v) { char t[40];(void)u;snprintf(t,sizeof t,"s%x=%x ",a,v);note(t);set32(a,v); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
static uint32_t feed[16],fed,found_obj,r_98,vt_swap,vt_swap_to,ret_start,ret_node,next_of[8],cand[256],rnd,r_value,score[0x400],calls_854cdc,dval[8];
static uint32_t hook_at,hook_val,hook_on,hook_word;
static uint32_t external(void *u,uint32_t f,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t g)
{
    (void)u;char t[160];snprintf(t,sizeof t,"c%x(%x,%x,%x,%x,%x,%x) ",f,a,b,c,d,e,g);note(t);
    if(f==0x10800504u||f==0x10801acc) { set32(b,feed[fed++]);return 0x2000000u+(a&0xffff)+(f&0xff); }
    if(f==0x10801ab4u) { set32(b,feed[fed++]);set32(b+4,feed[fed++]);set32(b+8,feed[fed++]);return 0x2000000u+(a&0xffff)+(f&0xff); }
    if(f==0x1086e340u) return found_obj;
    if(f==0x30098u) { if(vt_swap) { set32(a,vt_swap_to); } return r_98; }
    if(hook_on&&hook_word&&f==0x30000u) { set32(hook_at,hook_val);hook_on=0; }
    if(hook_on&&!hook_word&&f==0x10854cdcu) { set8(hook_at,hook_val);hook_on=0; }
    switch(f) {
    case 0x1086f7c8: return ret_start;
    case 0x10874420: if(a>=MEMBERS&&a<MEMBERS+0x1000&&b==0xd) { return dval[((a-MEMBERS)/0x400)&7]; } return r_value;
    case 0x10854cdc: return score[d&0x3ff];
    case 0x1084d3c0: return ret_node;
    case 0x1084d370: return next_of[(a-NODES)/0x80];
    case 0x10800ba4: return cand[a&0xff];
    case 0x10800484: return rnd;
    case 0x108707d4: return TARGET;
    case 0x1085dc68: return 0x9000u+(b&0xff);
    default: return 0x2000000u+(a&0xffff)+(f&0xff);
    }
}
static const struct px_battle_mid_5_api api={&memory,NULL,external,SCR,LISTG,PAIR,TABLE,WORD};
static void reset(void)
{
    memset(mem,0,sizeof mem);log_[0]=0;fed=0;memset(feed,0,sizeof feed);found_obj=r_98=vt_swap=vt_swap_to=ret_start=ret_node=rnd=r_value=calls_854cdc=0;
    memset(next_of,0,sizeof next_of);memset(cand,0,sizeof cand);memset(score,0,sizeof score);memset(dval,0,sizeof dval);hook_on=0;hook_word=0;
    set32(CMD+0xc,1);
}
static int same(const char *expected) { if(strcmp(log_,expected)){ fprintf(stderr,"log [%s]\nexpected [%s]\n",log_,expected);return 0; } return 1; }
static void cat(char *e,const char *fmt,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t f,uint32_t g) { char t[200];snprintf(t,sizeof t,fmt,a,b,c,d,f,g);strcat(e,t); }
#define RD(e,fn,at) cat(e,"c%x(1000,%x,1,0,0,0) ",fn,at,0,0,0,0)
static float flt(uint32_t bits) { float x;memcpy(&x,&bits,4);return x; }
int main(void)
{
    unsigned cases=0;
    char e[8000];
    const uint32_t vals[]={0,1,5,0x7fffffffu,0x80000000u,0xffffffffu,0x100,0x12345678u};
    /* 10880820 and 10880858: the handle of the command's list entry. */
    for(uint32_t slot=0;slot<4;++slot)for(uint32_t set=0;set<2;++set)for(unsigned vi=0;vi<8;++vi)for(uint32_t flagword=0;flagword<3;++flagword){
        reset();set32(CMD+0xc,slot);feed[0]=vals[vi];
        for(uint32_t k=0;k<6;++k) { set32(OBJ+4*k+0x414,0x6000u+0x200*k);set32(0x6000u+0x200*k+8,0x7700u+k);set32(0x6000u+0x200*k+0xc,flagword==0?0:flagword==1?0x100:1); }
        if(!set) { set32(OBJ+4*slot+0x414,0); }
        px_battle_mid_10880820(READER,OBJ,CMD,&api);
        e[0]=0;RD(e,0x10800504,SCR);if(set) { cat(e,"c10800864(%x,%x,0,0,0,0) ",0x7700+slot,vals[vi],0,0,0,0); }
        CHECK(same(e));++cases;
        reset();set32(CMD+0xc,slot);feed[0]=vals[vi];
        for(uint32_t k=0;k<6;++k) { set32(OBJ+4*k+0x414,0x6000u+0x200*k);set32(0x6000u+0x200*k+0xc,flagword==0?0:flagword==1?0x100:1);set32(0x6000u+0x200*k+0x74,0xdead0000u+k); }
        if(!set) { set32(OBJ+4*slot+0x414,0); }
        px_battle_mid_10880858(READER,OBJ,CMD,&api);
        e[0]=0;RD(e,0x10801acc,SCR);if(set&&flagword) { cat(e,"s%x=%x ",0x6000u+0x200*slot+0x74,vals[vi],0,0,0,0); }
        CHECK(same(e));++cases; }
    /* 1088070c: the float clamp. */
    {
        const uint32_t fl[]={0x00000000u,0x80000000u,0x3f800000u,0xbf800000u,0x7fc00000u,0xff800000u,0x7f800000u,0x80000001u,0x00000001u,0x42480000u,0xc2480000u,0x42c80000u};
        for(unsigned i=0;i<12;++i){ reset();feed[0]=fl[i];px_battle_mid_1088070c(READER,OBJ,&api);
            e[0]=0;RD(e,0x10801acc,SCR);if(flt(fl[i])<0.0f) { cat(e,"s%x=%x s%x=%x ",SCR,0x42480000u,OBJ+0xf8,0x42480000u,0,0); } else { cat(e,"s%x=%x ",OBJ+0xf8,fl[i],0,0,0,0); }
            CHECK(same(e));++cases; }
    }
    /* 10883888 and 10885080: two vectors copied into the entries. */
    for(unsigned which=0;which<2;++which)for(uint32_t slot=0;slot<3;++slot)for(unsigned ci=0;ci<6;++ci){
        const uint32_t counts[]={0,1,2,3,0xffffffffu,0x80000000u};const uint32_t count=counts[ci];
        reset();set32(CMD+0xc,slot);for(uint32_t k=0;k<6;++k) { feed[k]=0x1000u*(k+1)+k; }
        for(uint32_t k=0;k<3;++k) { set32(OBJ+4*k+0x45c,k==slot?count:7);set32(OBJ+4*k+0x448,ARR+0x40*k); }
        for(uint32_t i=0;i<4;++i) { set32(ARR+0x40*slot+4*i,i==1?0:ENT+0x200*i); }
        if(which==0) { px_battle_mid_10883888(READER,OBJ,CMD,&api); } else { px_battle_mid_10885080(READER,OBJ,CMD,&api); }
        e[0]=0;RD(e,0x10801ab4,SCR);RD(e,0x10801ab4,SCR+0xc);
        const uint32_t first=which?0x104:0x11c,second=which?0x110:0x128;
        if((int32_t)count>0) for(uint32_t i=0;i<count&&i<4;++i) { if(i==1) { continue; }
            for(uint32_t k=0;k<3;++k) { cat(e,"s%x=%x ",ENT+0x200*i+first+4*k,feed[k],0,0,0,0); }
            for(uint32_t k=0;k<3;++k) { cat(e,"s%x=%x ",ENT+0x200*i+second+4*k,feed[3+k],0,0,0,0); } }
        CHECK(same(e));++cases; }
    /* 10884af0. */
    for(unsigned vi=0;vi<8;++vi){ reset();feed[0]=vals[vi];px_battle_mid_10884af0(READER,OBJ,&api);
        e[0]=0;RD(e,0x10800504,SCR);cat(e,"c10857848(%x,%x,%x,0,0,0) ",OBJ,vals[vi]!=0,vals[vi]!=0,0,0,0);CHECK(same(e));++cases; }
    /* 108853a0 and 10888130: the entries' method +0xa8 with the truth value. */
    for(unsigned which=0;which<2;++which)for(uint32_t slot=0;slot<3;++slot)for(unsigned ci=0;ci<6;++ci)for(unsigned vi=0;vi<8;vi+=3){
        const uint32_t counts[]={0,1,2,3,0xffffffffu,0x80000000u};const uint32_t count=counts[ci];
        const uint32_t cnt_off=which?0x2d4:0x324,arr_off=which?0x2fc:0x34c;
        reset();set32(CMD+0xc,slot);feed[0]=vals[vi];
        for(uint32_t k=0;k<3;++k) { set32(OBJ+4*k+cnt_off,k==slot?count:7);set32(OBJ+4*k+arr_off,ARR+0x40*k); }
        for(uint32_t i=0;i<4;++i) { const uint32_t ent=ENT+0x200*i,vt=VT+0x200*i;
            set32(ARR+0x40*slot+4*i,which&&i==1?0:ent);set32(ent,vt);set32(vt+0xa4,0x30aa4);set32(vt+0xa8,0x30000u+i);set32(vt+0xac,0x30aac); }
        if(which==0) { px_battle_mid_108853a0(READER,OBJ,CMD,&api); } else { px_battle_mid_10888130(READER,OBJ,CMD,&api); }
        e[0]=0;RD(e,0x10800504,SCR);
        if((int32_t)count>0) for(uint32_t i=0;i<count&&i<4;++i) { if(which&&i==1) { continue; } cat(e,"c%x(%x,%x,0,0,0,0) ",0x30000u+i,ENT+0x200*i,vals[vi]!=0,0,0,0); }
        CHECK(same(e));++cases; }
    /* 10888130: the count is read again on each pass (the first method call changes it). */
    for(uint32_t ci=0;ci<5;++ci){ const uint32_t shr[]={0,1,2,3,0xffffffffu};reset();set32(CMD+0xc,0);feed[0]=1;set32(OBJ+0x2d4,3);set32(OBJ+0x2fc,ARR);
        for(uint32_t i=0;i<3;++i) { set32(ARR+4*i,ENT+0x200*i);set32(ENT+0x200*i,VT+0x200*i);set32(VT+0x200*i+0xa8,0x30000u+i); }
        hook_on=1;hook_at=OBJ+0x2d4;hook_val=shr[ci];hook_word=1;
        px_battle_mid_10888130(READER,OBJ,CMD,&api);
        e[0]=0;RD(e,0x10800504,SCR);
        for(uint32_t i=0;i<3;++i) { if(i==0||(int32_t)shr[ci]>(int32_t)i) { cat(e,"c%x(%x,1,0,0,0,0) ",0x30000u+i,ENT+0x200*i,0,0,0,0); } }
        CHECK(same(e));++cases; }
    /* 1088638c. */
    reset();px_battle_mid_1088638c(READER,&api);e[0]=0;RD(e,0x10800504,SCR);RD(e,0x10800504,SCR+4);CHECK(same(e));++cases;
    /* 10887a0c. */
    for(uint32_t idx=0;idx<4;++idx)for(unsigned wi=0;wi<6;++wi){
        const uint32_t words[]={0,1,2,3,0xffffffffu,0x102};const uint32_t w=words[wi];
        reset();feed[0]=idx;set32(OBJ+0x190,TARGET);for(uint32_t k=0;k<5;++k) { set32(OBJ+4*k+0x6d0,k==idx?w:0x77+k); }
        set32(PAIR+0xc8,0xc8c8c8c8u);set32(PAIR+0xcc,0xcccccccc);set32(PAIR+0xe0,0xe0e0e0e0u);set32(PAIR+0xe4,0xe4e4e4e4u);
        px_battle_mid_10887a0c(READER,OBJ,&api);
        e[0]=0;RD(e,0x10800504,SCR);cat(e,"s%x=%x ",SCR,w,0,0,0,0);
        if(w==0||w==2) { cat(e,"b%x=1 s%x=%x s%x=%x ",TARGET+0x34a,TARGET+0x35c,0xc8c8c8c8u,TARGET+0x360,0xccccccccu,0); }
        else { cat(e,"b%x=1 s%x=%x s%x=%x ",TARGET+0x34b,TARGET+0x364,0xe0e0e0e0u,TARGET+0x368,0xe4e4e4e4u,0); }
        CHECK(same(e));++cases; }
    /* 10887ac8: the low halfword as a float times 0x3c8efa35. */
    {
        const uint32_t in[]={0,1,90,180,0xffff,0x10001,0xffffffffu,0x12345678u};
        for(unsigned i=0;i<8;++i){ reset();feed[0]=in[i];set32(OBJ+0x2ac,TARGET);px_battle_mid_10887ac8(READER,OBJ,&api);
            const float r=(float)(in[i]&0xffff)*flt(0x3c8efa35u);uint32_t bits;memcpy(&bits,&r,4);
            e[0]=0;RD(e,0x10800504,SCR);cat(e,"s%x=%x ",TARGET+0x1f0,bits,0,0,0,0);CHECK(same(e));
            CHECK(in[i]!=90||bits==0x3fc90fdbu);++cases; }
    }
    /* 10882108 and 10885748: the object found by 1086e340 and two of its methods. */
    for(unsigned which=0;which<2;++which)for(uint32_t found=0;found<2;++found)for(uint32_t answer=0;answer<3;++answer)for(unsigned vi=0;vi<8;vi+=2)for(uint32_t swap=0;swap<2;++swap){
        reset();feed[0]=0x60+vi;feed[1]=vals[vi];found_obj=found?ENT:0;r_98=answer==0?0:answer==1?1:0x100;vt_swap=swap;vt_swap_to=VT+0x200;
        set32(ENT,VT);set32(VT+0x98,0x30098);set32(VT+0x100,0x30100);set32(VT+0x104,0x30104);set32(VT+0xfc,0x300fc);set32(VT+0x108,0x30108);
        set32(VT+0x200+0x98,0x30098);set32(VT+0x200+0x100,0x31100);set32(VT+0x200+0x104,0x31104);
        if(which==0) { px_battle_mid_10882108(READER,OBJ,&api); } else { px_battle_mid_10885748(READER,OBJ,&api); }
        e[0]=0;RD(e,0x10800504,SCR);RD(e,0x10800504,SCR+4);cat(e,"c1086e340(%x,%x,0,0,0,0) ",OBJ,0x60+vi,0,0,0,0);
        if(found) { cat(e,"c30098(%x,0,0,0,0,0) ",ENT,0,0,0,0,0);
            if(answer) { cat(e,"c%x(%x,%x,0,0,0,0) ",(swap?0x31100u:0x30100u)+(which?4:0),ENT,vals[vi]!=0,0,0,0); } }
        CHECK(same(e));++cases; }
    /* 10882cb4: a vector, an integer, the sign of the third component. */
    for(unsigned wi=0;wi<4;++wi)for(uint32_t byte=0;byte<3;++byte){
        const uint32_t ws[]={0,1,2,0x101};
        reset();feed[0]=0x11111111u;feed[1]=0x22222222u;feed[2]=0x40490fdbu;feed[3]=ws[wi];set32(OBJ+0xc8,0xc8c8);
        set8(OBJ+0x25d,byte==0?0:byte==1?1:0x80);set8(OBJ+0x25c,0xff);set8(OBJ+0x25e,0xff);
        px_battle_mid_10882cb4(READER,OBJ,&api);
        e[0]=0;RD(e,0x10801ab4,SCR);RD(e,0x10800504,SCR+0xc);
        if(ws[wi]==1&&byte) { cat(e,"s%x=%x ",SCR+8,0xc0490fdbu,0,0,0,0); }
        cat(e,"c10800fb4(%x,%x,0,0,0,0) ",0xc8c8,SCR,0,0,0,0);CHECK(same(e));
        CHECK(r32(NULL,SCR+8)==((ws[wi]==1&&byte)?0xc0490fdbu:0x40490fdbu));++cases; }
    /* 10889668: six pairs of integers, the byte-selected pair. */
    for(uint32_t k=0;k<6;++k)for(uint32_t zero=0;zero<2;++zero){
        reset();for(uint32_t i=0;i<12;++i) { feed[i]=0x100u+i; }if(zero) { feed[2*k]=0; }
        set8(OBJ+0x73d,k);set8(OBJ+0x73c,5);set8(OBJ+0x73e,5);
        px_battle_mid_10889668(READER,OBJ,&api);
        e[0]=0;for(uint32_t i=0;i<6;++i) { RD(e,0x10800504,SCR+4*i);RD(e,0x10800504,SCR+0x18+4*i); }
        if(!zero) { cat(e,"c1080107c(%x,0,0,0,0,0) ",READER,0,0,0,0,0); }
        cat(e,"s%x=%x ",READER+0x18,feed[2*k+1],0,0,0,0);CHECK(same(e));++cases; }
    /* 108866cc. */
    {
        const uint32_t pairs[][2]={{0,0},{4,9},{9,4},{0,0xffffffffu}};
        for(unsigned i=0;i<4;++i)for(uint32_t slot=0;slot<3;++slot){ reset();set32(CMD+4,pairs[i][0]);set32(CMD+8,pairs[i][1]);set32(CMD+0xc,slot);
            for(uint32_t k=0;k<4;++k) { set32(OBJ+4*k+0x470,0x7000u+k); }feed[0]=0x77;feed[1]=1;feed[2]=2;feed[3]=3;
            px_battle_mid_108866cc(READER,OBJ,CMD,&api);
            e[0]=0;RD(e,0x10800504,SCR+0xc);RD(e,0x10801ab4,SCR+0x10);cat(e,"s%x=%x ",SCR,SCR+0x10,0,0,0,0);cat(e,"c1085419c(%x,%x,%x,%x,%x,0) ",OBJ,0x7000+slot,pairs[i][1]-pairs[i][0],0x77,SCR+0x10,0);
            CHECK(same(e));++cases; }
    }
    /* 10880250: the nodes of the list. */
    for(uint32_t pat=0;pat<64;++pat)for(uint32_t head=0;head<2;++head){
        reset();set8(OBJ+0x19,0x33);set32(LISTG+0x60,head?NODES:0);
        for(uint32_t n=0;n<3;++n){ const uint32_t at=NODES+0x80*n;const uint32_t p=(pat>>(2*n))&3;
            set8(at+0x3b,(p&1)?0x33:0x34);set8(at+0x10,(p&2)?5:0x15);set8(at+0x3a,0x33);set8(at+0x3c,0x33);set8(at+0x11,5);set8(at+0xf,5);
            set32(at+0x18,n==1?0x40000000u:0x01020304u+n);set32(at+4,n<2?NODES+0x80*(n+1):0); }
        px_battle_mid_10880250(OBJ,&api);
        e[0]=0;if(head) for(uint32_t n=0;n<3;++n){ const uint32_t p=(pat>>(2*n))&3;if(p==3) { cat(e,"s%x=%x ",NODES+0x80*n+0x18,(n==1?0x40000000u:0x01020304u+n)|0x40000000u,0,0,0,0); } }
        CHECK(same(e));++cases; }
    /* 108a5378. */
    for(uint32_t len=0;len<4;++len)for(uint32_t at=0;at<5;++at)for(uint32_t wide=0;wide<2;++wide){
        reset();ret_node=len?NODES:0;
        for(uint32_t n=0;n<len;++n) { set16(NODES+0x80*n+0x38,n==at?0x123:0x124+n);set16(NODES+0x80*n+0x3a,0x123);next_of[n]=n+1<len?NODES+0x80*(n+1):0; }
        const uint32_t want=wide?0x10123u:0x123u;
        const uint32_t got=px_battle_mid_108a5378(want,&api);
        e[0]=0;cat(e,"c1084d3c0(1,0,0,0,0,0) ",0,0,0,0,0,0);
        uint32_t result=0;
        for(uint32_t node=ret_node,n=0;node;++n){ if((uint32_t)(0x124+n)!=0&&(n==at&&!wide)) { result=1;break; }
            cat(e,"c1084d370(%x,0,0,0,0,0) ",node,0,0,0,0,0);node=next_of[n]; }
        CHECK(same(e)&&got==result);++cases; }
    /* 108a08f0. */
    {
        const uint32_t firsts[]={0,5,0x17,0x2a,0x47,0x117,0x1ff};
        const uint32_t modes[]={0,1,2,3,4,0x101,0x103};
        for(unsigned mi=0;mi<7;++mi)for(unsigned fi=0;fi<7;++fi)for(uint32_t tab=0;tab<2;++tab)for(uint32_t pat=0;pat<8;++pat)for(uint32_t pick=0;pick<3;++pick){
            const uint32_t mode=modes[mi];
            reset();r_value=firsts[fi];set32(WORD,0x99c0b0a0u);set8(TABLE+0x21,tab?3:0);set8(TABLE+0x20,1);set8(TABLE+0x22,1);set8(TARGET+0x19,0x21);
            set16(TARGET+0xc,0x3456);set8(TARGET+0x153,0x7);set8(TARGET+0x154,0x66);set32(0x1000+8,0x5000);
            cand[0xa0]=(pat&1)?0x105:0x100;cand[0xb0]=(pat&2)?0x206:0x200;cand[0xc0]=(pat&4)?7:0;cand[0x99]=0x55;
            uint32_t n=0;if(pat&1) { ++n; }if(pat&2) { ++n; }if(pat&4) { ++n; }
            rnd=n?(pick<n?pick:n-1):0;
            const uint32_t got=px_battle_mid_108a08f0(0x1000,mode,&api);
            e[0]=0;cat(e,"c1085dc68(1000,%x,0,0,0,0) c108707d4(5000,%x,0,0,0,0) c10874420(%x,11,0,0,0,0) ",mode,0x9000+(mode&0xff),TARGET,0,0,0);
            uint32_t want=firsts[fi]&0xff;
            if(mode!=1&&mode!=3&&want!=0x17&&want!=0x2a&&want!=0x47&&!tab){
                uint32_t list[3],count=0;
                for(uint32_t k=0;k<3;++k){ const uint32_t b=k==0?0xa0:k==1?0xb0:0xc0;
                    cat(e,"c10800b9c(3456,7,0,0,0,0) c10800ba4(%x,0,0,0,0,0) ",b,0,0,0,0,0);
                    const uint32_t c=cand[b]&0xff;if(c) { list[count++]=c; } }
                if(count) { cat(e,"c10800484(%x,0,0,0,0,0) ",count,0,0,0,0,0);want=list[rnd]; }
            }
            CHECK(same(e)&&got==want);++cases; }
    }
    /* 10882338: the case 4c. */
    {
        uint32_t seed=12345;
        for(unsigned it=0;it<1600;++it){
#define NEXT(m) (seed=seed*1103515245u+12345u,(seed>>16)%(m))
            reset();
            const uint32_t sidx=NEXT(2)?3:10,team=NEXT(3)==0?1:NEXT(2)?4:5,start=NEXT(4),n=NEXT(4),flagword=NEXT(3)==0?0:NEXT(2)?1:0x100;
            set32(CTX,TEAM);set32(CTX+4,0x44);set32(CTX+8,OBJ);set32(CTX+0x1c,SLOT);set32(CTX+0x20,OTHER);set8(CTX+0xc2,sidx);
            set32(ARGS,flagword);set8(TEAM+sidx+0x7ec,team);set8(TEAM+sidx+0x7ed,2);
            const uint32_t list=OBJ+28*team+4;set8(list+0x18,3);ret_start=start;
            set8(SLOT+0x19,0x21);set8(OTHER+0x19,0x22);set8(SLOT+0x152,n);
            for(uint32_t i=0;i<n;++i) { set16(SLOT+0x100+14*i+0x1c,0x140+i);score[0x140+i]=NEXT(3)==0?0:NEXT(2)?1:3; }
            uint32_t mc[3];
            for(uint32_t m=0;m<3;++m){ const uint32_t at=MEMBERS+0x400*m;set32(list+4*m,at);set8(at+0x19,0x50+m);mc[m]=NEXT(3);set8(at+0x152,mc[m]);dval[m]=NEXT(3)==0?0:NEXT(2)?1:0x100;
                for(uint32_t i=0;i<mc[m];++i) { set16(at+0x100+14*i+0x1c,0x200+16*m+i);score[0x200+16*m+i]=NEXT(3)==0?0:NEXT(2)?1:3; } }
            const uint32_t got=px_battle_mid_10882338(CTX,ARGS,&api);
            const uint32_t flag=flagword!=0;
            e[0]=0;if(sidx>=10) { cat(e,"c10800394(0,0,0,0,0,0) ",0,0,0,0,0,0); }if(team>=4) { cat(e,"c10800394(0,0,0,0,0,0) ",0,0,0,0,0,0); }
            cat(e,"c1086f7c8(%x,%x,0,0,0,0) ",TEAM,team,0,0,0,0);
            uint32_t mine=0;
            if(n) { uint32_t best=0;for(uint32_t i=0;i<n;++i){ cat(e,"c10854cdc(44,21,22,%x,1,%x) ",0x140+i,flag,0,0,0,0);if(best<score[0x140+i]) { best=score[0x140+i]; } }mine=best!=0; }
            uint32_t want=0;
            for(uint32_t k=start;k<3&&!want;++k){ cat(e,"c10874420(%x,d,0,0,0,0) ",MEMBERS+0x400*k,0,0,0,0,0);if(!dval[k]) { continue; }
                uint32_t best=0;for(uint32_t i=0;i<mc[k];++i){ cat(e,"c10854cdc(44,%x,22,%x,1,%x) ",0x50+k,0x200+16*k+i,flag,0,0,0);if(best<score[0x200+16*k+i]) { best=score[0x200+16*k+i]; } }
                if(mc[k]&&best!=0&&!mine) { want=1; } }
            CHECK(same(e)||(fprintf(stderr,"iteration %u\n",it),0));CHECK(got==want);++cases; }
        /* The entry counts are read again on each pass: a shrinking count reaches the abort helper. */
        for(uint32_t member=0;member<2;++member){
            reset();set32(CTX,TEAM);set32(CTX+4,0x44);set32(CTX+8,OBJ);set32(CTX+0x1c,SLOT);set32(CTX+0x20,OTHER);set8(CTX+0xc2,3);set32(ARGS,1);
            set8(TEAM+3+0x7ec,0);const uint32_t list=OBJ+4;set8(list+0x18,1);set32(list,MEMBERS);set8(MEMBERS+0x19,0x50);dval[0]=1;
            set8(SLOT+0x19,0x21);set8(OTHER+0x19,0x22);
            if(!member) { set8(SLOT+0x152,3);for(uint32_t i=0;i<3;++i) { set16(SLOT+0x100+14*i+0x1c,0x140+i); }hook_at=SLOT+0x152;hook_val=1;hook_on=1;score[0x141]=1; }
            else { set8(MEMBERS+0x152,3);for(uint32_t i=0;i<3;++i) { set16(MEMBERS+0x100+14*i+0x1c,0x200+i);score[0x200+i]=3; }hook_at=MEMBERS+0x152;hook_val=2;hook_on=1; }
            const uint32_t got=px_battle_mid_10882338(CTX,ARGS,&api);
            e[0]=0;cat(e,"c1086f7c8(%x,0,0,0,0,0) ",TEAM,0,0,0,0,0);
            if(!member) { cat(e,"c10854cdc(44,21,22,140,1,1) c10800394(0,0,0,0,0,0) c10854cdc(44,21,22,141,1,1) c10800394(0,0,0,0,0,0) c10854cdc(44,21,22,142,1,1) ",0,0,0,0,0,0);
                cat(e,"c10874420(%x,d,0,0,0,0) ",MEMBERS,0,0,0,0,0); }
            else { cat(e,"c10874420(%x,d,0,0,0,0) c10854cdc(44,50,22,200,1,1) c10854cdc(44,50,22,201,1,1) c10800394(0,0,0,0,0,0) c10854cdc(44,50,22,202,1,1) ",MEMBERS,0,0,0,0,0); }
            CHECK(same(e));CHECK(got==(member?1u:0u));++cases; }
    }
    printf("battle_mid_5: %u cases, all tests passed\n",cases);
    return 0;
}
