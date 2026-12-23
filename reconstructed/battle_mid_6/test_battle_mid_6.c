#include "battle_mid_6.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
/* Memory map of the host mock. ENT+0x200*k (k<8) are objects whose word 0 points to the table VT+0x200*k, VT2 is the table a stale-table test swaps in;
 * the method at offset o of table k is the address 0x30000+(k<<12)+o (k=8 for VT2), which the mock answers from mret[o/4][k]. */
enum { READER=0x1000, CMD=0x1200, SCR=0x1400, OBJ=0x2000, ARR=0x3000, ENT=0x4000, VT=0x5000, VT2=0x6000, TBL=0x7000, SLOT=0x8000, MISC=0x9000, SIZE=0x10000 };
#define OBJK(k) ((uint32_t)(ENT+0x200*(k)))
#define METH(k,o) ((uint32_t)(0x30000u+((uint32_t)(k)<<12)+(o)))
static uint8_t mem[SIZE];
static char log_[32768];
static void note(const char *s) { strncat(log_,s,sizeof log_-strlen(log_)-1); }
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void set8(uint32_t a,uint32_t v) { CHECK(a<SIZE);mem[a]=(uint8_t)v; }
static void set16(uint32_t a,uint32_t v) { set8(a,v);set8(a+1,v>>8); }
static void set32(uint32_t a,uint32_t v) { set16(a,v);set16(a+2,v>>16); }
static void w8(void *u,uint32_t a,uint8_t v) { char t[40];(void)u;snprintf(t,sizeof t,"b%x=%x ",a,v);note(t);set8(a,v); }
static void w16(void *u,uint32_t a,uint16_t v) { char t[40];(void)u;snprintf(t,sizeof t,"h%x=%x ",a,v);note(t);set16(a,v); }
static void w32(void *u,uint32_t a,uint32_t v) { char t[40];(void)u;snprintf(t,sizeof t,"s%x=%x ",a,v);note(t);set32(a,v); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
static uint32_t feed[16],fed,found_tab[8],mret[0x80][16],swap_on,r_count,r_handle,r_c34,dval[8],f844[8],hook_on,hook_fn,hook_at,hook_val;
static uint32_t dflt(uint32_t f,uint32_t a) { return 0x2000000u+(a&0xffff)+(f&0xff); }
static uint32_t external(void *u,uint32_t f,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t g)
{
    (void)u;char t[160];snprintf(t,sizeof t,"c%x(%x,%x,%x,%x,%x,%x) ",f,a,b,c,d,e,g);note(t);
    if(hook_on&&f==hook_fn) { set32(hook_at,hook_val);hook_on=0; }
    if(f==0x10800504u||f==0x10801acc) { set32(b,feed[fed++]);return dflt(f,a); }
    if(f==0x10801ab4u) { set32(b,feed[fed++]);set32(b+4,feed[fed++]);set32(b+8,feed[fed++]);return dflt(f,a); }
    if(f==0x10801af4u) { for(uint32_t k=0;k<4;++k) set32(b+4*k,feed[fed++]);return dflt(f,a); }
    if(f>=0x30000u&&f<0x40000u) { const uint32_t k=(f>>12)&0xf,o=f&0xfff;if(swap_on&&o==0x98) set32(a,VT2);return mret[(o>>2)&0x7f][k]; }
    switch(f) {
    case 0x1086e340: return found_tab[c&7];
    case 0x108567f8: return r_count;
    case 0x10854a98: return r_handle;
    case 0x10855c34: return r_c34;
    case 0x10874420: return b==0xd?dval[(a>>4)&7]:0x6e6e;
    case 0x1085f844: return f844[(a>>4)&7];
    case 0x108004e4: return MISC;
    default: return dflt(f,a);
    }
}
static const struct px_battle_mid_6_api api={&memory,NULL,external,SCR};
static void vtable(uint32_t k,uint32_t table,uint32_t tag)
{
    for(uint32_t o=0;o<0x130;o+=4) set32(table+o,METH(tag,o));
    if(k<8) set32(OBJK(k),table);
}
static void reset(void)
{
    memset(mem,0,sizeof mem);log_[0]=0;fed=0;memset(feed,0,sizeof feed);memset(found_tab,0,sizeof found_tab);swap_on=hook_on=0;r_count=r_handle=r_c34=0;
    memset(dval,0,sizeof dval);memset(f844,0,sizeof f844);
    for(uint32_t o=0;o<0x80;++o) for(uint32_t k=0;k<16;++k) mret[o][k]=0x7000000u+(o<<8)+k;
    for(uint32_t k=0;k<8;++k) vtable(k,VT+0x200*k,k);
    vtable(8,VT2,8);
    set32(CMD+0xc,1);
}
static int same(const char *expected) { if(strcmp(log_,expected)){ fprintf(stderr,"log [%s]\nexpected [%s]\n",log_,expected);return 0; } return 1; }
static void ex(char *e,const char *fmt,...) { char t[300];va_list ap;va_start(ap,fmt);vsnprintf(t,sizeof t,fmt,ap);va_end(ap);strcat(e,t); }
static void rd(char *e,uint32_t fn,uint32_t at) { ex(e,"c%x(%x,%x,1,0,0,0) ",fn,READER,at); }
#define RDI(e,at) rd(e,0x10800504u,at)
#define RDV(e,at) rd(e,0x10801ab4u,at)
#define RDF(e,at) rd(e,0x10801acc,at)
static uint32_t flag(uint32_t v) { return v!=0; }
int main(void)
{
    unsigned cases=0;
    char e[30000];
    const uint32_t vals[]={0,1,5,0x7fffffffu,0x80000000u,0xffffffffu,0x100,0x12345678u};
    const uint32_t counts[]={0,1,2,3,0xffffffffu,0x80000000u};

    /* 10881278, 1088777c, 1088434c: the objects found for the first integer (all of them for 1, counted by 108567f8). */
    for(unsigned which=0;which<3;++which)for(unsigned ai=0;ai<5;++ai)for(unsigned bi=0;bi<4;++bi)for(unsigned ci=0;ci<5;++ci)for(unsigned fm=0;fm<8;++fm)for(unsigned am=0;am<8;++am)for(unsigned swap=0;swap<2;++swap)for(unsigned ei=0;ei<3;++ei){
        const uint32_t av[]={0,1,2,7,0xffffffffu},bv[]={0,1,0x80000000u,0xff},cv[]={0xffffffffu,0,1,2,3};
        const uint32_t a=av[ai],b=bv[bi],cnt=cv[ci],ed=ei==0?0:ei==1?1:0x80;
        if(a!=1&&ci>0) continue;
        if(a!=1&&(fm>1||am>1)) continue;
        if(which!=2&&ei>0) continue;
        reset();feed[0]=a;feed[1]=b;r_count=cnt;swap_on=swap;set8(OBJ+0xed,ed);set32(OBJ+0x1ec,0x1ec1ec00u);
        for(uint32_t k=0;k<3;++k) { found_tab[k]=(fm>>k&1)?OBJK(k):0;mret[0x98>>2][k]=(am>>k&1)?(k==2?0x100u:1u):0;set32(OBJK(k)+0xa4,0xa4000000u+k); }
        if(which==0) px_battle_mid_10881278(READER,OBJ,&api); else if(which==1) px_battle_mid_1088777c(READER,OBJ,&api); else px_battle_mid_1088434c(READER,OBJ,&api);
        e[0]=0;RDI(e,SCR);RDI(e,SCR+4);
        int32_t n=1;
        if(a==1) { ex(e,"c108567f8(%x,0,0,0,0,0) ",OBJ);n=(int32_t)cnt; }
        for(int32_t i=0;i<n;++i) {
            ex(e,"c1086e340(%x,%x,%x,0,0,0) ",OBJ,a,i);
            const uint32_t k=(uint32_t)i;if(!(fm>>k&1)) continue;
            ex(e,"c%x(%x,0,0,0,0,0) ",METH(k,0x98),OBJK(k));
            if(!(am>>k&1)) continue;
            const uint32_t t=swap?8:k;
            if(which==0) ex(e,"c%x(%x,%x,0,0,0,0) ",METH(t,0xfc),OBJK(k),flag(b));
            else if(which==1) ex(e,"c%x(%x,%x,0,0,0,0) ",METH(t,0x108),OBJK(k),flag(b));
            else if(ed) ex(e,"c10800a6c(%x,%x,%x,ffffffff,0,0) ",0x1ec1ec00u,0xa4000000u+k,flag(b));
        }
        CHECK(same(e));++cases; }

    /* 108863bc. */
    for(unsigned ai=0;ai<2;++ai)for(unsigned bi=0;bi<8;++bi)for(unsigned ci=0;ci<4;++ci)for(uint32_t found=0;found<2;++found)for(uint32_t ans=0;ans<3;++ans)for(uint32_t swap=0;swap<2;++swap){
        const uint32_t cv[]={0,1,2,0xffffffffu},a=ai?5:0,b=vals[bi],c=cv[ci];
        reset();feed[0]=a;feed[1]=b;feed[2]=c;found_tab[0]=found?OBJK(0):0;swap_on=swap;mret[0x98>>2][0]=ans==0?0:ans==1?1:0x100;set32(OBJK(0)+0x74,0x7474);
        px_battle_mid_108863bc(READER,OBJ,&api);
        e[0]=0;RDI(e,SCR);RDI(e,SCR+4);RDI(e,SCR+8);ex(e,"c1086e340(%x,%x,0,0,0,0) ",OBJ,a);
        if(found) { ex(e,"c%x(%x,0,0,0,0,0) ",METH(0,0x98),OBJK(0));
            if(ans) { const uint32_t t=swap?8:0;ex(e,"c%x(%x,%x,0,0,0,0) c%x(%x,0,0,0,0,0) ",METH(t,0xd0),OBJK(0),b&0xff,METH(t,0xcc),OBJK(0));
                if(c==1) ex(e,"s%x=13 ",OBJK(0)+0x74); } }
        CHECK(same(e));++cases; }

    /* 10882d18, 10887194, 10885f14: a handle applied to every entry of the command's list. */
    for(unsigned which=0;which<3;++which)for(uint32_t index=0;index<3;++index)for(unsigned hi=0;hi<2;++hi)for(unsigned ci=0;ci<6;++ci)for(unsigned bi=0;bi<4;++bi)for(unsigned gm=0;gm<3;++gm){
        const uint32_t bv[]={0,1,5,0x80000000u},count=counts[ci],b=bv[bi],h=hi?0x1234:0,x=which==1?3:2,y=which==0?0:which==1?1:2;
        reset();set32(CMD+0xc,index);feed[0]=0xa0+bi;feed[1]=b;r_handle=h;set32(OBJ+0x1a0,0x1a01a000u);
        for(uint32_t k=0;k<3;++k) { set32(OBJ+4*k+0x324,k==index?count:7);set32(OBJ+4*k+0x34c,ARR+0x40*k); }
        for(uint32_t i=0;i<4;++i) { set32(ARR+0x40*index+4*i,OBJK(i));set32(OBJK(i)+0xb0,gm==0?1:gm==1?0:(i&1)?0:5); }
        if(which==0) px_battle_mid_10882d18(READER,OBJ,CMD,&api); else if(which==1) px_battle_mid_10887194(READER,OBJ,CMD,&api); else px_battle_mid_10885f14(READER,OBJ,CMD,&api);
        e[0]=0;RDI(e,SCR+4);RDI(e,SCR+8);ex(e,"c10854a98(%x,22,%x,0,0,0) ",0x1a01a000u,0xa0+bi);if(!h) ex(e,"c108003a4(0,0,0,0,0,0) ");
        if((int32_t)count>0) for(uint32_t i=0;i<count&&i<4;++i) {
            if(which==2&&(gm==0?0:gm==1?1:(i&1)==1)) continue;
            ex(e,"s%x=%x c1085f5fc(%x,%x,%x,%x,%x,0) ",SCR,flag(b),OBJK(i),h,x,y,flag(b)); }
        CHECK(same(e));++cases; }

    /* 10884f20, 10884fd0: the handle stored in every non-null entry. */
    for(unsigned which=0;which<2;++which)for(uint32_t index=0;index<3;++index)for(unsigned hi=0;hi<2;++hi)for(unsigned ci=0;ci<6;++ci)for(unsigned bi=0;bi<6;++bi){
        const uint32_t count=counts[ci],b=vals[bi],h=hi?0x1234:0;
        reset();set32(CMD+0xc,index);feed[0]=0xa5;feed[1]=b;r_handle=h;set32(OBJ+0x1a0,0x1a01a000u);
        for(uint32_t k=0;k<3;++k) { set32(OBJ+4*k+0x45c,k==index?count:7);set32(OBJ+4*k+0x448,ARR+0x40*k); }
        for(uint32_t i=0;i<4;++i) { set32(ARR+0x40*index+4*i,i==1?0:OBJK(i));set32(OBJK(i)+0x70,0x7070);set8(OBJK(i)+0x6c,0x6c); }
        if(which==0) px_battle_mid_10884f20(READER,OBJ,CMD,&api); else px_battle_mid_10884fd0(READER,OBJ,CMD,&api);
        e[0]=0;RDI(e,SCR);RDI(e,SCR+4);
        if((int32_t)count>0) for(uint32_t i=0;i<count&&i<4;++i) { if(i==1) continue;
            ex(e,"c10854a98(%x,22,a5,0,0,0) ",0x1a01a000u);
            if(h) ex(e,"s%x=%x b%x=%x ",OBJK(i)+0x70,h,OBJK(i)+0x6c,flag(b)); else ex(e,"c108003a4(0,0,0,0,0,0) "); }
        CHECK(same(e));++cases; }

    /* 10885e74 and 10888894: an integer and a vector given to the entries of the list. */
    for(unsigned which=0;which<2;++which)for(uint32_t index=0;index<(which?6u:3u);++index)for(unsigned ci=0;ci<6;++ci)for(unsigned si=0;si<4;++si)for(unsigned vi=0;vi<3;++vi){
        const uint32_t idxv[]={0,1,2,9,10,11},ix=which?idxv[index]:index;
        const uint32_t sp4[]={0,3,10,0x80000000u},sp8[]={0,10,3,5},cmd4=sp4[si],cmd8=sp8[si],count=counts[ci],cof=which?0x2d4:0x324,lof=which?0x2fc:0x34c;
        reset();set32(CMD+4,cmd4);set32(CMD+8,cmd8);set32(CMD+0xc,ix);feed[0]=vals[vi];feed[1]=0x11110001u;feed[2]=0x22220002u;feed[3]=0x33330003u;
        for(uint32_t k=0;k<3;++k) { set32(OBJ+4*k+cof,7);set32(OBJ+4*k+lof,ARR+0x40*k); }
        set32(OBJ+4*ix+cof,count);set32(OBJ+4*ix+lof,ARR+0x40*(ix&3));
        for(uint32_t i=0;i<4;++i) { set32(ARR+0x40*(ix&3)+4*i,i==1?0:OBJK(i)); }
        if(which==0) px_battle_mid_10885e74(READER,OBJ,CMD,&api); else px_battle_mid_10888894(READER,OBJ,CMD,&api);
        e[0]=0;RDI(e,SCR+4);RDV(e,SCR+8);
        if((int32_t)count>0) for(uint32_t i=0;i<count&&i<4;++i) {
            ex(e,"s%x=%x s%x=%x s%x=%x ",SCR+0x14,0x11110001u,SCR+0x18,0x22220002u,SCR+0x1c,0x33330003u);
            if(which&&ix>=10) continue;
            if(i==1) continue;
            ex(e,"s%x=%x c1085419c(%x,%x,%x,%x,%x,0) ",SCR,SCR+0x14,OBJ,OBJK(i),cmd8-cmd4,vals[vi],SCR+0x14); }
        CHECK(same(e));++cases; }
    /* 10888894: the list count is read again on each pass (the first call changes it). */
    for(uint32_t ci=0;ci<5;++ci){ const uint32_t shr[]={0,1,2,3,0xffffffffu};reset();set32(CMD+0xc,0);set32(CMD+8,6);set32(CMD+4,2);feed[0]=9;feed[1]=1;feed[2]=2;feed[3]=3;
        set32(OBJ+0x2d4,3);set32(OBJ+0x2fc,ARR);for(uint32_t i=0;i<3;++i) set32(ARR+4*i,OBJK(i));
        hook_on=1;hook_fn=0x1085419c;hook_at=OBJ+0x2d4;hook_val=shr[ci];
        px_battle_mid_10888894(READER,OBJ,CMD,&api);
        e[0]=0;RDI(e,SCR+4);RDV(e,SCR+8);
        for(uint32_t i=0;i<3;++i) { ex(e,"s%x=1 s%x=2 s%x=3 ",SCR+0x14,SCR+0x18,SCR+0x1c);
            if(i==0||(int32_t)shr[ci]>(int32_t)i) ex(e,"s%x=%x c1085419c(%x,%x,4,9,%x,0) ",SCR,SCR+0x14,OBJ,OBJK(i),SCR+0x14); }
        CHECK(same(e));++cases; }

    /* 10883ba8 and 108873c8: the entries told through +0x88 (gated by the integer and the byte object+0x25d), then +0xc or 10857b60. */
    for(unsigned which=0;which<2;++which)for(uint32_t index=0;index<(which?5u:3u);++index)for(unsigned ci=0;ci<6;++ci)for(unsigned si=0;si<2;++si)for(unsigned gi=0;gi<4;++gi)for(unsigned bm=0;bm<3;++bm){
        const uint32_t idxv[]={0,1,2,9,10},ix=which?idxv[index]:index,cmd4=si?7:3,cmd8=si?0x14:3,span=cmd8-cmd4;
        const uint32_t count=counts[ci],cof=which?0x2d4:0x324,lof=which?0x2fc:0x34c;
        const uint32_t gv[]={0,1,0x100,0x80000000u},g=gv[gi],bv=bm==0?0:bm==1?1:0x80;
        reset();set32(CMD+4,cmd4);set32(CMD+8,cmd8);set32(CMD+0xc,ix);feed[0]=0xaaaa0001u;feed[1]=0xbbbb0002u;feed[2]=0xcccc0003u;feed[3]=g;
        set8(OBJ+0x25d,bv);set32(OBJ+0x194,0x194194u);set32(0x88,0x77088);
        for(uint32_t k=0;k<3;++k) { set32(OBJ+4*k+cof,7);set32(OBJ+4*k+lof,ARR+0x40*k); }
        set32(OBJ+4*ix+cof,count);set32(OBJ+4*ix+lof,ARR+0x40*(ix&3));
        for(uint32_t i=0;i<4;++i) { set32(ARR+0x40*(ix&3)+4*i,i==1?0:OBJK(i)); }
        if(which==0) px_battle_mid_10883ba8(READER,OBJ,CMD,&api); else px_battle_mid_108873c8(READER,OBJ,CMD,&api);
        e[0]=0;RDV(e,SCR+4);RDI(e,SCR+0x10);
        const int gate=g!=0&&bv!=0;
        if((int32_t)count>0) for(uint32_t i=0;i<count&&i<4;++i) {
            if(which&&(ix>=10||i==1)) continue;
            if(gate) { if(i==1) ex(e,"c77088(0,1,0,0,0,0) "); else ex(e,"c%x(%x,1,0,0,0,0) ",METH(i,0x88),OBJK(i)); }
            if(i==1) continue;
            if(span==0) ex(e,"c%x(%x,%x,0,0,0,0) ",METH(i,0xc),OBJK(i),SCR+4);
            else { ex(e,"c%x(%x,0,0,0,0,0) ",METH(i,8),OBJK(i));ex(e,"s%x=%x c10857b60(194194,%x,%x,%x,%x,0) ",SCR,span,OBJK(i),mret[2][i],SCR+4,span); } }
        CHECK(same(e));++cases; }
    /* 108873c8: the count is read again on each pass. */
    for(uint32_t ci=0;ci<5;++ci){ const uint32_t shr[]={0,1,2,3,0xffffffffu};reset();set32(CMD+0xc,0);set32(CMD+8,6);set32(CMD+4,2);feed[3]=0;
        set32(OBJ+0x2d4,3);set32(OBJ+0x2fc,ARR);for(uint32_t i=0;i<3;++i) set32(ARR+4*i,OBJK(i));
        hook_on=1;hook_fn=METH(0,8);hook_at=OBJ+0x2d4;hook_val=shr[ci];
        px_battle_mid_108873c8(READER,OBJ,CMD,&api);
        e[0]=0;RDV(e,SCR+4);RDI(e,SCR+0x10);
        for(uint32_t i=0;i<3;++i) { if(i==0||(int32_t)shr[ci]>(int32_t)i) { ex(e,"c%x(%x,0,0,0,0,0) s%x=4 c10857b60(0,%x,%x,%x,4,0) ",METH(i,8),OBJK(i),SCR,OBJK(i),mret[2][i],SCR+4); } }
        CHECK(same(e));++cases; }

    /* 108837c0. */
    for(uint32_t index=0;index<3;++index)for(unsigned ci=0;ci<6;++ci)for(unsigned ii=0;ii<8;++ii){
        const uint32_t count=counts[ci];
        reset();set32(CMD+0xc,index);feed[0]=0xf0f00001u;feed[1]=vals[ii];feed[2]=0x20020002u;feed[3]=0x30030003u;feed[4]=0xf1f10004u;
        for(uint32_t k=0;k<3;++k) { set32(OBJ+4*k+0x45c,k==index?count:7);set32(OBJ+4*k+0x448,ARR+0x40*k); }
        for(uint32_t i=0;i<4;++i) { set32(ARR+0x40*index+4*i,i==1?0:OBJK(i));set8(OBJK(i)+0x1dc,0x55); }
        px_battle_mid_108837c0(READER,OBJ,CMD,&api);
        e[0]=0;RDF(e,SCR+8);RDI(e,SCR+0x18);RDI(e,SCR+4);RDI(e,SCR+0xc);RDF(e,SCR+0x10);
        if((int32_t)count>0) for(uint32_t i=0;i<count&&i<4;++i) { if(i==1) continue;
            ex(e,"s%x=f0f00001 b%x=%x s%x=20020002 s%x=30030003 s%x=f1f10004 ",OBJK(i)+0x1d8,OBJK(i)+0x1dc,flag(vals[ii]),OBJK(i)+0x1e0,OBJK(i)+0x1e4,OBJK(i)+0x1e8); }
        CHECK(same(e));++cases; }

    /* 1088133c: the first entry of a list given to the entry at object+4*index+0x470. */
    for(uint32_t mi=0;mi<5;++mi)for(uint32_t k=0;k<3;++k)for(unsigned ci=0;ci<4;++ci)for(unsigned fi=0;fi<2;++fi)for(unsigned si=0;si<2;++si){
        const uint32_t mv[]={0,1,2,5,0xffffffffu},cnv[]={0xffffffffu,0,1,2},mode=mv[mi],cnt=cnv[ci],cmd4=si?9:2,cmd8=si?0x30:2;
        reset();set32(CMD+4,cmd4);set32(CMD+8,cmd8);set32(CMD+0xc,2);feed[0]=mode;feed[1]=k;feed[2]=0x13;feed[3]=0x14;feed[4]=0x15;
        for(uint32_t j=0;j<3;++j) { set32(OBJ+4*j+0x2d4,j==k?cnt:3);set32(OBJ+4*j+0x2fc,ARR+0x40*j);set32(OBJ+4*j+0x34c,ARR+0x100+0x40*j);
            set32(ARR+0x40*j,fi?OBJK(3+j):0);set32(ARR+0x100+0x40*j,fi?OBJK(3+j):0);set32(ARR+0x40*j+4,0xe1e1);set32(ARR+0x100+0x40*j+4,0xe2e2); }
        set32(OBJ+4*2+0x470,OBJK(0));set32(OBJK(0)+0x7c,0x7c7c);set32(OBJK(0)+0x84,0x8484);set8(OBJK(0)+0x88,0x88);
        px_battle_mid_1088133c(READER,OBJ,CMD,&api);
        e[0]=0;RDI(e,SCR+0xc);RDI(e,SCR+8);RDV(e,SCR+0x10);
        if(fi&&((mode==0&&(int32_t)cnt>0)||mode==1)) ex(e,"c%x(%x,%x,0,0,0,0) s%x=%x s%x=0 s%x=%x b%x=1 ",METH(0,0x18),OBJK(0),SCR+0x10,OBJK(0)+0x7c,OBJK(3+k),OBJK(0)+0x80,OBJK(0)+0x84,cmd8-cmd4,OBJK(0)+0x88);
        CHECK(same(e));++cases; }

    /* 10882068. */
    for(uint32_t index=0;index<3;++index)for(unsigned ci=0;ci<5;++ci)for(unsigned si=0;si<2;++si)for(unsigned vi=0;vi<8;vi+=3){
        const uint32_t cv[]={0,1,0xff,0x101,0x1234},c34=cv[ci],cmd4=si?9:2,cmd8=si?0x30:2;
        reset();set32(CMD+4,cmd4);set32(CMD+8,cmd8);set32(CMD+0xc,index);feed[0]=0x61;feed[1]=vals[vi];feed[2]=0x71;feed[3]=0x72;feed[4]=0x73;r_c34=c34;
        for(uint32_t j=0;j<3;++j) { set32(OBJ+4*j+0x470,OBJK(j));set8(OBJK(j)+0x78,0x78);set32(OBJK(j)+0x80,0x8080);set32(OBJK(j)+0x84,0x8484);set8(OBJK(j)+0x88,0x88); }
        px_battle_mid_10882068(READER,OBJ,CMD,&api);
        e[0]=0;RDI(e,SCR+4);RDI(e,SCR+0x1c);RDV(e,SCR+0xc);ex(e,"c10855c34(%x,61,0,0,0,0) c%x(%x,%x,0,0,0,0) b%x=%x s%x=%x s%x=%x b%x=1 ",OBJ,METH(index,0x18),OBJK(index),SCR+0xc,
            OBJK(index)+0x78,c34&0xff,OBJK(index)+0x80,vals[vi],OBJK(index)+0x84,cmd8-cmd4,OBJK(index)+0x88);
        CHECK(same(e));++cases; }

    /* 10880748: the six slots (state bits: 1 the method +0xbc answers, 2 the word +0x40 already is the value, 4 1085f844 answers, 8 the word +0x3c is set, 32 present). */
    for(unsigned run=0;run<2400;++run){
        const uint32_t cmd4=run%3==0?0:5,cmd8=run%3==0?0:run%3==1?0x45:2,span=cmd8-cmd4==0?0x28:cmd8-cmd4;
        unsigned st[6];uint32_t x=run*2654435761u+1;
        for(unsigned i=0;i<6;++i) { x=x*1103515245u+12345u;st[i]=(x>>9)&63; }
        if(run<96) { const unsigned slot=run/16;for(unsigned i=0;i<6;++i) st[i]=0;st[slot]=32|(run%16); }
        reset();set32(CMD+4,cmd4);set32(CMD+8,cmd8);set32(CMD+0xc,3);feed[0]=0xdead;set32(OBJ+0x190,TBL);
        for(unsigned i=0;i<6;++i) { const uint32_t s=SLOT+0x100*i;
            set32(TBL+0x798+4*i,(st[i]&32)?s:0);set32(s+4,OBJK(i));set32(s+0xc,0xa000+0x10*i);dval[i]=0x500+i;
            mret[0xbc>>2][i]=(st[i]&1)?0x100:0;set32(s+0x40,(st[i]&2)?0x500+i:0x9999);f844[i]=(st[i]&4)?1:0;set32(s+0x3c,(st[i]&8)?0x3c3c:0);
            set8(s+0x35,0x35);set8(s+0x50,0x50);set32(s+0x48,0x4848);set32(s+0x4c,0x4c4c); }
        { const uint32_t s6=SLOT+0x600;set32(TBL+0x798+24,s6);set32(s6+4,OBJK(6));set32(s6+0xc,0xa060);dval[6]=0x506;f844[6]=0;set32(s6+0x40,0x9999); }
        px_battle_mid_10880748(READER,OBJ,CMD,&api);
        e[0]=0;RDI(e,SCR);
        for(unsigned i=0;i<6;++i) { const uint32_t s=SLOT+0x100*i;if(!(st[i]&32)) continue;
            ex(e,"c10874420(%x,d,0,0,0,0) c10874420(%x,e,0,0,0,0) c%x(%x,0,0,0,0,0) ",0xa000+0x10*i,0xa000+0x10*i,METH(i,0xbc),OBJK(i));
            if(st[i]&1) continue;
            if(st[i]&2) continue;
            ex(e,"c1085f844(%x,0,0,0,0,0) ",0xa000+0x10*i);
            if(!(st[i]&4)||(st[i]&8)) ex(e,"b%x=0 ",s+0x35);
            ex(e,"b%x=1 s%x=%x s%x=%x s%x=5 ",s+0x50,s+0x40,0x500+i,s+0x48,span,s+0x4c); }
        CHECK(same(e));++cases; }

    /* 1089e240. */
    for(uint32_t ri=0;ri<4;++ri)for(unsigned ans=0;ans<3;++ans)for(unsigned hi=0;hi<4;++hi)for(unsigned bi=0;bi<4;++bi)for(unsigned ci=0;ci<3;++ci)for(unsigned tn=0;tn<2;++tn){
        const uint32_t hv[]={0x2a9,0x2a8,0x1a9,0x22a9},bv[]={0,5,0x80,0xff},E=OBJK(ri),P=OBJK(7),Q=OBJK(6);
        const uint32_t cur=ci==0?bv[bi]:ci==1?(0x100|bv[bi]):0x77;
        reset();feed[0]=0x66;r_c34=ri;mret[0x98>>2][ri]=ans==0?0:ans==1?1:0x100;mret[0x20>>2][7]=Q;
        set32(OBJ+4*ri+0x100,tn?0:E);set32(E+0x68,P);set32(E+0x6c,0xab123456u);set16(E+0x138,hv[hi]);set16(E+0x13a,cur);set32(E+0x12c,0xc12c);set8(Q+0x153,bv[bi]);set8(Q+0x154,0x7f);
        px_battle_mid_1089e240(READER,OBJ,&api);
        e[0]=0;RDI(e,SCR);ex(e,"c10855c34(%x,66,0,0,0,0) ",OBJ);
        if(!tn) { ex(e,"c%x(%x,0,0,0,0,0) ",METH(ri,0x98),E);
            if(ans) { ex(e,"c%x(%x,56,0,0,0,0) ",METH(7,0x20),P);
                if(hv[hi]==0x2a9&&cur!=bv[bi]) ex(e,"h%x=%x c108011b4(c12c,%x,0,0,0,0) ",E+0x13a,bv[bi],bv[bi]); } }
        CHECK(same(e));++cases; }

    /* 10886758. */
    for(uint32_t ai=0;ai<4;++ai)for(unsigned bi=0;bi<4;++bi)for(unsigned ci=0;ci<3;++ci)for(uint32_t ans=0;ans<4;++ans)for(unsigned tn=0;tn<3;++tn)for(unsigned wi=0;wi<3;++wi){
        const uint32_t bv[]={8,7,9,0xffffffffu},cv[]={0,1,0x100},wv[]={0,1,3};
        const uint32_t b=bv[bi],c=cv[ci],w=wv[wi];
        reset();feed[0]=ai;feed[1]=b;feed[2]=c;mret[0xf4>>2][5]=ans;set32(OBJ,VT+0x200*5);
        for(uint32_t k=0;k<4;++k) { set32(OBJ+4*k+0x6d0,k==ai?w:0x66);set32(OBJ+4*k+0x118,OBJK(k));set32(OBJK(k)+0xb8,0xb800+k);mret[0x98>>2][k]=(tn==0)?1:(tn==1&&k==w)?0x100:0; }
        px_battle_mid_10886758(READER,OBJ,&api);
        e[0]=0;RDI(e,SCR+4);RDI(e,SCR+0xc);RDI(e,SCR+0x10);ex(e,"s%x=%x ",SCR+4,w);
        uint32_t bb=b;
        if(b==8&&w==0) { ex(e,"c%x(%x,0,0,0,0,0) ",METH(5,0xf4),OBJ);if(ans==1) { bb=9;ex(e,"s%x=9 ",SCR+0xc); } else if(ans==2) { bb=10;ex(e,"s%x=a ",SCR+0xc); } }
        ex(e,"c%x(%x,0,0,0,0,0) ",METH(w,0x98),OBJK(w));
        if(mret[0x98>>2][w]) ex(e,"c10801744(%x,%x,0,0,0,0) c1080174c(%x,%x,0,0,0,0) ",0xb800+w,bb,0xb800+w,flag(c));
        CHECK(same(e));++cases; }

    /* 10885104 and 10885208. */
    for(unsigned which=0;which<2;++which)for(uint32_t index=0;index<3;++index)for(unsigned hs=0;hs<2;++hs)for(unsigned ai=0;ai<8;++ai)for(unsigned bi=0;bi<8;++bi)for(unsigned ci=0;ci<4;++ci)for(unsigned oi=0;oi<3;++oi){
        const uint32_t cvv[]={0,0xff,0x12345,0xffffffffu},ov[]={0,0xffffffffu,0x5a5a5a5au},a=vals[ai],b=vals[bi],c=cvv[ci],off=which?0x14:0x10;
        const uint32_t H=OBJK(index);
        if(hs==0&&(ai>0||bi>0||ci>0)) continue;
        reset();set32(CMD+0xc,index);feed[0]=a;feed[1]=b;feed[2]=c;feed[3]=0x1111;feed[4]=0x2222;feed[5]=0x3333;feed[6]=0x4444;
        for(uint32_t k=0;k<3;++k) set32(OBJ+4*k+0x414,0);
        set32(OBJ+4*index+0x414,hs?H:0);set32(H+4,0x4444);set32(H+8,0x8888);set32(MISC+0x10,0x10101010);set32(MISC+0x14,0x14141414);set32(MISC+off,ov[oi]);
        if(which==0) px_battle_mid_10885104(READER,OBJ,CMD,&api); else px_battle_mid_10885208(READER,OBJ,CMD,&api);
        e[0]=0;for(uint32_t k=0;k<5;++k) ex(e,"s%x=0 ",SCR+4+4*k);
        RDI(e,SCR+0x18);RDI(e,SCR+0x1c);RDI(e,SCR+0x20);ex(e,"c10801af4(%x,%x,10,1,0,0) ",READER,SCR+4);
        if(hs) {
            const uint32_t r1=dflt(0x108004c4,METH(index,0x80)),r2=dflt(0x108004cc,r1),r3=dflt(0x108004d4,0x8888);
            ex(e,"c108004c4(%x,4444,0,0,0,0) c108004cc(%x,%x,0,0,0,0) c108004d4(8888,%x,0,0,0,0) c108004e4(%x,0,0,0,0,0) c108004e4(%x,0,0,0,0,0) ",METH(index,0x80),r1,SCR+4,r2,r3,r3);
            ex(e,"s%x=%x ",MISC+off,(ov[oi]&0xff000000u)|((c&0xff)<<16)|((b&0xff)<<8)|(a&0xff)); }
        CHECK(same(e));++cases; }
    printf("%u cases passed\n",cases);
    return 0;
}
