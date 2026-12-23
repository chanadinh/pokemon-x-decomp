#include "battle_core_7.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x20000, G=0x2000, P=0x2100, H=0x2200, REC=0x3000, LIST1=0x4000, LIST2=0x4100, LIST3=0x4200, OBJ=0x8000,
       TABLE=0xc000, SRC=0xd000, ENT=0xe000, WRITER=0xf000, VT=0xf800, OWNER=0xf900, OBJ2=0x10000, SECOND=0x11000 };
static uint8_t mem[SIZE], shadow[SIZE];
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void w8(void *u,uint32_t a,uint8_t v) { (void)u;CHECK(a<SIZE);mem[a]=v; }
static void w16(void *u,uint32_t a,uint16_t v) { w8(u,a,(uint8_t)v);w8(u,a+1,(uint8_t)(v>>8)); }
static void w32(void *u,uint32_t a,uint32_t v) { w16(u,a,(uint16_t)v);w16(u,a+2,(uint16_t)(v>>16)); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
/* Expected-memory model: poison, then record each store the function should make. */
static void e8(uint32_t a,uint32_t v) { shadow[a]=(uint8_t)v; }
static void e32(uint32_t a,uint32_t v) { for(int i=0;i<4;++i) shadow[a+i]=(uint8_t)(v>>(8*i)); }
static void snap(void) { memcpy(shadow,mem,sizeof mem); }
static void same(void) { CHECK(memcmp(shadow,mem,sizeof mem)==0); }
struct entry { uint32_t f,a,b,c,d,e; };
static struct entry log_[64]; static unsigned nlog; static unsigned aborts;
static struct entry nexts[4]; static unsigned nnext;
static uint32_t b1c[2], f844, c2cc, kind;
static uint32_t hash(uint32_t f,uint32_t a,uint32_t b) { return (f*2654435761u)^(a*40503u)^(b*9973u)^0x1234u; }
static uint32_t call(void *u,uint32_t f,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e)
{
    (void)u;CHECK(nlog<64);log_[nlog++]=(struct entry){f,a,b,c,d,e};
    if(f==0x1080081c) return REC;
    if(f==0x10800b1c) return b1c[b&1];
    if(f==0x1085f844) return f844;
    if(f==0x1086c2cc) return c2cc;
    if(f==0x5555) return kind;
    return hash(f,a,b);
}
static void abort_battle(void *u) { (void)u;++aborts; }
static void next(void *u,uint32_t f,uint32_t r0,uint32_t r1,uint32_t r2,uint32_t r3)
{ (void)u;CHECK(nnext<4);nexts[nnext++]=(struct entry){f,r0,r1,r2,r3,0}; }
static const struct px_battle_core_7_api api={&memory,NULL,call,abort_battle,next,LIST1,LIST2,LIST3,G};
static void reset(void)
{
    memset(mem,0xa5,sizeof mem);nlog=0;aborts=0;nnext=0;b1c[0]=b1c[1]=0;f844=0;c2cc=0;kind=0;
}
#define LOG(i,F,A,B,C,D,E) do { CHECK(log_[i].f==(F)&&log_[i].a==(A)&&log_[i].b==(B)&&log_[i].c==(C)&&log_[i].d==(D)&&log_[i].e==(E)); } while (0)
static uint32_t rnd(uint32_t *s) { *s=*s*1103515245u+12345u;return *s>>8; }
static int listed(uint32_t v,const uint16_t *l,unsigned n) { for(unsigned i=0;i<n;++i) if(l[i]==v) return 1; return 0; }
int main(void)
{
    unsigned cases=0;
    /* Lists: the entry after the last one must not match. */
    for(uint32_t seed=1;seed<80;++seed){
        uint32_t s=seed;uint16_t a[4],b[4],c[5];reset();
        for(int i=0;i<4;++i){a[i]=(uint16_t)(rnd(&s)%6);b[i]=(uint16_t)(rnd(&s)%6);}
        for(int i=0;i<5;++i)c[i]=(uint16_t)(rnd(&s)%6);
        for(int i=0;i<4;++i){w16(NULL,LIST1+2*i,a[i]);w16(NULL,LIST2+2*i,b[i]);}
        for(int i=0;i<5;++i)w16(NULL,LIST3+2*i,c[i]);
        for(uint32_t v=0;v<7;++v){
            CHECK(px_battle_listed_c808(v,&api)==(uint32_t)listed(v,a,3));
            CHECK(px_battle_listed_c720(v,&api)==(uint32_t)listed(v,b,3));
            CHECK(px_battle_listed_b3e8(v,&api)==(uint32_t)listed(v,c,4));++cases;}
    }
    /* Import tails and accessors. */
    reset();w32(NULL,OBJ+4,P);w32(NULL,P+0x10,H);w32(NULL,OBJ,0x77);w8(NULL,H,0x41);w8(NULL,H+0x10,0x42);snap();
    CHECK(px_battle_import_7e4_of(OBJ,&api)==hash(0x108007e4,H,0));LOG(0,0x108007e4,H,0,0,0,0);
    CHECK(px_battle_import_98c_of(OBJ,&api)==hash(0x1080098c,0x77,0));LOG(1,0x1080098c,0x77,0,0,0,0);same();++cases;
    CHECK(px_battle_byte_10_of_10(OBJ,&memory)==0x42&&px_battle_byte_0_of_10(OBJ,&memory)==0x41);same();
    for(uint32_t v=0;v<0x100;++v){reset();w8(NULL,OBJ+0x1b,(uint8_t)v);w8(NULL,OBJ+0x694,(uint8_t)v);w16(NULL,OBJ+0x150,(uint16_t)(v*257));
        CHECK(px_battle_flag_40_of_1b(OBJ,&memory)==((v>>6)&1)&&px_battle_state_is_3(OBJ,&memory)==(v==3)&&px_battle_half_150(OBJ,&memory)==v*257);++cases;}
    for(uint32_t v=0;v<0x20;++v)CHECK(px_battle_below_12(v)==(v<12));
    CHECK(px_battle_below_12(0xffffffffu)==0&&px_battle_below_12(0x80000000u)==0);
    /* 108568ec. */
    for(uint32_t flag=0;flag<3;++flag)for(uint32_t hold=0;hold<2;++hold)for(uint32_t old=0;old<256;old+=5)for(uint32_t value=0;value<4;++value){
        reset();w8(NULL,G,(uint8_t)flag);w32(NULL,G+0xc,P);w32(NULL,P+0xc,hold?H:0);w8(NULL,REC+0xb7,(uint8_t)old);snap();
        px_battle_set_low_bit_b7(value==3?0x1ff:value,&api);
        if(!hold){CHECK(nlog==0);}
        else{CHECK(nlog==1);LOG(0,0x1080081c,H,0,0,0,0);e8(REC+0xb7,flag?(old&0xfe):((old&0xfe)|(value==3?0x1ff:value)));}
        same();++cases;}
    /* 108759c8: float vector. */
    {const uint32_t special[]={0,0x80000000u,0x3fc00000u,0xbfc00000u,0x7fc00000u,0xffc00000u,0x7f800000u,0xff800000u,1,0x80000001u,0x7f800001u,0xff800001u};
     uint32_t s=7;
     for(unsigned k=0;k<12+300;++k){
        const uint32_t bits=k<12?special[k]:rnd(&s)*0x101u^rnd(&s);
        const int negative=(bits&0x80000000u)&&(bits&0x7fffffffu)!=0&&(bits&0x7fffffffu)<=0x7f800000u;
        for(uint32_t flag=0;flag<2;++flag){
        reset();w32(NULL,OBJ+0x2ac,H);w8(NULL,H+0x1f4,flag?0:0x33);w32(NULL,SRC,bits);w32(NULL,SRC+4,0x11223344u);w32(NULL,SRC+8,0x55667788u);snap();
        px_battle_store_abs_vector(OBJ,SRC,&api);
        e32(H+0x1e4,negative?bits^0x80000000u:bits);e32(H+0x1e8,0x11223344u);e32(H+0x1ec,0x55667788u);if(negative)e8(H+0x1f4,1);
        same();++cases;}}}
    /* 1086c218. */
    reset();w32(NULL,OBJ+0xc,WRITER);snap();CHECK(px_battle_record_35(OBJ,0x11,0x22,&api)==hash(0x1086c22c,WRITER,0x35)&&nlog==1);LOG(0,0x1086c22c,WRITER,0x35,0x11,0x22,0);same();
    /* 1085a18c. */
    for(unsigned mask=0;mask<4;++mask){reset();w32(NULL,OBJ+0x65c,H);b1c[0]=mask&1;b1c[1]=mask>>1;snap();px_battle_reset_pair(OBJ,0x99,&api);
        unsigned n=0;LOG(n,0x10800b1c,H,0,0,0,0);++n;if(mask&1){LOG(n,0x10800864,H,0,0,0,0);++n;}
        LOG(n,0x10800b1c,H,1,0,0,0);++n;if(mask>>1){LOG(n,0x10800864,H,1,0,0,0);++n;}
        LOG(n,0x10800874,H,0x99,1,0,0);++n;LOG(n,0x1080096c,H,0x99,1,0,0);++n;LOG(n,0x10800964,H,0x99,0,0,0);++n;CHECK(nlog==n);same();++cases;}
    /* 10871b10. */
    for(uint32_t seed=1;seed<120;++seed){uint32_t s=seed;
        for(uint32_t idx=0;idx<0x20;++idx){reset();for(uint32_t i=0;i<0x40;++i)w8(NULL,OBJ+0x7ec+i,(uint8_t)(rnd(&s)%5));snap();
            const uint32_t entry=r8(NULL,OBJ+0x7ec+idx);uint32_t expect=0;
            if(entry!=4)for(uint32_t k=0;k<idx;++k)expect+=(r8(NULL,OBJ+0x7ec+k)==entry);
            CHECK(px_battle_prior_equal_count(OBJ,idx,&api)==expect&&aborts==(idx>=0xa));same();++cases;}}
    /* 10871b10 with a wrapped index. */
    reset();for(uint32_t i=0;i<0x300;++i)w8(NULL,OBJ+0x7ec+i,(uint8_t)(i%3));
    {const uint32_t entry=r8(NULL,OBJ+0x7ec+0x101);unsigned count=0;for(uint32_t k=0;k<=0;++k)count+=r8(NULL,OBJ+0x7ec+k)==entry;
     CHECK(px_battle_prior_equal_count(OBJ,0x101,&api)==count);}
    /* 1086dcc0. */
    for(uint32_t seed=1;seed<150;++seed){uint32_t s=seed;reset();uint32_t list[10],value=rnd(&s)%12;
        for(int i=0;i<10;++i){list[i]=rnd(&s)%12;w8(NULL,OBJ+0x7ec+i,(uint8_t)list[i]);}
        w8(NULL,OBJ+0x7ec+10,(uint8_t)value);w8(NULL,SRC+0x4a,(uint8_t)value);snap();
        uint32_t index=10;for(int i=9;i>=0;--i)if(list[i]==value)index=(uint32_t)i;
        px_battle_find_in_list(OBJ,SRC,&api);e8(OBJ+0x815,value);e8(OBJ+0x816,index);same();
        CHECK(nnext==1&&nexts[0].f==0x1086dcf8&&nexts[0].a==OBJ&&nexts[0].b==SRC&&nexts[0].c==index&&nexts[0].d==value);++cases;}
    /* 108683e4, 10871bac, 1084af8c: entry table. */
    for(uint32_t idx=0;idx<0x1a;++idx)for(uint32_t zero=0;zero<2;++zero){
        reset();w32(NULL,OBJ+4,0x1111);w32(NULL,OBJ+8,TABLE);w32(NULL,OBJ+0xc,WRITER);
        for(uint32_t i=0;i<0x20;++i)w32(NULL,TABLE+0x84+4*i,ENT+0x40*i);
        if(zero&&idx<0x18)w32(NULL,TABLE+0x84+4*idx,0);
        w8(NULL,ENT+0x40*idx+0x19,0x37);snap();
        const uint32_t entry=zero&&idx<0x18?0:ENT+0x40*idx;
        const unsigned expect_aborts=(idx>=0x18)+(entry==0);
        px_battle_entry_continue_68(OBJ,idx,0xaa,0xbb,&api);
        CHECK(aborts==expect_aborts&&nnext==1&&nexts[0].f==0x1086844c&&nexts[0].a==OBJ&&nexts[0].b==entry&&nexts[0].c==0xaa&&nexts[0].d==0xbb);
        aborts=0;nnext=0;
        px_battle_entry_continue_71(OBJ,idx,0xcc,&api);
        CHECK(aborts==expect_aborts&&nnext==1&&nexts[0].f==0x10871c0c&&nexts[0].a==0x1111&&nexts[0].b==TABLE&&nexts[0].c==entry&&nexts[0].d==0xcc);
        aborts=0;nlog=0;c2cc=0xa;px_battle_log_entry_slot(OBJ,idx,&api);CHECK(nlog==1&&aborts==0);LOG(0,0x1086c2cc,OBJ+0x120c,0,0,0,0);
        nlog=0;c2cc=3;px_battle_log_entry_slot(OBJ,idx,&api);
        CHECK(aborts==expect_aborts&&nlog==3);LOG(0,0x1086c2cc,OBJ+0x120c,0,0,0,0);LOG(1,0x1086c22c,WRITER,0x38,idx,0,0);
        LOG(2,0x1086b5e0,WRITER,0x6a,0x46b,zero&&idx<0x18?r8(NULL,0x19):0x37,0xffff0000u);same();++cases;}
    /* 10860270. */
    for(uint32_t has8=0;has8<2;++has8)for(uint32_t four=0;four<2;++four)for(uint32_t has_c=0;has_c<2;++has_c)for(uint32_t has_10=0;has_10<2;++has_10){
        reset();w32(NULL,OBJ2+0x80,0x6000);w32(NULL,REC+8,has8?0x31:0);w32(NULL,REC+4,four?0x32:0xffff);
        w32(NULL,REC+0xc,has_c?0x33:0);w32(NULL,REC+0x10,has_10?0x34:0);snap();
        px_battle_clear_target(REC,OBJ2,&api);unsigned n=0;
        if(has8){LOG(n,0x10800b7c,0x6000,0x31,0,0,0);++n;}
        if(four){LOG(n,0x10800b84,0x6000,0x32,0,0,0);++n;}
        if(has_c){LOG(n,0x10801434,0x33,0,0,0,0);++n;LOG(n,0x108001c4,hash(0x10801434,0x33,0),0,0,0,0);++n;}
        if(has_10){LOG(n,0x10801434,0x34,0,0,0,0);++n;LOG(n,0x108001c4,hash(0x10801434,0x34,0),0,0,0,0);++n;}
        CHECK(nlog==n);e32(REC+8,0);e32(REC+4,0xffff);for(int o=0x14;o<0x24;o+=4)e32(REC+o,0);e32(REC+0xc,0);e32(REC+0x10,0);same();++cases;}
    /* 10865118. */
    for(uint32_t idx=0;idx<9;++idx)for(uint32_t pick=0;pick<6;++pick){
        const uint32_t values[6]={0x79,0x78,0x1f9,0x7a,0,0x179};const uint32_t value=values[pick];
        reset();w32(NULL,OBJ+0xc,WRITER);w8(NULL,REC+0x19,0x2c);snap();
        px_battle_set_slot_value(OBJ,REC,idx,value,&api);
        if(idx<6)for(uint32_t i=1;i<6;++i){e32(REC+0x1c+4*i,0);e8(REC+i+0xb4,0);if(i==2){e32(REC+0x40,0);e8(REC+0xbd,0);}}
        e32(REC+0x1c+4*idx,value);e8(REC+idx+0xb4,0);same();
        LOG(0,0x1086c22c,WRITER,0x10,0x2c,idx,value);
        if(idx>=6)CHECK(nlog==1);
        else{uint32_t out=idx;if(idx==5&&(value&7)==1&&(value&0x1f8)==0x78)out=6;CHECK(nlog==2);LOG(1,0x1086c22c,WRITER,0x3c,0x2c,out,0);}
        ++cases;}
    /* 108577b4. */
    for(uint32_t seed=0;seed<64*6;++seed){
        const uint32_t flag=seed&1,kindv=(seed>>1)&1?4:(seed>>2)%4,has=(seed>>3)&1;
        uint32_t s=seed;
        for(uint32_t slots=0;slots<6;++slots){
            if(slots!=seed%6)continue;
            reset();w32(NULL,OBJ,OWNER);w32(NULL,OWNER,VT);w32(NULL,VT+0x44,0x5555);w8(NULL,OWNER+0x877,(uint8_t)flag);kind=kindv;
            for(uint32_t i=0;i<6;++i){const uint32_t rec=ENT+0x100*i;w32(NULL,OBJ+0x798+4*i,(has||i==slots)?rec:0);
                w32(NULL,rec+0xc,0x900+i);w32(NULL,rec+0x3c,rnd(&s)&1);w8(NULL,rec+0x35,0x77);}
            f844=(seed>>4)&1;snap();
            px_battle_clear_idle_35(OBJ,&api);
            unsigned n=0;
            for(uint32_t i=0;i<6;++i){
                const uint32_t rec=ENT+0x100*i;if(!r32(NULL,OBJ+0x798+4*i))continue;
                if(flag){LOG(n,0x5555,OWNER,0,0,0,0);++n;
                    if(kindv==4){if(i!=0)continue;}else if(i&1)continue;}
                LOG(n,0x1085f844,0x900+i,0,0,0,0);++n;
                if(f844==0||r32(NULL,rec+0x3c)!=0)e8(rec+0x35,0);}
            CHECK(nlog==n);same();++cases;}}
    /* 10870900. */
    for(uint32_t packed=0;packed<0x8000;packed+=7){
        const uint32_t f=packed&0x1f,sec=packed>>5&0x1f,th=packed>>10&0x1f;
        reset();snap();uint32_t r=px_battle_combine_packed_3(OBJ,packed,&api);unsigned n=0;uint32_t acc=hash(0x10860c80,OBJ,f);
        LOG(n,0x10860c80,OBJ,f,0,0,0);++n;
        if(sec!=0x12&&sec!=f){LOG(n,0x10860c80,OBJ,sec,0,0,0);++n;const uint32_t t=hash(0x10860c80,OBJ,sec);LOG(n,0x10860b80,acc,t,0,0,0);++n;acc=hash(0x10860b80,acc,t);}
        if(th!=0x12&&th!=f&&th!=sec){LOG(n,0x10860c80,OBJ,th,0,0,0);++n;const uint32_t t=hash(0x10860c80,OBJ,th);LOG(n,0x10860b80,acc,t,0,0,0);++n;acc=hash(0x10860b80,acc,t);}
        CHECK(nlog==n&&r==acc);same();++cases;}
    printf("battle_core_7: %u cases, all tests passed\n",cases);
    return 0;
}
