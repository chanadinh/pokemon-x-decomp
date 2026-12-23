#include "battle_mid_4.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x10000, CTX=0x1000, ARGS=0x1800, TABLE=0x2000, BATTLE=0x3000, SLOT=0x4000, OTHER=0x5000, POKE=0x6000, GLOBAL=0x7000, MEMBERS=0x8000 };
static uint8_t mem[SIZE];
static char log_[4096];
static void note(const char *s) { strncat(log_,s,sizeof log_-strlen(log_)-1); }
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void w8(void *u,uint32_t a,uint8_t v) { (void)u;(void)a;(void)v;CHECK(0); }
static void w16(void *u,uint32_t a,uint16_t v) { (void)u;(void)a;(void)v;CHECK(0); }
static void w32(void *u,uint32_t a,uint32_t v) { (void)u;(void)a;(void)v;CHECK(0); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
static uint32_t shrink,ret_start,prop[8],dval[8],stat_val[16],count_ret,r_800494,match_h,r_8799d8,r_8a08f0,r_854cdc[8],calls_854cdc;
static void set8(uint32_t a,uint32_t v) { mem[a]=(uint8_t)v; }
static void set16(uint32_t a,uint32_t v) { mem[a]=(uint8_t)v;mem[a+1]=(uint8_t)(v>>8); }
static void set32(uint32_t a,uint32_t v) { set16(a,v);set16(a+2,v>>16); }
static uint32_t external(void *u,uint32_t f,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t g)
{
    (void)u;char t[160];snprintf(t,sizeof t,"c%x(%x,%x,%x,%x,%x,%x) ",f,a,b,c,d,e,g);note(t);
    if(shrink&&(f==0x10800494||f==0x10854cdc)) { set8(SLOT+0x152,shrink-1);shrink=0; }
    switch(f) {
    case 0x1085dc68: return a&0xf;
    case 0x108707d4: return POKE;
    case 0x10874420: if(a>=MEMBERS&&a<MEMBERS+0x100) { return dval[(a-MEMBERS)/0x10]; } return stat_val[b&15]+(a==POKE?0:1000);
    case 0x1086f7c8: return ret_start;
    case 0x108007cc: return prop[(a-0x500)&7];
    case 0x10800494: return a==match_h?1u:r_800494;
    case 0x10863d44: return count_ret;
    case 0x108799d8: return r_8799d8;
    case 0x108a08f0: return r_8a08f0;
    case 0x10854cdc: { const uint32_t v=r_854cdc[calls_854cdc<7?calls_854cdc:7];++calls_854cdc;return v; }
    default: return 0x2000000u+(a&0xffff)+(f&0xff);
    }
}
static const struct px_battle_mid_4_api api={&memory,NULL,external,GLOBAL};
static void reset(void)
{
    shrink=0;memset(mem,0,sizeof mem);log_[0]=0;ret_start=count_ret=r_800494=r_8799d8=r_8a08f0=calls_854cdc=0;match_h=0xffffffffu;
    memset(prop,0,sizeof prop);memset(dval,0,sizeof dval);memset(stat_val,0,sizeof stat_val);memset(r_854cdc,0,sizeof r_854cdc);
    set32(CTX,TABLE);set32(CTX+4,0x44);set32(CTX+8,BATTLE);set32(CTX+0x1c,SLOT);set32(CTX+0x20,OTHER);set16(CTX+0xc6,0x1234);
    set32(ARGS,0x15);set32(ARGS+4,0x1ff);set8(SLOT+0x19,0x21);set8(OTHER+0x19,0x22);set8(POKE+0x19,0x23);
}
static int same(const char *expected) { if(strcmp(log_,expected)){ fprintf(stderr,"log [%s]\nexpected [%s]\n",log_,expected);return 0; } return 1; }
#define B "c1085dc68(15,0,0,0,0,0) c108707d4(3000,5,0,0,0,0) "
int main(void)
{
    unsigned cases=0;
    char e[1200],t[200];
    /* caseD_16. */
    for(uint32_t r=0;r<3;++r){ reset();r_800494=r==0?0:r==1?1:0x100;CHECK(px_battle_mid_10880124(CTX,ARGS,&api)==(r?1u:0u)&&same("c10800494(1234,3,0,0,0,0) "));++cases; }
    /* caseD_2e: the battler's item, and the global's handle. */
    for(uint32_t item=0;item<3;++item){ reset();set16(POKE+0x12,item==0?0:item==1?1:0xbeef);set32(GLOBAL+0x5c,0x7a7a);set32(GLOBAL,0x9999);
        const uint32_t got=px_battle_mid_10880140(CTX,ARGS,&api);
        if(!item) { CHECK(same(B)&&got==0); }
        else { snprintf(e,sizeof e,B "c108003ac(7a7a,%x,2,0,0,0) ",item==1?1u:0xbeefu);CHECK(same(e)&&got==0x2000000u+0x7a7a+0xac); }
        ++cases; }
    /* caseD_50: the difference of two values. */
    for(uint32_t key=0;key<16;++key){ reset();set32(ARGS+4,0x300+key);for(unsigned k=0;k<16;++k) { stat_val[k]=100+7*k; }
        const uint32_t got=px_battle_mid_10880188(CTX,ARGS,&api);
        snprintf(e,sizeof e,B "c10874420(6000,%x,0,0,0,0) c10874420(%x,%x,0,0,0,0) ",key,SLOT,key);
        CHECK(same(e)&&got==(uint32_t)(stat_val[key]-(stat_val[key]+1000)));++cases; }
    /* caseD_1e. */
    for(uint32_t wanted=0;wanted<12;++wanted)for(uint32_t count=0;count<12;++count)for(uint32_t hi=0;hi<2;++hi){
        reset();set32(ARGS,hi?0x300+wanted:wanted);count_ret=count;const uint32_t got=px_battle_mid_108801d4(CTX,ARGS,&api);
        const uint32_t want=wanted==5?(count<=5):wanted==9?(count>=9):(count==wanted);
        CHECK(same("c10863d44(44,21,22,1234,0,0) ")&&got==want);++cases; }
    reset();count_ret=0xffffffffu;set32(ARGS,5);CHECK(px_battle_mid_108801d4(CTX,ARGS,&api)==0);set32(ARGS,9);CHECK(px_battle_mid_108801d4(CTX,ARGS,&api)==1);++cases;
    /* caseD_3e. */
    for(uint32_t a1=0;a1<3;++a1)for(uint32_t result=0;result<3;++result){ reset();const uint32_t args1[3]={7,0x107,8},results[3]={7,0x107,8};
        set32(ARGS+4,args1[a1]);r_8a08f0=results[result];const uint32_t got=px_battle_mid_108814f8(CTX,ARGS,&api);
        CHECK(same(B "c108a08f0(1000,15,0,0,0,0) ")&&got==(results[result]==(args1[a1]&0xff)));++cases; }
    /* caseD_38, 34. */
    reset();set8(POKE+0x170,0xab);CHECK(px_battle_mid_10881544(CTX,ARGS,&api)==0xab&&same(B));++cases;
    reset();set16(POKE+0x14,0xabcd);CHECK(px_battle_mid_10881568(CTX,ARGS,&api)==0xabcd&&same(B));++cases;
    /* caseD_5e, 5f, 5d over signed values. */
    {
        const uint32_t vals[]={0,1,5,0x7fffffffu,0x80000000u,0xffffffffu,0xfffffffeu};
        for(unsigned i=0;i<7;++i)for(unsigned j=0;j<7;++j){
            reset();stat_val[8]=vals[i];stat_val[10]=vals[j];
            CHECK(px_battle_mid_108815f0(CTX,ARGS,&api)==((int32_t)vals[i]>(int32_t)vals[j])&&same(B "c10874420(6000,8,0,0,0,0) c10874420(6000,a,0,0,0,0) "));
            reset();stat_val[8]=vals[i];stat_val[10]=vals[j];CHECK(px_battle_mid_1088256c(CTX,ARGS,&api)==(vals[i]!=vals[j]));
            reset();stat_val[8]=vals[i];stat_val[10]=vals[j];CHECK(px_battle_mid_108825b4(CTX,ARGS,&api)==((int32_t)vals[i]<(int32_t)vals[j]));++cases; }
    }
    /* caseD_2b. */
    for(uint32_t r=0;r<3;++r){ reset();r_8799d8=r==0?0:r==1?1:0xff;set32(ARGS,0x9);set32(ARGS+4,0xa);
        CHECK(px_battle_mid_10882324(CTX,ARGS,&api)==(r_8799d8^1)&&same("c108799d8(1000,9,a,0,0,0) "));++cases; }
    /* caseD_5c: a fall-through tail call. */
    reset();CHECK(px_battle_mid_108a535c(CTX,ARGS,&api)==0x200007bu&&same("c1085dc68(15,0,0,0,0,0) c108a5378(3,5,0,0,0,0) "));++cases;
    /* caseD_12: the slot's entries. */
    for(uint32_t n=0;n<5;++n)for(uint32_t hit=0;hit<6;++hit){ reset();set8(SLOT+0x152,n);
        for(uint32_t i=0;i<n;++i) { set16(SLOT+0x100+14*i+0x1c,0x100+i); }
        match_h=0x100+hit;
        const uint32_t got=px_battle_mid_108825fc(CTX,&api);
        const int found=hit<n;e[0]=0;
        for(uint32_t i=0;i<n;++i){ snprintf(t,sizeof t,"c10800494(%x,3,0,0,0,0) ",0x100+i);strcat(e,t);if(i==hit) { break; } }
        CHECK(same(e)&&got==(found?1u:0u));++cases; }
    reset();set8(SLOT+0x152,0);set16(SLOT+0x100+0x1c,0x77);CHECK(px_battle_mid_108825fc(CTX,&api)==0&&log_[0]==0);++cases;
    /* caseD_1b: the members of a team. */
    for(uint32_t a0=9;a0<=0xb;++a0)for(uint32_t team=0;team<5;team+=2)for(uint32_t start=0;start<5;start+=2)for(uint32_t pat=0;pat<64;pat+=5){
        reset();set32(ARGS,a0);set32(CTX,TABLE);const uint32_t slot=a0&0xf;set8(TABLE+slot+0x7ec,team);
        const uint32_t list=BATTLE+28*(team&3)+4;set8(list+0x18,6);
        for(uint32_t i=0;i<6;++i){ set32(list+4*i,MEMBERS+0x10*i);set32(MEMBERS+0x10*i,0x500+i); }
        set8(list+0x18,6);
        for(uint32_t i=0;i<8;++i){ prop[i]=pat>>(i%6)&1;dval[i]=(pat>>((i+2)%6)&1)?9:0; }
        ret_start=start;
        const uint32_t got=px_battle_mid_10880050(CTX,ARGS,&api);
        snprintf(e,sizeof e,"c1085dc68(%x,0,0,0,0,0) ",a0);
        if(slot>=10) { strcat(e,"c10800394(0,0,0,0,0,0) "); }
        if(team>=4) { strcat(e,"c10800394(0,0,0,0,0,0) "); }
        snprintf(t,sizeof t,"c1086f7c8(%x,%x,0,0,0,0) ",TABLE,team);strcat(e,t);
        uint32_t count=0;
        for(uint32_t i=start;i<6;++i){ snprintf(t,sizeof t,"c108007cc(%x,2,0,0,0,0) ",0x500+i);strcat(e,t);
            if(prop[i]==0) { snprintf(t,sizeof t,"c10874420(%x,d,0,0,0,0) ",MEMBERS+0x10*i);strcat(e,t);if(dval[i]!=0) { ++count; } } }
        if(team<4) CHECK(same(e)&&got==count);
        else CHECK(strstr(log_,"c10800394")!=NULL);
        ++cases; }
    /* caseD_4e: the best of the slot's entries against the battler's own. */
    for(uint32_t n=0;n<4;++n)for(uint32_t pat=0;pat<64;++pat)for(uint32_t flag=0;flag<2;++flag){
        reset();set8(SLOT+0x152,n);set32(ARGS+4,flag?0x5:0);set16(POKE+0x160,0x666);
        const uint32_t pool[4]={0,1,2,5};
        for(uint32_t i=0;i<n;++i) { set16(SLOT+0x100+14*i+0x1c,0x300+i);r_854cdc[i]=pool[(pat>>(2*i))&3]; }
        r_854cdc[n]=pool[(pat>>(2*n))&3];
        const uint32_t got=px_battle_mid_10888380(CTX,ARGS,&api);
        uint32_t largest=0;for(uint32_t i=0;i<n;++i) { if(largest<r_854cdc[i]) { largest=r_854cdc[i]; } }
        const uint32_t reached=n==0?0:(largest!=0);
        CHECK(got==(reached<r_854cdc[n]));
        snprintf(e,sizeof e,B);for(uint32_t i=0;i<n;++i){ snprintf(t,sizeof t,"c10854cdc(44,21,22,%x,1,%x) ",0x300+i,flag);strcat(e,t); }
        snprintf(t,sizeof t,"c10854cdc(44,23,22,666,1,%x) ",flag);strcat(e,t);CHECK(same(e));++cases; }
    /* Wider operands: only the low byte of an argument counts, and byte fields have neighbours. */
    reset();set32(ARGS+4,0x3ab);for(unsigned k=0;k<16;++k) { stat_val[k]=100+7*k; }
    CHECK(px_battle_mid_10880188(CTX,ARGS,&api)==(uint32_t)(stat_val[0xb]-(stat_val[0xb]+1000))&&strstr(log_,"c10874420(6000,ab,0,0,0,0) ")!=NULL);++cases;
    reset();set32(ARGS,0x115);count_ret=0x15;CHECK(px_battle_mid_108801d4(CTX,ARGS,&api)==1);++cases;
    reset();set32(ARGS+4,0x117);r_8a08f0=0x17;CHECK(px_battle_mid_108814f8(CTX,ARGS,&api)==1);++cases;
    reset();set8(POKE+0x170,0xab);set8(POKE+0x171,0xff);CHECK(px_battle_mid_10881544(CTX,ARGS,&api)==0xab);++cases;
    /* The entry count is read again on each pass: a count that shrinks mid-loop reaches the abort helper. */
    reset();set8(SLOT+0x152,3);set8(SLOT+0x153,0xff);for(uint32_t i=0;i<3;++i) { set16(SLOT+0x100+14*i+0x1c,0x100+i); }
    shrink=2;CHECK(px_battle_mid_108825fc(CTX,&api)==0);
    CHECK(same("c10800494(100,3,0,0,0,0) c10800394(0,0,0,0,0,0) c10800494(101,3,0,0,0,0) c10800394(0,0,0,0,0,0) c10800494(102,3,0,0,0,0) "));++cases;
    reset();set8(SLOT+0x152,3);for(uint32_t i=0;i<3;++i) { set16(SLOT+0x100+14*i+0x1c,0x300+i);r_854cdc[i]=1+i; }
    set16(POKE+0x160,0x666);r_854cdc[3]=9;shrink=2;
    CHECK(px_battle_mid_10888380(CTX,ARGS,&api)==1);
    snprintf(e,sizeof e,B "c10854cdc(44,21,22,300,1,1) c10800394(0,0,0,0,0,0) c10854cdc(44,21,22,301,1,1) c10800394(0,0,0,0,0,0) c10854cdc(44,21,22,302,1,1) c10854cdc(44,23,22,666,1,1) ");
    CHECK(same(e));++cases;
    printf("battle_mid_4: %u cases, all tests passed\n",cases);
    return 0;
}
