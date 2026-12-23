#include "battle_core_8.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x20000, TRACE=0x2000, G=0x2100, HOLD=0x2200, BOUNDS=0x2300, ROWT=0x2400, DT=0x6000, OBJ=0x8000, GR=0xc000,
       ENT=0xd000, REC=0xe000, REC2=0xe200, OTHER=0xe400, CHAIN=0xe800, TGT=0xf000, P=0xf400, OWNER=0x10000, VT=0x11000,
       OBJ2=0x14000, FN=0x12345678 };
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
static uint32_t m722, md318, m7a4, h_bc690, m1094;
static uint32_t hash(uint32_t f,uint32_t a,uint32_t b) { return (f*2654435761u)^(a*40503u)^(b*9973u)^0x1234u; }
static uint32_t call(void *u,uint32_t f,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e)
{
    (void)u;CHECK(nlog<64);log_[nlog++]=(struct entry){f,a,b,c,d,e};
    if(f==0x1080081c) return REC;
    if(f==0x108008fc) return OTHER;
    if(f==0x108004d4) return TGT;
    if(f==0x10869f7c) return P;
    if(f==0x108722e8) return m722;
    if(f==0x1084d318) return md318;
    if(f==0x108007a4) return m7a4;
    if(f==0x108bc690) return h_bc690;
    if(f==0x10801094) return m1094;
    return hash(f,a,b);
}
static void abort_battle(void *u) { (void)u;++aborts; }
static const struct px_battle_core_8_api api={&memory,NULL,call,abort_battle,TRACE,G,BOUNDS,DT,ROWT};
static void reset(void)
{
    memset(mem,0xa5,sizeof mem);nlog=0;aborts=0;m722=md318=m7a4=h_bc690=m1094=0;
}
#define LOG(i,F,A,B,C,D,E) do { CHECK(log_[i].f==(F)&&log_[i].a==(A)&&log_[i].b==(B)&&log_[i].c==(C)&&log_[i].d==(D)&&log_[i].e==(E)); } while (0)
static uint32_t rnd(uint32_t *s) { *s=*s*1103515245u+12345u;return *s>>8; }
static float fl(uint32_t bits) { float f; memcpy(&f,&bits,4); return f; }
static uint32_t bits(float f) { uint32_t b; memcpy(&b,&f,4); return b; }

int main(void)
{
    unsigned cases=0;
    /* 10873164 and 10873158: nth entry of a key group in the ten-byte list. */
    for(uint32_t seed=1;seed<400;++seed){
        uint32_t s=seed,bound[4],list[10],count[4],key;uint32_t byte19[4][6];reset();
        w8(NULL,BOUNDS+4,0x30);
        for(int g=0;g<4;++g){bound[g]=(seed%7==0&&g==3)?253:rnd(&s)%40+(uint32_t)g*8;w8(NULL,BOUNDS+g,(uint8_t)bound[g]);}
        for(int i=0;i<10;++i){list[i]=rnd(&s)%4;w8(NULL,OWNER+0x7ec+i,(uint8_t)list[i]);}
        for(int g=0;g<4;++g){count[g]=rnd(&s)%7;w8(NULL,GR+28*g+0x1c,(uint8_t)count[g]);
            for(uint32_t i=0;i<count[g];++i){byte19[g][i]=rnd(&s)%12;w32(NULL,GR+28*g+4+4*i,ENT+0x40*(6*g+i));w8(NULL,ENT+0x40*(6*g+i)+0x19,(uint8_t)byte19[g][i]);}}
        w32(NULL,OBJ+4,OWNER);w32(NULL,OBJ+8,GR);
        for(unsigned k=0;k<14;++k){
            const unsigned g0=rnd(&s)%4;
            key=k<6?bound[g0]+rnd(&s)%7:k<10?rnd(&s)%14:k<12?0x100+rnd(&s)%5:0x30+rnd(&s)%6;
            snap();
            /* model */
            int group=-1;for(int g=0;g<4&&group<0;++g)if(key>=bound[g]&&key<=((bound[g]+5)&0xff))group=g;
            const int bad=group<0;if(bad)group=0;
            int idx=-1;for(uint32_t i=0;i<count[group];++i)if(byte19[group][i]==key){idx=(int)i;break;}
            uint32_t expect=10;
            if(idx>=0){int seen=0;for(uint32_t p=0;p<10;++p)if(list[p]==(uint32_t)group){if(seen==idx){expect=p;break;}++seen;}}
            aborts=0;CHECK(px_battle_group_entry_position(OWNER,GR,key,&api)==expect&&aborts==(unsigned)bad);
            aborts=0;CHECK(px_battle_group_entry_position_of(OBJ,key,&api)==expect&&aborts==(unsigned)bad&&nlog==0);
            same();++cases;}
    }
    /* 10876308: tail call through a member pointer, only in state 3. */
    for(uint32_t seed=1;seed<60;++seed)for(uint32_t state=0;state<5;++state)for(uint32_t kind=0;kind<6;++kind){
        const uint32_t advals[6]={0,0x10,0xfffffff0u,1,0x21,0xffffffe1u};
        const uint32_t values[5]={0,2,0xff,0x1ff,0x103};const uint32_t value=values[seed%5];
        uint32_t s=seed;reset();w8(NULL,OBJ+0x694,(uint8_t)state);
        for(uint32_t v=0;v<256;++v){w32(NULL,DT+24*v,rnd(&s));w32(NULL,DT+24*v+4,advals[rnd(&s)%6]);}
        {const uint32_t v=value&0xff;const uint32_t adj=advals[kind];
         w32(NULL,DT+24*v+4,adj);
         const uint32_t self=OBJ+(uint32_t)((int32_t)adj>>1);uint32_t target;
         if(adj&1){const uint32_t off=0x10+4*(seed%4);w32(NULL,DT+24*v,off);w32(NULL,self,VT);w32(NULL,VT+off,FN);target=FN;}
         else{target=0x10abcd00u+seed;w32(NULL,DT+24*v,target);}
         snap();
         const uint32_t result=px_battle_dispatch_if_state_3(OBJ,value,&api);
         if(state!=3){CHECK(result==OBJ&&nlog==0);}
         else{e8(OBJ+0x694,v);CHECK(nlog==1&&result==hash(target,self,0));LOG(0,target,self,0,0,0,0);}
         same();++cases;}
    }
    /* 108713a0: percentage in 12-bit fixed point, rounded half away from zero, saturating. */
    {uint32_t s=5;const uint32_t special[]={0,1,2,3,7,99,100,255,1000,4095,4096,65535,32768,12345};
     for(unsigned a=0;a<14+300;++a)for(unsigned b=0;b<14+30;++b){
        const uint32_t cur=a<14?special[a]:rnd(&s)&0xffff,max=b<14?special[b]:rnd(&s)&0xffff;
        reset();w16(NULL,OBJ+0xe,(uint16_t)max);w16(NULL,OBJ+0x10,(uint16_t)cur);snap();
        const uint64_t num=(uint64_t)cur*100;uint32_t expect;
        if(max==0)expect=num?0x7fffffffu:0;
        else{const uint64_t k=(2*num*4096+max)/(2*(uint64_t)max);expect=k>=0x80000000ull?0x7fffffffu:(uint32_t)k;}
        CHECK(px_battle_ratio_fixed_4096(OBJ,&memory)==expect);same();++cases;}}
    /* 10853d20: sum the offsets of a chain of records. */
    for(uint32_t seed=1;seed<300;++seed){
        uint32_t s=seed;uint32_t nodes=rnd(&s)%6,stop_at=rnd(&s)%8,vec[8][3];reset();
        const uint32_t exact=seed&1;
        for(uint32_t i=0;i<8;++i)for(int k=0;k<3;++k){
            uint32_t b=exact?bits((float)(int32_t)(rnd(&s)%2000)-1000.0f):bits(((float)(rnd(&s)%100000)/997.0f)*(rnd(&s)&1?-1.0f:1.0f));
            if(seed%11==0&&i==0&&k==0)b=0x80000000u;
            if(seed%13==0&&i==1&&k==1)b=0x7f800000u;
            vec[i][k]=b;}
        w32(NULL,G+0xc,HOLD);w32(NULL,HOLD+0xc,0x777);
        for(uint32_t i=0;i<8;++i){const uint32_t rec=i==0?REC:CHAIN+0x80*i;for(int k=0;k<3;++k)w32(NULL,rec+0x28+4*k,vec[i][k]);
            w32(NULL,rec+0xc,i<nodes?CHAIN+0x80*(i+1):0);}
        /* the chain ends at node `nodes` (null) or earlier at the stop node */
        const uint32_t stop=stop_at<=nodes&&stop_at>0?CHAIN+0x80*stop_at:(seed%5==0?0:0x1234);
        w32(NULL,OTHER+0x10,stop);w8(NULL,TGT+0xb7,(uint8_t)(seed*37));snap();
        float sum[3]={fl(vec[0][0]),fl(vec[0][1]),fl(vec[0][2])};
        for(uint32_t i=1;i<=nodes;++i){const uint32_t node=CHAIN+0x80*i;if(node==stop)break;
            for(int k=0;k<3;++k)sum[k]=sum[k]+fl(vec[i][k]);}
        px_battle_sum_offsets(0x55,&api);
        for(int k=0;k<3;++k){e32(TGT+0x28+4*k,bits(sum[k]));}
        e8(TGT+0xb7,(uint8_t)(seed*37)&0xcf);
        CHECK(nlog==3);LOG(0,0x1080081c,0x55,0,0,0,0);LOG(1,0x108008fc,0x55,0,0,0,0);LOG(2,0x108004d4,0x777,0,0,0,0);
        same();++cases;}
    /* 10856954: release three children, only when byte +0xa0 is 1. */
    for(uint32_t flag=0;flag<4;++flag)for(uint32_t mask=0;mask<8;++mask){
        reset();w8(NULL,OBJ+0xa0,(uint8_t)(flag==3?0x81:flag));
        const uint32_t offs[3]={0x7c,0x80,0x84};
        for(int i=0;i<3;++i){const uint32_t child=ENT+0x100*i;w32(NULL,OBJ+offs[i],(mask>>i)&1?child:0);w32(NULL,child,VT+0x40*i);w32(NULL,VT+0x40*i+4,0x10900000u+i);}
        snap();px_battle_release_children(OBJ,&api);unsigned n=0;
        if(flag==1){e8(OBJ+0xa0,0);e32(OBJ+0x88,0);e8(OBJ+0x93,0);
            for(uint32_t i=0;i<3;++i)if((mask>>i)&1){LOG(n,0x10900000u+i,ENT+0x100*i,0,0,0,0);++n;e32(OBJ+offs[i],0);}
            e8(OBJ+8,1);}
        CHECK(nlog==n);same();++cases;}
    /* 1086b098: record a message. */
    for(uint32_t d=0;d<3;++d)for(uint32_t r=0;r<2;++r){
        reset();w32(NULL,OBJ2+0xc,0x6000);w8(NULL,ENT+0x19,0x29);w8(NULL,ENT+0x16c,0x80);m7a4=r;snap();
        px_battle_log_message_1f(OBJ2,ENT,0x1234,d?0x1000+d:0,&api);unsigned n=0;
        const uint32_t dv=d?0x1000+d:0,slot=OBJ2+0x437c;
        if(d){LOG(n,0x108007a4,0x1234,0,0,0,0);++n;}
        if(d&&r){e8(ENT+0x16c,0x81);LOG(n,0x1086c22c,0x6000,0x1f,0x29,0,0);++n;}
        const uint32_t saved=hash(0x1086b284,slot,0);
        LOG(n,0x1086b284,slot,0,0,0,0);++n;LOG(n,0x1086bb84,saved,0,0,0,0);++n;
        LOG(n,0x1086bac0,2,0x29,0,0,0);++n;LOG(n,0x1086bac0,0x2e,0x1234,0,0,0);++n;LOG(n,0x1086bac0,0x52,dv,0,0,0);++n;
        LOG(n,0x1086b9a4,OBJ2,0x9b,0,0,0);++n;LOG(n,0x1086b880,hash(0x1086b9a4,OBJ2,0x9b),0,0,0,0);++n;
        e32(slot,saved);CHECK(nlog==n);same();++cases;}
    /* 10867a88 and 1084aaac: open an entry. */
    for(uint32_t seed=0;seed<64;++seed){
        const uint32_t a=0x100+(seed&0xff)*3+1,b=0x300+seed*5,c=0x200+seed*7,mode=seed&1;
        reset();m722=mode;md318=mode;w32(NULL,P,seed*0x01010101u);w8(NULL,P+0x18,(uint8_t)(seed*9));snap();
        const uint32_t first=hash(0x108544a0,OBJ,0),head=seed*0x01010101u;
        uint32_t result=px_battle_open_entry_d(OBJ,a,b,c,&api);unsigned n=0;
        LOG(n,0x108544a0,OBJ,0,0,0,0);++n;LOG(n,0x108722e8,first,b,c,0,0);++n;
        if(mode){LOG(n,0x10869f7c,OBJ,0xd,a,0,0);++n;e8(P+0x16,1);e8(P+0xc,a);e8(P+0x17,c);e8(P+0x18,(uint8_t)(seed*9)|2);e32(P,head|0x800000);e8(P+4,b);}
        else{LOG(n,0x10869f7c,OBJ,3,a,0,0);++n;LOG(n,0x1084d2d4,P+4,2,0xd2,0,0);++n;LOG(n,0x1084d29c,P+4,a,0,0,0);++n;e32(P,head|0x800000);}
        LOG(n,0x10867b48,OBJ,P,0,0,0);++n;CHECK(nlog==n&&result==hash(0x10867b48,OBJ,P));same();++cases;
        /* 1084aaac */
        reset();md318=mode;w32(NULL,P,head);w8(NULL,P+0x18,0x44);snap();
        result=px_battle_open_entry_3_4(OBJ,a,b,&api);n=0;
        LOG(n,0x108544a0,OBJ,0,0,0,0);++n;LOG(n,0x1084d318,first,0,0,0,0);++n;
        if(mode){LOG(n,0x10869f7c,OBJ,3,a,0,0);++n;LOG(n,0x1084d2d4,P+4,2,0xd2,0,0);++n;LOG(n,0x1084d29c,P+4,a,0,0,0);++n;e32(P,head|0x800000);}
        else{LOG(n,0x10869f7c,OBJ,4,a,0,0);++n;e8(P+6,a);LOG(n,0x1084d2f4,first,b,0,0,0);++n;e16(P+4,hash(0x1084d2f4,first,b));
            e32(P,head|0x800000);LOG(n,0x1084d2d4,P+8,2,0x183,0,0);++n;LOG(n,0x1084d29c,P+8,a,0,0,0);++n;}
        LOG(n,0x10867b48,OBJ,P,0,0,0);++n;LOG(n,0x108658d4,0x53,1,0,0,0);++n;
        CHECK(nlog==n&&result==hash(0x108658d4,0x53,1));same();++cases;}
    /* 108712c0: claim a slot. */
    for(uint32_t seed=0;seed<2000;++seed){
        uint32_t s=seed;const uint32_t index=seed%9,busy=(seed/9)%4==0,flag=(seed/36)%2,handle=(seed/72)%2?0x66:0;
        uint32_t a=rnd(&s),b=rnd(&s);
        if(seed%5==0)a=(a&~7u)|3;else if(seed%5==1)a=(a&~7u)|4;
        if(seed%7==0)a=(seed&1)?(a|0x1f8):(a|0x7e00);
        reset();w8(NULL,OBJ,(uint8_t)flag);w32(NULL,OBJ+index*4+0x274,busy?9:0);h_bc690=handle;snap();
        const uint32_t result=px_battle_claim_slot(OBJ,index,a,b,&api);unsigned n=0;uint32_t expect=1;
        if(busy)expect=0;
        else{
            if(flag){LOG(n,0x108bc690,index,b&0xff,0,0,0);++n;e32(OBJ+index*4+0xc,handle);if(!handle)expect=0;}
            if(expect){e32(OBJ+index*4+0x64,0);e32(OBJ+index*4+0x274,1);e32(OBJ+index*4+0x38,a);e32(OBJ+index*4+0x248,0);
                e16(OBJ+index*2+0x2a0,b);for(uint32_t k=0;k<10;++k)e32(OBJ+index*40+0x90+4*k,0x1f);
                const uint32_t sel=a&7,win=sel==3?(a>>3)&0x3f:(a>>9)&0x3f;
                if((sel==3||sel==4)&&win!=0x1f){LOG(n,0x1086f878,OBJ,index,0,0,0);++n;}}}
        CHECK(result==expect&&nlog==n);same();++cases;}
    /* 10869784: remove the first matching word of an array. */
    for(uint32_t seed=1;seed<500;++seed){
        uint32_t s=seed;const uint32_t n=seed%9;uint32_t words[10];reset();
        for(uint32_t i=0;i<n;++i){words[i]=rnd(&s)%6;w32(NULL,OBJ+4*i,words[i]);}
        w8(NULL,OBJ+0x6e,(uint8_t)n);w8(NULL,OBJ+0x70,(uint8_t)(seed*3));snap();
        const uint32_t key=rnd(&s)%8;int at=-1;for(uint32_t i=0;i<n;++i)if(words[i]==key){at=(int)i;break;}
        px_battle_remove_word(OBJ,key,&memory);
        if(at>=0){for(uint32_t i=(uint32_t)at;i+1<n;++i)e32(OBJ+4*i,words[i+1]);e8(OBJ+0x6e,n-1);e8(OBJ+0x70,(uint8_t)(seed*3)-1);}
        CHECK(nlog==0);same();++cases;}
    /* 10869eb8: byte of the first entry with a key. */
    for(uint32_t seed=1;seed<500;++seed){
        uint32_t s=seed;const uint32_t n=seed%9;uint32_t keys[9],vals[9];reset();
        for(uint32_t i=0;i<9;++i){keys[i]=rnd(&s)%6;vals[i]=rnd(&s)&0xff;w16(NULL,OBJ+14*i+0x11c,(uint16_t)keys[i]);w8(NULL,OBJ+14*i+0x11e,(uint8_t)vals[i]);}
        w8(NULL,OBJ+0x152,(uint8_t)n);w8(NULL,OBJ+0x151,0xf0);
        for(uint32_t key=0;key<8;++key){uint32_t expect=0;for(uint32_t i=0;i<n;++i)if(keys[i]==key){expect=vals[i];break;}
            snap();CHECK(px_battle_byte_for_key(OBJ,key,&memory)==expect);same();++cases;}
        snap();{uint32_t expect=0;for(uint32_t i=0;i<n;++i)if(keys[i]==0x10001u)expect=vals[i];CHECK(px_battle_byte_for_key(OBJ,0x10001,&memory)==expect);}same();
    }
    /* 1086a7fc: move an entry to the first free slot. */
    for(uint32_t seed=1;seed<1500;++seed){
        uint32_t s=seed;const uint32_t n=seed%9;uint8_t ent[10][16];reset();
        for(uint32_t i=0;i<9;++i)for(int k=0;k<16;++k){ent[i][k]=(uint8_t)rnd(&s);w8(NULL,OBJ+0x10bc+16*i+k,ent[i][k]);}
        for(uint32_t i=0;i<9;++i){ent[i][0xd]=(rnd(&s)%3==0)?0:(uint8_t)(1+rnd(&s)%200);w8(NULL,OBJ+0x10bc+16*i+0xd,ent[i][0xd]);}
        w8(NULL,OBJ+0x108c,(uint8_t)n);
        const int32_t start=(int32_t)(rnd(&s)%11)-1;const uint32_t pick=rnd(&s)%11;
        uint32_t source=pick<9?OBJ+0x10bc+16*pick:(pick==9?OBJ+0x10bc+16*(seed%9)+4:OBJ+0x10bc+16*(seed%9)-16);
        snap();
        int found=-1,freeslot=-1;
        for(int32_t j=start;j<(int32_t)n;++j)if(OBJ+0x10bc+16*(uint32_t)j==source){found=j;break;}
        for(int32_t j=start;j<(int32_t)n;++j)if(shadow[OBJ+0x10bc+16*(uint32_t)j+0xd]==0){freeslot=j;break;}
        uint32_t expect=0xffffffffu;
        if(found>=0&&freeslot>=0&&found>freeslot){
            expect=(uint32_t)freeslot;
            for(int k=0;k<16;++k)e8(OBJ+0x11fc+k,ent[found][k]);
            for(int32_t j=found;j>freeslot;--j)for(int k=0;k<16;++k)e8(OBJ+0x10bc+16*(uint32_t)j+k,ent[j-1][k]);
            for(int k=0;k<16;++k)e8(OBJ+0x10bc+16*(uint32_t)freeslot+k,ent[found][k]);}
        CHECK(px_battle_move_entry_to_free(OBJ,source,start,&memory)==expect);same();++cases;}
    /* 108673f8: membership in the two byte lists of a row. */
    for(uint32_t seed=1;seed<300;++seed){
        uint32_t s=seed;uint32_t n1[8],n2[8],l1[8][5],l2[8][5];reset();
        for(uint32_t r=0;r<8;++r){n1[r]=rnd(&s)%6;n2[r]=rnd(&s)%6;w16(NULL,ROWT+14*r,(uint16_t)n1[r]);w16(NULL,ROWT+14*r+2,(uint16_t)n2[r]);
            for(int i=0;i<5;++i){l1[r][i]=rnd(&s)%8;l2[r][i]=rnd(&s)%8;w8(NULL,ROWT+14*r+4+i,(uint8_t)l1[r][i]);w8(NULL,ROWT+14*r+9+i,(uint8_t)l2[r][i]);}}
        snap();
        for(uint32_t r=0;r<8;++r)for(uint32_t key=0;key<10;++key){
            uint32_t expect=0;for(uint32_t i=0;i<n1[r];++i)if(l1[r][i]==key)expect=1;for(uint32_t i=0;i<n2[r];++i)if(l2[r][i]==key)expect=1;
            aborts=0;CHECK(px_battle_row_contains(r,key,&api)==expect&&aborts==(r>=6));++cases;}
        CHECK(px_battle_row_contains(1,0x100,&api)==0);CHECK(px_battle_row_contains(2,0x101+(l1[2][0]-1),&api)==0||l1[2][0]==0);
        same();}
    /* 10874634 and 10874a74 and 10871850: markers and tails. */
    reset();w32(NULL,OBJ+4,0xabc);snap();CHECK(px_battle_word_4_continue(OBJ,1,2,3,&api)==hash(0x1087463c,0xabc,1)&&nlog==1);LOG(0,0x1087463c,0xabc,1,2,3,0);same();
    for(uint32_t old=0;old<4;++old){const uint32_t olds[4]={0,0xb66,0xffffffffu,0x10a8};
        for(uint32_t flag=0;flag<4;++flag)for(uint32_t result=0;result<3;++result){
            reset();w32(NULL,TRACE+0x6c,olds[old]);snap();
            CHECK(px_battle_mark_b66_continue(OBJ,&api)==hash(0x10855830,OBJ,0)&&nlog==1);LOG(0,0x10855830,OBJ,0,0,0,0);e32(TRACE+0x6c,0xb66);same();
            reset();w32(NULL,TRACE+0x6c,olds[old]);w32(NULL,OBJ+0x6b8,flag==0?0xff:flag);w32(NULL,OBJ+0x190,HOLD);
            w8(NULL,HOLD+0x450+0x88,(uint8_t)(flag==2?0:0x40*flag));w32(NULL,HOLD+0x450+0x14,0x7777);m1094=result*5;snap();
            const uint32_t got=px_battle_marker_10a8_check(OBJ,&api);e32(TRACE+0x6c,0x10a8);
            if(flag==0){CHECK(got==1&&nlog==0);}
            else{CHECK(got==(result!=0)&&nlog==1);LOG(0,0x10801094,0x7777,(flag==2?0:1),0,0,0);}
            same();++cases;}}
    /* 1085dc68: select one of two bytes. */
    for(uint32_t kind=0;kind<8;++kind)for(uint32_t sel=0;sel<7;++sel){
        reset();w8(NULL,OBJ+0x18,(uint8_t)kind);w8(NULL,OBJ+0xc2,0x21);w8(NULL,OBJ+0xc3,0x32);w32(NULL,OBJ,0x4444);snap();
        const uint32_t got=px_battle_select_byte_c2_c3(OBJ,sel==6?0x102:sel,0x99,&api);
        uint32_t expect;unsigned expect_aborts=0,expect_calls=0;
        if(sel==0)expect=0x32;else if(sel==1)expect=0x21;
        else if(sel==2||sel==3){const uint32_t other=sel==3?0x21:0x32;
            if(kind==1||kind==2||kind==4){expect=hash(0x1085dce4,0x4444,other);expect_calls=1;}else expect=other;}
        else{expect=0x21;expect_aborts=1;}
        CHECK(got==expect&&aborts==expect_aborts&&nlog==expect_calls);
        if(expect_calls){LOG(0,0x1085dce4,0x4444,sel==3?0x21:0x32,1,0x99,0);}
        same();++cases;}
    printf("battle_core_8: %u cases, all tests passed\n",cases);
    return 0;
}
