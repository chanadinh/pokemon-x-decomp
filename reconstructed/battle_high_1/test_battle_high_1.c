#include "battle_high_1.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x20000, BOUNDS=0x2300, OBJ=0x8000, VT=0x9000, VT2=0x9400, C1=0xa000, C2=0xa400, C3=0xa800, CV=0xac00,
       OTHER=0xb000, HOLD=0xb800, STATE=0x10400, REC=0xc000, REC2=0xc400, EX=0xc800, TBL=0x12000, BUF=0xd000, PARTNER=0xd400,
       PV=0xd800, FN=0x10a00000 };
static uint8_t mem[SIZE], shadow[SIZE];
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static void w8(void *u,uint32_t a,uint8_t v) { (void)u;CHECK(a<SIZE);mem[a]=v; }
static void w16(void *u,uint32_t a,uint16_t v) { w8(u,a,(uint8_t)v);w8(u,a+1,(uint8_t)(v>>8)); }
static void w32(void *u,uint32_t a,uint32_t v) { w16(u,a,(uint16_t)v);w16(u,a+2,(uint16_t)(v>>16)); }
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
/* Expected-memory model: snapshot, then record each store the function should make. */
static void e8(uint32_t a,uint32_t v) { shadow[a]=(uint8_t)v; }
static void e16(uint32_t a,uint32_t v) { shadow[a]=(uint8_t)v;shadow[a+1]=(uint8_t)(v>>8); }
static void e32(uint32_t a,uint32_t v) { for(int i=0;i<4;++i) shadow[a+i]=(uint8_t)(v>>(8*i)); }
static void snap(void) { memcpy(shadow,mem,sizeof mem); }
#define same() CHECK(memcmp(shadow,mem,sizeof mem)==0)
struct entry { uint32_t f,a,b,c,d,e; };
static struct entry log_[64]; static unsigned nlog; static unsigned aborts;
static struct { uint32_t f,v; } rets[8]; static unsigned nrets;
static uint32_t hash(uint32_t f,uint32_t a,uint32_t b) { return (f*2654435761u)^(a*40503u)^(b*9973u)^0x1234u; }
static void setret(uint32_t f,uint32_t v) { rets[nrets].f=f;rets[nrets].v=v;++nrets; }
static uint32_t call(void *u,uint32_t f,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e)
{
    (void)u;CHECK(nlog<64);log_[nlog++]=(struct entry){f,a,b,c,d,e};
    for(unsigned i=0;i<nrets;++i) if(rets[i].f==f) return rets[i].v;
    return hash(f,a,b);
}
static void abort_battle(void *u) { (void)u;++aborts; }
static const struct px_battle_high_1_api api={&memory,NULL,call,abort_battle,0x108db930u,0x108db898u,BOUNDS};
static void reset(void) { memset(mem,0xa5,sizeof mem);nlog=0;aborts=0;nrets=0; }
#define LOG(i,F,A,B,C,D,E) do { CHECK(log_[i].f==(F)&&log_[i].a==(A)&&log_[i].b==(B)&&log_[i].c==(C)&&log_[i].d==(D)&&log_[i].e==(E)); } while (0)
static uint32_t rnd(uint32_t *s) { *s=*s*1103515245u+12345u;return *s>>8; }
/* Give the object at `obj` a method table at `vt` whose method at offset o is the address FN+o. */
static void table(uint32_t obj,uint32_t vt) { w32(NULL,obj,vt);for(uint32_t o=0;o<0x140;o+=4) w32(NULL,vt+o,FN+o); }

int main(void)
{
    unsigned cases=0;
    /* 108c6d24: base initialiser, then a self pointer at +0x48. */
    reset();snap();
    CHECK(px_battle_high_init_self_pointer(OBJ,&api)==hash(0x10801cac,OBJ,0)&&nlog==1);LOG(0,0x10801cac,OBJ,0,0,0,0);e32(OBJ+0x48,OBJ);same();++cases;
    reset();setret(0x10801cac,0x77);snap();CHECK(px_battle_high_init_self_pointer(OBJ,&api)==0x77);e32(OBJ+0x48,OBJ);same();++cases;
    /* 108c6d4c: two calls, the second with the first's result. */
    reset();snap();
    {const uint32_t first=hash(0x1080066c,OBJ,0);CHECK(px_battle_high_call_066c_then_01c4(OBJ,&api)==hash(0x108001c4,first,0)&&nlog==2);
     LOG(0,0x1080066c,OBJ,0,0,0,0);LOG(1,0x108001c4,first,0,0,0,0);same();++cases;}
    /* 108c6d9c and 108c6d64: reset the table word and free the buffer at +0x14. */
    for(uint32_t seed=0;seed<4;++seed){
        const uint32_t buffer=seed&1?0:0xd000+seed*0x10;
        for(int which=0;which<2;++which){
            reset();w32(NULL,OBJ,0x1111);w32(NULL,OBJ+0x14,buffer);snap();
            const uint32_t result=which?px_battle_high_reset_table_free_buffer_delete(OBJ,&api):px_battle_high_reset_table_free_buffer(OBJ,&api);
            unsigned n=0;e32(OBJ,0x108db930u);
            if(buffer){LOG(n,0x10800234,buffer,0,0,0,0);++n;e32(OBJ+0x14,0);}
            if(which){LOG(n,0x108001c4,OBJ,0,0,0,0);++n;CHECK(result==hash(0x108001c4,OBJ,0));}else CHECK(result==OBJ);
            CHECK(nlog==n);same();++cases;}}
    /* 108ccebc, 108cc8a4, 108ccb84, 108ccf20: release up to three children (method +4). */
    for(uint32_t mask=0;mask<8;++mask)for(int which=0;which<4;++which){
        reset();const uint32_t offs[3]={0x34,0x38,0x3c};const uint32_t kids[3]={C1,C2,C3};
        w32(NULL,OBJ,0x2222);
        for(int i=0;i<3;++i){w32(NULL,OBJ+offs[i],(mask>>i)&1?kids[i]:0);w32(NULL,kids[i],CV+0x40*i);w32(NULL,CV+0x40*i+4,0x10900000u+0x10u*(uint32_t)i);}
        setret(0x10900020u,0x4242);snap();
        uint32_t result;
        switch(which){case 0:result=px_battle_high_reset_table_release_children(OBJ,&api);break;case 1:result=px_battle_high_release_children_a(OBJ,&api);break;
            case 2:result=px_battle_high_release_children_b(OBJ,&api);break;default:result=px_battle_high_release_children_c(OBJ,&api);}
        unsigned n=0;if(which==0){e32(OBJ,0x108db898u);CHECK(result==OBJ);}else CHECK(result==((mask&4)?0x4242u:0));
        for(int i=0;i<3;++i)if((mask>>i)&1){LOG(n,0x10900000u+0x10u*(uint32_t)i,kids[i],0,0,0,0);++n;}
        CHECK(nlog==n);same();++cases;}
    /* 108c9e58: clear a word and a byte. */
    reset();snap();CHECK(px_battle_high_clear_word_and_byte(OBJ,&memory)==OBJ);e32(OBJ,0);e8(OBJ+4,0);same();++cases;
    /* 108c8440: byte +5 nonzero. */
    for(uint32_t v=0;v<256;v+=1){reset();w8(NULL,OBJ+5,(uint8_t)v);w8(NULL,OBJ+4,(uint8_t)(v?0:7));w8(NULL,OBJ+6,(uint8_t)(v?0:9));snap();
        CHECK(px_battle_high_byte_5_nonzero(OBJ,&memory)==(v!=0));same();++cases;}
    /* 108c758c: slot +0x838 of 56-byte entries empty. */
    for(uint32_t idx=0;idx<10;++idx)for(uint32_t kind=0;kind<5;++kind){
        const uint32_t vals[5]={0,1,0x100,0x01000000u,0x80000000u};
        reset();for(uint32_t k=0;k<10;++k)w32(NULL,OBJ+k*56+0x838,k==idx?vals[kind]:0x55u);snap();
        CHECK(px_battle_high_slot_838_empty(OBJ,idx,&memory)==(vals[kind]==0));same();++cases;}
    /* 108c7424: an address in a pool reached through two words. */
    for(uint32_t base=0;base<4;++base){
        const uint32_t bases[4]={0,0x1000,0xfffe0000u,0x7fffffffu};
        reset();setret(0x1080019c,HOLD);w32(NULL,HOLD+0x1c,PV);w32(NULL,PV,bases[base]);snap();
        CHECK(px_battle_high_pool_address(OBJ,&api)==bases[base]+0x129a8u&&nlog==1);LOG(0,0x1080019c,OBJ,0,0,0,0);same();++cases;}
    /* 108c8f08: kind of the other object is 1 or 3. */
    for(uint32_t other=0;other<2;++other)for(uint32_t value=0;value<6;++value){
        reset();table(OBJ,VT);w32(NULL,OBJ+0xc,other?OTHER:0);setret(FN+0x5c,value);snap();
        CHECK(px_battle_high_kind_is_1_or_3(OBJ,&api)==(other&&(value==1||value==3)));
        const unsigned expect_calls=!other?0:value==1?1:2;CHECK(nlog==expect_calls);
        for(unsigned i=0;i<nlog;++i){LOG(i,FN+0x5c,OBJ,0,0,0,0);}
        same();++cases;}
    /* 108c8f94: kind is not 4. */
    for(uint32_t value=0;value<8;++value){reset();table(OBJ,VT);setret(FN+0x60,value);snap();
        CHECK(px_battle_high_kind_not_4(OBJ,&api)==(value!=4)&&nlog==1);LOG(0,FN+0x60,OBJ,0,0,0,0);same();++cases;}
    /* 108c8760: virtual test and two flag bytes. */
    for(uint32_t v=0;v<3;++v)for(uint32_t b4e=0;b4e<3;++b4e)for(uint32_t b15=0;b15<3;++b15){
        reset();table(OBJ,VT);setret(FN+0x98,v==2?0x100u:v);w8(NULL,OBJ+0x4e,(uint8_t)(b4e==2?0x80:b4e));w8(NULL,OBJ+0x15a,(uint8_t)(b15==2?0x40:b15));snap();
        CHECK(px_battle_high_both_flags_set(OBJ,&api)==(v&&b4e&&b15)&&nlog==1);LOG(0,FN+0x98,OBJ,0,0,0,0);same();++cases;}
    /* 108c75e0: bit 0 of the virtual result against bit 0 of the other object's byte +0x815. */
    for(uint32_t v=0;v<4;++v)for(uint32_t b=0;b<6;++b){
        reset();table(OBJ,VT);w32(NULL,OBJ+0xc,OTHER);setret(FN+0x110,v);w8(NULL,OTHER+0x815,(uint8_t)(b==5?0xff:b));snap();
        CHECK(px_battle_high_flags_match_815(OBJ,&api)==(((b==5?0xffu:b)&1)==(v&1))&&nlog==1);LOG(0,FN+0x110,OBJ,0,0,0,0);same();++cases;}
    /* 108c7638: flag byte of the other object chosen by the virtual result (abort from 4 up). */
    for(uint32_t index=0;index<7;++index)for(uint32_t flags=0;flags<16;++flags){
        reset();table(OBJ,VT);w32(NULL,OBJ+0xc,OTHER);setret(FN+0x5c,index==6?0x104u:index);
        for(uint32_t k=0;k<4;++k){w8(NULL,OTHER+0x84+k,(uint8_t)((flags>>k)&1?0x80+k:0));}
        snap();
        aborts=0;const uint32_t got=px_battle_high_flag_by_index_84(OBJ,&api);
        if(index<4)CHECK(got==((flags>>index)&1)&&aborts==0);else CHECK(got==1&&aborts==1);
        CHECK(nlog==1);LOG(0,FN+0x5c,OBJ,0,0,0,0);same();++cases;}
    /* 108c924c: the value when the other object exists and the virtual test holds, else its bit 0. */
    for(uint32_t other=0;other<2;++other)for(uint32_t v=0;v<3;++v)for(uint32_t value=0;value<5;++value){
        const uint32_t values[5]={0,1,2,3,0x1234567u};
        reset();table(OBJ,VT);w32(NULL,OBJ+0xc,other?OTHER:0);setret(FN+0x54,v);snap();
        const uint32_t got=px_battle_high_select_flag_or_value(OBJ,values[value],&api);
        CHECK(got==((other&&v)?values[value]:(values[value]&1)));CHECK(nlog==(unsigned)other);if(other)LOG(0,FN+0x54,OBJ,0,0,0,0);same();++cases;}
    /* 108c8e4c: a byte limit against a virtual result chosen by a flag byte. */
    for(uint32_t index=0;index<8;++index)for(uint32_t flag=0;flag<3;++flag)for(uint32_t limit=0;limit<4;++limit){
        const uint32_t limits[4]={0x43,0x41,0x42,0x143};const uint32_t values[3]={0,1,0x80};
        reset();w32(NULL,OBJ+4,PARTNER);table(PARTNER,PV);
        for(uint32_t k=0;k<8;++k){w8(NULL,OBJ+8+5*k,(uint8_t)(k==index?values[flag]:0x33));w8(NULL,OBJ+8+5*k+2,(uint8_t)(k==index?0x42:0x11));w8(NULL,OBJ+8+5*k+1,0xfe);w8(NULL,OBJ+8+5*k+3,0xfd);w8(NULL,OBJ+8+5*k+4,0xfc);}
        setret(FN+0x94,limits[limit]);setret(FN+0x98,limits[(limit+1)%4]);snap();
        aborts=0;const uint32_t got=px_battle_high_limit_below_virtual(OBJ,index,&api);
        const uint32_t used=flag==0?limits[limit]:limits[(limit+1)%4];
        CHECK(got==(0x42<used)&&aborts==(index>=6)&&nlog==1);LOG(0,FN+(flag==0?0x94:0x98),PARTNER,0,0,0,0);same();++cases;}
    /* 108c4e70: kind 5 condition. */
    for(uint32_t kind=0;kind<8;++kind)for(uint32_t first=0;first<3;++first)for(uint32_t second=0;second<3;++second){
        reset();w8(NULL,OBJ+0x3b,0x6c);setret(0x1084c5a8,first==0?0:first==1?1:0x100u);setret(0x108007a4,second==0?0:second==1?1:0x100u);snap();
        const uint32_t got=px_battle_high_condition_kind_5(OBJ,0x11,kind,0x33,0x44,0x55,&api);unsigned n=0;uint32_t expect=0;
        if(kind==5){LOG(n,0x1084c5a8,0x6c,0x55,0,0,0);++n;if(first==0){LOG(n,0x108007a4,0x44,0,0,0,0);++n;expect=second!=0;}}
        CHECK(got==expect&&nlog==n);same();++cases;}
    /* 108c45d0: kind 2 condition. */
    for(uint32_t kind=0;kind<4;++kind)for(uint32_t e=0;e<7;++e)for(uint32_t same_value=0;same_value<2;++same_value){
        const uint32_t evals[7]={0,1,2,3,4,0xffffffffu,0x80000000u};
        reset();w8(NULL,OBJ+0x3b,0x5d);setret(0x1084bfc0,same_value?0x66:0x67);snap();
        const uint32_t got=px_battle_high_condition_kind_2(OBJ,0x11,kind,0x33,evals[e],0x66,&api);
        CHECK(got==(kind==2&&!same_value&&evals[e]<=3)&&nlog==(kind==2));if(kind==2)LOG(0,0x1084bfc0,0x5d,0x11,2,0x33,0);same();++cases;}
    /* 108c7924: side code. */
    for(uint32_t flag=0;flag<4;++flag)for(uint32_t value=0;value<5;++value)for(uint32_t answer=0;answer<2;++answer){
        const uint32_t values[5]={0,1,2,3,0x80};
        reset();w8(NULL,OBJ+0x815,(uint8_t)(flag==3?0xf3:flag));setret(0x10870368,answer?5:0);snap();
        const uint32_t base=((flag==3?0xf3u:flag)&1)^1;const uint32_t cand=(base+((values[value]&1)<<1))&0xff;
        const uint32_t got=px_battle_high_side_code(OBJ,values[value],&api);
        CHECK(got==(values[value]&&answer?cand:base)&&nlog==(values[value]!=0));if(values[value])LOG(0,0x10870368,OBJ,cand,0,0,0);same();++cases;}
    /* 108c9b28: search backwards from the cursor through the ring of 8-byte entries. */
    for(uint32_t seed=1;seed<1200;++seed){
        uint32_t s=seed;uint32_t n=0x190;uint32_t key[0x190],flag[0x190],val[0x190];reset();
        const uint32_t kind=seed%6;
        uint32_t cursor=kind==5?0x190+rnd(&s)%0x50:rnd(&s)%0x190;
        if(kind==0)cursor=0;
        if(kind==1)cursor=0x18f;
        const uint32_t zero=rnd(&s)%0x190;
        for(uint32_t i=0;i<n;++i){key[i]=rnd(&s)%9;flag[i]=rnd(&s)%3?(1+rnd(&s)%3):0;val[i]=1+rnd(&s)%0xffff;
            if(i==zero&&seed%3==0)val[i]=0;
            w32(NULL,TBL+8*i+4,key[i]);w16(NULL,TBL+8*i+8,(uint16_t)val[i]);w8(NULL,TBL+8*i+0xb,(uint8_t)flag[i]);
            if(seed%5==0&&i==(cursor+0x18f)%0x190)w16(NULL,TBL+8*i+8,0);}
        w32(NULL,TBL,cursor);w32(NULL,TBL+8*0x190+4,3);w16(NULL,TBL+8*0x190+8,0x1234);w8(NULL,TBL+8*0x190+0xb,1);
        if(kind==5){for(uint32_t i=0;i<n;++i)if(val[i]==0)w16(NULL,TBL+8*i+8,1);w16(NULL,TBL+8*0x18f+8,0);}
        snap();
        for(uint32_t k=0;k<11;++k){
            /* reference walk */
            uint32_t expect=0;int idx=(int)cursor;
            for(;;){idx-=1;if(idx<0)idx=0x18f;if((uint32_t)idx==cursor)break;
                uint32_t v=(uint32_t)shadow[TBL+8*(uint32_t)idx+8]|(uint32_t)shadow[TBL+8*(uint32_t)idx+9]<<8;
                if(v==0)break;
                if(shadow[TBL+8*(uint32_t)idx+0xb]==0)continue;
                {const uint32_t at=TBL+8*(uint32_t)idx+4;
                    const uint32_t kv=(uint32_t)shadow[at]|(uint32_t)shadow[at+1]<<8|(uint32_t)shadow[at+2]<<16|(uint32_t)shadow[at+3]<<24;
                    if(kv==(k<9?k:0x1000+k)){expect=v;break;}}}
            CHECK(px_battle_high_find_recent_entry(TBL,k<9?k:0x1000+k,&memory)==expect);same();++cases;}
    }
    /* Forwarding helpers. */
    reset();w32(NULL,OBJ+0xc,0x1234);snap();
    CHECK(px_battle_high_halfword_of_79b0(OBJ,&api)==(hash(0x108c79b0,0x1234,0)&0xffff)&&nlog==1);LOG(0,0x108c79b0,0x1234,0,0,0,0);same();++cases;
    reset();w32(NULL,OBJ+0xc,0x1234);setret(0x108c79b0,0x1abcdef);snap();CHECK(px_battle_high_halfword_of_79b0(OBJ,&api)==0xcdef);++cases;
    reset();w32(NULL,OBJ+0xc,0x1234);w32(NULL,OBJ+0x14,0x5678);snap();
    {const uint32_t first=hash(0x108c82f4,0x1234,0);CHECK(px_battle_high_forward_82f4_to_6670(OBJ,&api)==hash(0x10856670,0x5678,first)&&nlog==2);
     LOG(0,0x108c82f4,0x1234,0,0,0,0);LOG(1,0x10856670,0x5678,first,0,0,0);same();++cases;}
    reset();table(OBJ,VT);w32(NULL,OBJ+0x14,0x5678);setret(FN+0x110,0x99);snap();
    CHECK(px_battle_high_forward_vcall_110_to_707d0(OBJ,&api)==hash(0x108707d0,0x5678,0x99)&&nlog==2);LOG(0,FN+0x110,OBJ,0,0,0,0);LOG(1,0x108707d0,0x5678,0x99,0,0,0);same();++cases;
    reset();table(OBJ,VT);w32(NULL,OBJ+0xc,0x1234);setret(FN+0x5c,0x98);snap();
    CHECK(px_battle_high_forward_vcall_5c_to_f7c4(OBJ,&api)==hash(0x1086f7c4,0x1234,0x98)&&nlog==2);LOG(0,FN+0x5c,OBJ,0,0,0,0);LOG(1,0x1086f7c4,0x1234,0x98,0,0,0);same();++cases;
    /* 108c8288 and 108c825c: adjust the result of 1086f7c8 when the kind byte is 3; the second falls into the first. */
    for(uint32_t kind=0;kind<6;++kind)for(uint32_t result=0;result<6;++result){
        const uint32_t results[6]={0,0xfd,0xfe,0xff,0x100,0x12345u};
        reset();w32(NULL,OBJ+0x10,STATE);w8(NULL,STATE+1,(uint8_t)kind);w8(NULL,STATE,0x77);setret(0x1086f7c8,results[result]);snap();
        const uint32_t expect=kind==3?(results[result]+2)&0xff:results[result];
        CHECK(px_battle_high_adjust_f7c8_by_kind_3(OBJ,&api)==expect&&nlog==1);LOG(0,0x1086f7c8,OBJ,0,0,0,0);same();++cases;
        reset();table(OBJ,VT);w32(NULL,OBJ+0xc,OTHER);w32(NULL,OTHER+0x10,STATE);w8(NULL,STATE+1,(uint8_t)kind);w32(NULL,OBJ+0x10,0xdead);
        setret(0x1086f7c8,results[result]);snap();
        CHECK(px_battle_high_forward_vcall_5c_to_8288(OBJ,&api)==expect&&nlog==2);LOG(0,FN+0x5c,OBJ,0,0,0,0);LOG(1,0x1086f7c8,OTHER,0,0,0,0);same();++cases;}
    /* 108c5df4: forward when the virtual test passes and the target exists. */
    for(uint32_t v=0;v<3;++v)for(uint32_t target=0;target<2;++target){
        reset();table(OBJ,VT);w32(NULL,OBJ+0xb0,target?0x3333:0);w32(NULL,OBJ+0x68,OTHER);w32(NULL,OTHER+0x7c,0x4444);w32(NULL,OTHER+0x7c+0x174,0x5555);
        w32(NULL,OTHER+0x174,0x6666);w32(NULL,OTHER,0x7777);setret(FN+0x98,v==2?0x100u:v);snap();
        const uint32_t got=px_battle_high_forward_when_active(OBJ,&api);
        if(v==0){CHECK(got==0&&nlog==1);}
        else if(!target){CHECK(got==(v==2?0x100u:v)&&nlog==1);}
        else{CHECK(got==hash(0x10801d14,0x3333,0x4444)&&nlog==2);LOG(1,0x10801d14,0x3333,0x4444,0x5555,0,0);}
        LOG(0,FN+0x98,OBJ,0,0,0,0);same();++cases;}
    /* 108c5cc8: clear byte +0x64 and call 10800a74 when the virtual test passes and the byte is set. */
    for(uint32_t v=0;v<3;++v)for(uint32_t flag=0;flag<3;++flag){
        reset();table(OBJ,VT);w32(NULL,OBJ+0x68,OTHER);w32(NULL,OTHER+0x1ec,0x8888);w32(NULL,OBJ+0xa4,0x9999);w8(NULL,OBJ+0x64,(uint8_t)(flag==2?0x80:flag));
        setret(FN+0x98,v==2?0x100u:v);snap();
        CHECK(px_battle_high_clear_flag_64_when_active(OBJ,&api)==0);
        LOG(0,FN+0x98,OBJ,0,0,0,0);
        if(v&&flag){CHECK(nlog==2);LOG(1,0x10800a74,0x8888,0x9999,0,0,0);e8(OBJ+0x64,0);}else CHECK(nlog==1);
        same();++cases;}
    /* 108bc73c, 108bc710 and 108c78c0. */
    reset();w8(NULL,OBJ+0x19,0xf1);snap();CHECK(px_battle_high_byte_19_tail_4(OBJ,&api)==hash(0x10880264,0xf1,4)&&nlog==1);LOG(0,0x10880264,0xf1,4,0,0,0);same();++cases;
    for(uint32_t r=0;r<3;++r){reset();w8(NULL,OBJ+0x19,0xf1);setret(0x1087c024,r==0?0:r==1?1:0x100u);snap();
        const uint32_t got=px_battle_high_check_then_forward(OBJ,&api);LOG(0,0x1087c024,0xf1,4,0,0,0);
        if(r==0){CHECK(got==hash(0x108678f8,OBJ,0)&&nlog==2);LOG(1,0x108678f8,OBJ,0,0,0,0);}else CHECK(got==(r==1?1u:0x100u)&&nlog==1);same();++cases;}
    for(uint32_t pos=0;pos<13;++pos){reset();setret(0x10873164,pos);snap();
        const uint32_t got=px_battle_high_position_or_ff(OBJ,0x2345,0x31,&api);LOG(0,0x10873164,OBJ,0x2345,0x31,0,0);
        if(pos==10){CHECK(got==0xff&&nlog==1);}else{CHECK(got==hash(0x10872954,OBJ,pos)&&nlog==2);LOG(1,0x10872954,OBJ,pos,0,0,0);}
        same();++cases;}
    /* 108c76b0: record a slot of the other side's state table. */
    for(uint32_t seed=1;seed<6000;++seed){
        uint32_t s=seed;uint32_t b[4];reset();
        const uint32_t layout=seed%4;
        for(int g=0;g<4;++g){b[g]=layout==0?(uint32_t)g*0x10+rnd(&s)%5:layout==1?(uint32_t)g*0xc+(rnd(&s)%2)*0xc0:rnd(&s)%0x40+(uint32_t)g*6;w8(NULL,BOUNDS+g,(uint8_t)b[g]);}
        if(layout==3){b[3]=0xfd;w8(NULL,BOUNDS+3,0xfd);}
        const uint32_t kind=rnd(&s)%12;uint32_t key;
        if(kind<6)key=b[rnd(&s)%4]+rnd(&s)%6;
        else if(kind==6)key=0x1f;else if(kind==7)key=b[0]>0?b[0]-1-rnd(&s)%b[0]:0x1f;else if(kind==8)key=0xb+rnd(&s)%3;else if(kind==9)key=0xff;else key=rnd(&s)&0xff;
        key&=0xff;
        const uint32_t side=rnd(&s)%4+(seed%7==0?4u*(rnd(&s)%3):0u);const uint32_t has_extra=rnd(&s)%4!=0;
        uint32_t okey=rnd(&s)%0x20;if(seed%5==0)okey=0x1f;if(seed%9==0)okey=0xb+rnd(&s)%3;
        w32(NULL,OBJ+0x10,STATE);w8(NULL,STATE,(uint8_t)(seed%11==0?(seed%5):3));w8(NULL,OBJ+0x815,(uint8_t)side);
        w8(NULL,REC+0x19,(uint8_t)key);w16(NULL,REC+0xc,(uint16_t)(0x100+rnd(&s)%0xfeff));w8(NULL,REC+0x153,(uint8_t)(1+rnd(&s)%250));
        w32(NULL,EX,REC2);w16(NULL,EX+4,(uint16_t)(0x200+rnd(&s)%0xfdff));w8(NULL,REC2+0x19,(uint8_t)okey);w16(NULL,REC2+0xc,(uint16_t)(0x300+rnd(&s)%0xfcff));w8(NULL,REC2+0x153,(uint8_t)(1+rnd(&s)%250));
        snap();
        /* reference */
        const uint32_t active=shadow[STATE]==3;
        px_battle_high_record_slot(OBJ,REC,has_extra?EX:0,&api);
        if(active){
            int group=-1;unsigned expect_aborts=0;
            for(int g=0;g<4&&group<0;++g)if(key>=b[g]&&key<=((b[g]+5)&0xff))group=g;
            if(group<0){group=0;++expect_aborts;}
            int off=(int)key-(int)b[group];if(off<0){off=0;++expect_aborts;}
            int own,idx;
            if((uint32_t)group==side){own=1;idx=0;}else if(((side+2)&3)==(uint32_t)group){own=1;idx=3;}else{own=0;idx=group<2?0:3;}
            idx=(idx+off)&0xff;if(idx>=6){idx=5;++expect_aborts;}
            const uint32_t slot=STATE+(own?0x18c:0x1c8)+10*(uint32_t)idx;
            e16(slot,(uint32_t)shadow[REC+0xc]|(uint32_t)shadow[REC+0xd]<<8);e16(slot+2,shadow[REC+0x153]);
            int clear=1;
            if(has_extra){const int both_real=key!=0x1f&&okey!=0x1f;const int same_class=(key>=0xc)==(okey>=0xc);clear=both_real&&same_class;}
            if(clear){e16(slot+4,0);e16(slot+6,0);e16(slot+8,0);}
            else{e16(slot+6,(uint32_t)shadow[REC2+0xc]|(uint32_t)shadow[REC2+0xd]<<8);e16(slot+8,shadow[REC2+0x153]);e16(slot+4,(uint32_t)shadow[EX+4]|(uint32_t)shadow[EX+5]<<8);}
            CHECK(aborts==expect_aborts);
        }else CHECK(aborts==0);
        CHECK(nlog==0);same();++cases;}
    printf("battle_high_1: %u cases, all tests passed\n",cases);
    return 0;
}
