#include "battle_core_9.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);exit(1); } } while (0)
enum { SIZE=0x40000, TRACE=0x2000, G=0x2100, T0=0x2300, T1=0x230a, TAB44=0x3000, TAB908=0x3200, OUT=0x4000, OBJ=0x8000,
       BASE=0x14000, REC=0x15000, ENT=0x16000, BLK=0x17000, OWN=0x18000, VT=0x19000, PTR=0x1a000, HOLD=0x1b000,
       UNIT=0x24000, DATA=0x30000 };
static uint8_t mem[SIZE], shadow[SIZE];
static uint8_t r8(void *u,uint32_t a) { (void)u;CHECK(a<SIZE);return mem[a]; }
static uint16_t r16(void *u,uint32_t a) { return (uint16_t)(r8(u,a)|r8(u,a+1)<<8); }
static uint32_t r32(void *u,uint32_t a) { return (uint32_t)r16(u,a)|(uint32_t)r16(u,a+2)<<16; }
static uint32_t watch_addr=0xffffffffu;static unsigned watch_hits;   /* byte stores to one watched address since the last snap() */
static void w8(void *u,uint32_t a,uint8_t v) { (void)u;CHECK(a<SIZE);if(a==watch_addr)++watch_hits;mem[a]=v; }
static void w16(void *u,uint32_t a,uint16_t v) { w8(u,a,(uint8_t)v);w8(u,a+1,(uint8_t)(v>>8)); }
static unsigned trace_stores;   /* word stores to the method marker, counted since the last snap() */
static void w32(void *u,uint32_t a,uint32_t v) { if(a==TRACE+0x6c)++trace_stores;w16(u,a,(uint16_t)v);w16(u,a+2,(uint16_t)(v>>16)); }
#define W8(a,v) w8(NULL,(a),(uint8_t)(v))
#define W16(a,v) w16(NULL,(a),(uint16_t)(v))
#define W32(a,v) w32(NULL,(a),(v))
static const struct px_pokemon_api memory={.load8=r8,.load16=r16,.load32=r32,.store8=w8,.store16=w16,.store32=w32};
/* Expected-memory model: snapshot, then record each store the function should make. */
static void e8(uint32_t a,uint32_t v) { shadow[a]=(uint8_t)v; }
static void e16(uint32_t a,uint32_t v) { shadow[a]=(uint8_t)v;shadow[a+1]=(uint8_t)(v>>8); }
static void e32(uint32_t a,uint32_t v) { for(int i=0;i<4;++i) shadow[a+i]=(uint8_t)(v>>(8*i)); }
static void snap(void) { memcpy(shadow,mem,sizeof mem);trace_stores=0;watch_hits=0; }
static void compare(int line) { for(uint32_t i=0;i<SIZE;++i)if(shadow[i]!=mem[i]){fprintf(stderr,"line %d: byte %#x expected %#x got %#x\n",line,i,shadow[i],mem[i]);exit(1);} }
#define same() compare(__LINE__)
struct entry { uint32_t f,a,b,c,d,e,r; };
static struct entry log_[64]; static unsigned nlog; static unsigned aborts;
/* Result overrides by function; every other call returns a value that depends on the call and its position. */
static uint32_t ovf[8], ovv[8]; static unsigned nov;
static uint32_t mask, maskf; static unsigned maskn;   /* maskf's n-th call returns bit n of mask */
static void ov(uint32_t f,uint32_t v) { CHECK(nov<8);ovf[nov]=f;ovv[nov++]=v; }
static uint32_t call(void *u,uint32_t f,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e)
{
    uint32_t r=(f*2654435761u)^(a*40503u)^(b*9973u)^(c*31u)^0x1234u^(nlog*0x10001u);
    (void)u;CHECK(nlog<64);
    for(unsigned i=0;i<nov;++i)if(ovf[i]==f)r=ovv[i];
    if(maskf&&f==maskf)r=(mask>>maskn++)&1;
    log_[nlog++]=(struct entry){f,a,b,c,d,e,r};
    return r;
}
static void abort_battle(void *u) { (void)u;++aborts; }
static const struct px_battle_core_9_api api={&memory,NULL,call,abort_battle,TRACE,G,T0,T1,DATA,TAB44,TAB908};
static void reset(void)
{
    memset(mem,0xa5,sizeof mem);watch_addr=0xffffffffu;nlog=0;aborts=0;nov=0;maskf=0;mask=0;maskn=0;
}
#define LOG(i,F,A,B,C,D,E) do { CHECK(log_[i].f==(F)&&log_[i].a==(A)&&log_[i].b==(B)&&log_[i].c==(C)&&log_[i].d==(D)&&log_[i].e==(E)); } while (0)
static uint32_t rnd(uint32_t *s) { *s=*s*1103515245u+12345u;return *s>>8; }

int main(void)
{
    unsigned cases=0;
    /* 108743a8: the kind selects a halfword; 6 and 7 give 6; otherwise fall into 10874420. */
    {const uint32_t kinds[]={0,1,5,6,7,8,9,10,11,12,13,14,100,0xffffffffu,0xfffffffau,0x80000008u};
     for(unsigned k=0;k<16;++k)for(uint32_t seed=1;seed<4;++seed){
        uint32_t s=seed*77+k,half[5];reset();
        for(int i=0;i<5;++i){half[i]=rnd(&s)&0xffff;W16(OBJ+0xf6+2*i,half[i]);}
        W16(OBJ+0xf4,0x7777);W16(OBJ+0x100,0x6666);
        ov(0x108620d4,kinds[k]);snap();
        const uint32_t got=px_battle_stat_half_for_kind(OBJ,&api);
        CHECK(nlog>=1);LOG(0,0x108620d4,OBJ,0,0,0,0);
        if(kinds[k]==6||kinds[k]==7){CHECK(got==6&&nlog==1);}
        else if(kinds[k]>=8&&kinds[k]<=12){CHECK(got==half[kinds[k]-8]&&nlog==1);}
        else{CHECK(nlog==2);LOG(1,0x10874420,OBJ,kinds[k],0,OBJ,0);CHECK(got==log_[1].r);}
        same();++cases;}}
    /* 10860e00: kind flags. */
    {const uint32_t kinds[]={0,1,2,3,4,5,6,7,0xffffffffu};const uint32_t vals[]={0,1,2,63,64,65,0xfe,0xff,0x7fffffffu,0xfffffffeu,0xffffffffu};
     for(unsigned k=0;k<9;++k)for(unsigned v=0;v<11;++v){
        reset();W32(G+0x54,0x4321+v);W32(G+0x58,0x1111);W32(G+0x50,0x2222);ov(0x108003dc,vals[v]);snap();
        const uint32_t got=px_battle_kind_flags(kinds[k],&api);uint32_t expect=0;unsigned ab=0,calls=0;
        switch(kinds[k]){case 1:case 3:case 4:case 5:expect=1;break;
            case 2:expect=2|(((vals[v]+2)*8)&0x1f8);calls=1;break;default:ab=1;}
        CHECK(got==expect&&aborts==ab&&nlog==calls);if(calls)LOG(0,0x108003dc,0x4321+v,3,0,0,0);same();++cases;}}
    /* 10872954: a table value or a computed one from the object's kind and the low bit of the value. */
    for(uint32_t seed=1;seed<60;++seed)for(uint32_t kind=0;kind<7;++kind)for(uint32_t pick=0;pick<8;++pick){
        uint32_t s=seed;reset();
        for(uint32_t i=0;i<0x200;++i)W8(T0+i,rnd(&s));
        W32(OBJ+0x10,REC);W8(REC+1,kind);const uint32_t b=rnd(&s)&0xff;W8(OBJ+0x816,b);
        uint32_t value=(rnd(&s)&0x7f)*2+(pick&1)+(rnd(&s)&1)*0+((rnd(&s)&3)<<8);
        if(kind==0||kind==4||kind>=5)value=(pick<4)?rnd(&s):rnd(&s)&0xffffff;
        if(kind==4&&pick==5)value=0xffffffffu;
        if(kind==4&&pick==6)value=0x1fe;
        snap();
        const uint32_t got=px_battle_parity_value(OBJ,value,&api);
        const uint32_t eq=((value^b)&1)==0,half=value>>1;uint32_t expect;unsigned ab=0;
        switch(kind){case 0:expect=!eq;break;case 1:expect=shadow[T0+eq*5+half];break;
            case 2:case 3:expect=shadow[T1+eq*5+half];break;case 4:expect=!eq?(half+1)&0xff:0;break;default:expect=!eq;ab=1;}
        CHECK(got==expect&&aborts==ab&&nlog==0);same();++cases;}
    /* 1086de1c: count limits by kind, then a code from the value and the count. */
    {const uint32_t counts[]={0,1,2,3,4,5,0x3f,0x40,0x7f,0x80,0xff,0x100,0x12345};
     for(uint32_t kind=0;kind<8;++kind)for(uint32_t value=0;value<4;++value)for(unsigned ci=0;ci<13;++ci){
        reset();snap();const uint32_t k=kind==7?0xffffffffu:kind,c=counts[ci];
        const uint32_t got=px_battle_kind_count_code(k,value|(ci==12?0x100:0),c,&api);
        const unsigned ok=k==0?c==0:k==1?c<2:k==2?c<3:k==3?c==0:k==4;
        const uint32_t expect=((value&1)?2*c:2*c+1)&0xff;
        CHECK(got==expect&&aborts==(ok?0u:1u)&&nlog==0);same();++cases;}}
    /* 1084b82c: twelve less a signed byte. */
    {const int bytes[]={0,1,5,12,127,128,200,255};
     for(uint32_t index=0;index<11;++index)for(unsigned bi=0;bi<8;++bi){
        uint32_t s=bi+1;reset();for(uint32_t i=0x100;i<0x110;++i)W8(OBJ+i,rnd(&s));
        for(uint32_t i=0x104;i<=0x10a;++i)W8(OBJ+i,bytes[(bi+i)%8]);
        const uint32_t idx=index==10?0xffffffffu:index;snap();
        const uint32_t got=px_battle_twelve_minus_byte(OBJ,idx,&api);
        int32_t expect=12;unsigned ab=1;
        if(idx>=1&&idx<=7){const int b=bytes[(bi+0x103+idx)%8];expect=12-(b>=128?b-256:b);ab=0;}
        CHECK(got==(uint32_t)expect&&aborts==ab&&nlog==0);same();++cases;}}
    /* 10850998 and 1084fe30: the byte at +0xe1 selects a table entry (listing the handler of each table word). */
    {static const uint8_t map44[8]={0,1,2,3,7,5,6,4},map908[10]={0,1,2,3,8,6,7,0,4,5};
     for(uint32_t kind=0;kind<14;++kind)for(uint32_t which=0;which<2;++which){
        uint32_t s=kind+1;reset();W8(OBJ+0xe1,kind==13?0xff:kind);const uint32_t k=kind==13?0xff:kind;
        W32(OBJ+0x100,0x5151);W32(OBJ+0xf4,0x6262);
        for(uint32_t i=0;i<10;++i){W32(TAB44+24*i+8,0x100+(rnd(&s)&0xfff)*16+i);W32(TAB908+24*i+8,0x200+(rnd(&s)&0xfff)*16+i);}
        snap();
        const uint32_t got=which?px_battle_apply_offsets_f908(OBJ,&api):px_battle_apply_offsets_f44c(OBJ,&api);
        const uint32_t idx=which?(k<10?map908[k]:0):(k<8?map44[k]:0);
        const uint32_t word=which?r32(NULL,TAB908+24*idx+8):r32(NULL,TAB44+24*idx+8);
        CHECK(nlog==4);LOG(0,0x108015ec,0x5151,idx,0,0,0);LOG(1,0x108015f4,0x5151,0,0,0,0);LOG(2,0x108568ec,1,0,0,0,0);
        LOG(3,0x10853d20,0x6262,word,0,0,0);CHECK(got==log_[3].r);same();++cases;}}
    /* 108706e4: add to a clamped counter record. */
    {const uint32_t amounts[]={0,1,2,10,0x50,0xfe,0xff,0x100,0x200,0xfffffff0u,0xfffffffeu,0xffffffffu};
     const uint32_t totals[]={0,1,0x10,0x7f,0xfe,0x100,0x1fd,0x1fe,0x1ff,0x300};
     const uint32_t currents[]={0,1,0x50,0xfb,0xfc,0xfd,0xfe,0xff};const uint32_t offs[6]={2,3,4,6,7,5};
     for(uint32_t index=0;index<8;++index)for(unsigned a=0;a<12;++a)for(unsigned t=0;t<10;++t){
        uint32_t s=index*131+a*17+t;reset();const uint32_t rec=OBJ+0x10c;
        for(uint32_t i=2;i<12;++i)W8(rec+i,rnd(&s));
        const uint32_t cur=currents[(a+t+index)%8];
        const uint32_t idx=index==7?0xffffffffu:index;
        W16(rec,totals[t]);if(idx<6)W8(rec+offs[idx],cur);W8(rec+9,0x44);snap();
        px_battle_add_clamped(OBJ,idx,amounts[a],&api);
        uint32_t amount=amounts[a],total=totals[t];unsigned ab=0,act=1;
        if(amount==0||total>=0x1fe)act=0;
        else{if(total+amount>0x1fe){amount=(0xfe - total)&0xff;if(amount==0)act=0;}
            if(act&&idx>=6){ab=1;act=0;}}
        if(act){const uint32_t at=rec+offs[idx];uint32_t c=shadow[at];
            if(c+amount>0xfc)amount=(0xfc - c)&0xff;
            e8(at,c+amount);e16(rec,total+amount);e8(rec+9,1);}
        CHECK(aborts==ab&&nlog==0);same();++cases;}}
    /* 10874810: a record of the object or of the data block. */
    for(uint32_t flags=0;flags<256;flags+=5)for(unsigned d=0;d<8;++d){
        uint32_t s=flags*8+d;reset();for(uint32_t i=0;i<0x20;++i)W8(OBJ+i,rnd(&s));
        W8(OBJ+0x1783,flags);W8(DATA+0x11,(d&1)?0x33:0);W16(DATA+0x1ab0,(d&2)?0x4444:0);
        W16(OBJ+0xa,0x1234);W16(DATA+0x33c+2,0x5678);W16(2,0x9abc);W32(OUT,0xdeadbeefu);snap();
        const uint32_t got=px_battle_entry_half(OBJ,OUT,&api);uint32_t expect,ptr;unsigned ab=0;
        if((flags&0xf0)==0){ptr=OBJ+8;expect=0x1234;}
        else{ab=(d&1)?0:1;if(d&2){ptr=DATA+0x33c;expect=0x5678;}else{ptr=0;expect=0x9abc;}}
        e32(OUT,ptr+4);CHECK(got==expect&&aborts==ab&&nlog==0);same();++cases;}
    /* 1087168c: drop the entries of a list that a call rejects. */
    for(uint32_t seed=1;seed<500;++seed){
        uint32_t s=seed;const uint32_t n=seed%4;uint32_t h[3];reset();
        W32(OBJ,BASE);W16(OBJ+0x2a0,0x1111);W16(OBJ+0x2a2,0x2222);W32(BASE+0x10,REC);
        W8(REC+0x4b,seed%3==0?1:(seed%3==1?0:2));W32(REC+0x80,0x7070);
        for(uint32_t i=0;i<3;++i){h[i]=(rnd(&s)%3==0)?0:1+rnd(&s)%0xfff;W16(BASE+0xa48+2*i,h[i]);}
        W16(BASE+0xa4e,n);
        maskf=0x1080031c;mask=rnd(&s);snap();
        const uint32_t got=px_battle_prune_halves(OBJ,&api);
        e16(OBJ+0x2a0,0);e16(OBJ+0x2a2,0);unsigned kept=0,calls=0,bit=0;
        for(uint32_t i=0;i<n;++i){if(h[i]==0)continue;
            if(shadow[REC+0x4b]!=1){LOG(calls,0x1080031c,0x7070,h[i],1,0,0);++calls;if((mask>>bit++)&1){kept=1;continue;}}
            e16(BASE+0xa48+2*i,0);}
        CHECK(got==kept&&nlog==calls);same();++cases;}
    /* 10871e3c: marker 0x1085 and two import calls. */
    {const uint32_t olds[3]={0,0x1085,0xffffffffu};
     for(unsigned o=0;o<3;++o)for(unsigned w=0;w<2;++w)for(unsigned x=0;x<2;++x)for(unsigned f=0;f<2;++f)for(unsigned y=0;y<2;++y){
        reset();W32(TRACE+0x6c,olds[o]);W32(OBJ+0x6b8,w?0xff:0x100);W32(OBJ+0x190,HOLD);W8(HOLD+0x450+0x88,f?0x40:0);
        W32(HOLD+0x450+0x14,0x7777);ov(0x108003f4,x?0x66:0);ov(0x10801094,y?5:0);snap();
        const uint32_t got=px_battle_marker_1085_check(OBJ,&api);e32(TRACE+0x6c,0x1085);CHECK(trace_stores==(olds[o]!=0x1085));
        if(w){CHECK(got==1&&nlog==0);}
        else{LOG(0,0x108003f4,0xd025c,0xffffffffu,0,0,0);
            if(!x){CHECK(got==0&&nlog==1);}else{CHECK(nlog==2);LOG(1,0x10801094,0x7777,f?3:2,0,0,0);CHECK(got==(y!=0));}}
        same();++cases;}}
    /* 1084b67c: two slots compatible. */
    {const uint32_t idxs[]={0,1,2,0x17,0x18,0x19,0xff};
     for(unsigned i1=0;i1<7;++i1)for(unsigned i2=0;i2<7;++i2)for(unsigned mode=0;mode<12;++mode){
        const uint32_t kind=(mode&1)?2:1,flag=(mode&2)?0x31:0,fres=(mode&4)?9:0,cres=(mode&8)?0:1;
        reset();W32(OBJ+4,OWN);W32(OBJ+8,BLK);W32(OWN+0x10,REC);W8(REC+1,kind);
        for(uint32_t i=0;i<0x100;++i)W32(BLK+0x84+4*i,((i*7+i1)%5==0)?0:ENT+0x40*(i%4));
        for(uint32_t i=0;i<4;++i)W8(ENT+0x40*i+0x19,0x30+i);
        ov(0x1080049c,fres);ov(0x108673f8,cres);snap();
        const uint32_t a=idxs[i1],b=idxs[i2];
        const uint32_t got=px_battle_slots_compatible(OBJ,a,b,flag,&api);
        unsigned ab=(a>=0x18)+(b>=0x18)+(r32(NULL,BLK+0x84+4*a)==0)+(r32(NULL,BLK+0x84+4*b)==0),n=0;uint32_t expect;
        if(kind!=2)expect=0;
        else{if(flag){LOG(n,0x1080049c,flag,0xb,0,0,0);++n;}
            if(flag&&fres)expect=0;
            else{const uint32_t ka=shadow[r32(NULL,BLK+0x84+4*a)+0x19],kb=shadow[r32(NULL,BLK+0x84+4*b)+0x19];
                LOG(n,0x10873164,OWN,BLK,ka,0,0);++n;LOG(n,0x10873164,OWN,BLK,kb,0,0);++n;
                LOG(n,0x108673f8,log_[n-2].r,log_[n-1].r,0,0,0);++n;expect=cres==0;}}
        CHECK(got==expect&&aborts==ab&&nlog==n);same();++cases;}}
    /* 1086ed04: clear the ready state of the four units. */
    for(uint32_t seed=1;seed<400;++seed){
        uint32_t s=seed;reset();unsigned ab=0,n=0;uint8_t st[4],fl[4],sk[4];
        for(uint32_t i=0;i<4;++i){const uint32_t slot=OBJ+12*i,unit=UNIT+0x2000*i;
            sk[i]=(rnd(&s)%3==0)?0xff:(uint8_t)(rnd(&s)%0xfe);st[i]=(uint8_t[]){0,4,1,5,0xff}[rnd(&s)%5];fl[i]=(uint8_t)rnd(&s);if(rnd(&s)%3==0)fl[i]&=0x0f;
            W8(slot+0x27,sk[i]);W32(slot+0x1c,unit);W8(unit+0x1782,st[i]);W8(unit+0x1783,fl[i]);}
        snap();px_battle_clear_ready_flags(OBJ,&api);
        for(uint32_t i=0;i<4;++i){if(sk[i]==0xff)continue;const uint32_t unit=UNIT+0x2000*i;unsigned bad=st[i]!=0&&st[i]!=4;ab+=bad;
            e8(unit+0x1782,0);if(fl[i]&0xf0){LOG(n,0x1086eff8,fl[i],bad?0:sk[i],0,0,0);++n;}}
        CHECK(aborts==ab&&nlog==n);same();++cases;}
    /* 1086fde0: switch the owner of a slot. */
    for(uint32_t seed=0;seed<256;++seed){
        const uint32_t cur=(seed&1)?0x77:0,owner=(seed&2)?0:((seed&4)?0x77:0x55),big=(seed&8)?0x1234:0,h34=(seed&16)?0x4444:0,a=(seed&32)?0:7,side=(seed&64)?0x55:0x77;
        reset();W8(OBJ+9,cur);W8(OBJ+8,side);W32(OBJ+0x29c,big);W32(OBJ+0x34,h34);snap();
        const uint32_t got=px_battle_switch_slot_owner(OBJ,owner,a,&api);unsigned n=0;
        if(cur==owner){CHECK(got==0&&nlog==0);same();++cases;continue;}
        if(big){if(h34){LOG(n,0x1084d1c8,h34,0,0,0,0);++n;e32(OBJ+0x34,0);}LOG(n,0x1086fd30,OBJ,10,0,0,0);++n;}
        if(owner){LOG(n,0x108712c0,OBJ,10,side==owner?1:a,owner,0);++n;}
        e8(OBJ+9,owner);CHECK(got==1&&nlog==n);same();++cases;}
    /* 10871a58 and 10874a94: marker, reset bytes, virtual calls. */
    {const uint32_t olds[3]={0,0x12b4,0xffffffffu};
     for(unsigned o=0;o<3;++o)for(unsigned r1=0;r1<2;++r1)for(unsigned r2=0;r2<2;++r2){
        reset();W32(TRACE+0x6c,olds[o]);W32(OBJ,VT);W32(VT+0xbc,0x10a00bc0);W32(VT+0xc0,0x10a00c00);
        ov(0x10a00bc0,r1?3:0);ov(0x10a00c00,r2?4:0);W8(OBJ+0x25d,0x99);W8(OBJ+0x6c8,0x11);W8(OBJ+0x6c9,0x22);W8(OBJ+0x6ca,0x33);W32(OBJ+0x6b8,0x55);W32(OBJ+0x6bc,0x66);snap();
        const uint32_t got=px_battle_reset_and_start(OBJ,0x41,0x42,&api);
        CHECK(trace_stores==(olds[o]!=0x12b4));e32(TRACE+0x6c,0x12b4);e8(OBJ+0x25d,0);e8(OBJ+0x6c8,0x41);e8(OBJ+0x6c9,0x42);e8(OBJ+0x6ca,0x42);e32(OBJ+0x6b8,0);e32(OBJ+0x6bc,0);
        LOG(0,0x1086fd18,OBJ+0x6ca,0xff,0,0,0);LOG(1,0x10a00bc0,OBJ,0,0,0,0);
        if(r1){CHECK(nlog==2&&got==3);}
        else{LOG(2,0x10a00c00,OBJ,0,0,0,0);if(r2){CHECK(nlog==3&&got==4);}
            else{CHECK(nlog==4&&got==log_[3].r);LOG(3,0x1080024c,0xd002b,0,0xffffffffu,0,0);}}
        same();++cases;
        /* 10874a94 */
        reset();W32(TRACE+0x6c,olds[o]==0x12b4?0xb55:olds[o]);W32(OBJ,VT);W32(VT+0xbc,0x10a00bc0);W32(VT+0x10c,0x10a010c0);
        ov(0x10a00bc0,r1?3:0);W8(OBJ+0x25d,0x99);W8(OBJ+0x6c8,0x11);W8(OBJ+0x6c9,0x22);W8(OBJ+0x6ca,0x33);W8(OBJ+0x740,0x44);W32(OBJ+0x6b8,0x55);snap();
        px_battle_reset_and_query(OBJ,0x61,0x62,&api);CHECK(trace_stores==((olds[o]==0x12b4?0xb55:olds[o])!=0xb55));
        e32(TRACE+0x6c,0xb55);e8(OBJ+0x25d,0);LOG(0,0x1086fd18,OBJ+0x6ca,0xff,0,0,0);
        LOG(1,0x10a010c0,OBJ,0x61,0,0,0);LOG(2,0x10a010c0,OBJ,0x61,0,0,0);LOG(3,0x10a010c0,OBJ,0x61,0,0,0);
        e8(OBJ+0x6c8,log_[1].r);e8(OBJ+0x6c9,log_[2].r);e8(OBJ+0x6ca,log_[3].r);e8(OBJ+0x740,0x62);
        LOG(4,0x10a00bc0,OBJ,0,0,0,0);e32(OBJ+0x6b8,r1?0x64:0);
        CHECK(nlog==5&&log_[1].r!=log_[2].r&&log_[2].r!=log_[3].r&&(uint8_t)log_[1].r!=(uint8_t)log_[2].r&&(uint8_t)log_[2].r!=(uint8_t)log_[3].r&&(uint8_t)log_[1].r!=(uint8_t)log_[3].r);same();++cases;}}
    /* 1086fbcc: push a value onto the history of a unit. */
    for(uint32_t index=0;index<3;++index)for(uint32_t count=0;count<9;++count){
        reset();for(uint32_t k=1;k<3;++k)W8(OBJ+(index+k)%3+0x202,k);W8(OBJ+index+0x202,count);W8(OBJ+0x205,index);watch_addr=OBJ+index+0x202;snap();
        px_battle_push_history(OBJ,0xabcd+count,&api);CHECK(watch_hits==(count<6?1u:0u));unsigned n=0;const uint32_t base=OBJ+48*index;uint32_t c=count;
        if(count==6){for(uint32_t k=0;k<5;++k){LOG(n,0x108747fc,base+0x172+8*k,base+0x17a+8*k,0,0,0);++n;}c=5;}
        LOG(n,0x108747fc,base+0x172+8*c,0xabcd+count,0,0,0);++n;
        if(count<6)e8(OBJ+index+0x202,count+1);
        CHECK(nlog==n);same();++cases;}
    /* 10871718: collect halfwords. */
    for(uint32_t seed=1;seed<700;++seed){
        uint32_t s=seed;reset();const uint32_t flag=seed&1?0:(seed&2?1:0x40),count=(seed>=600)?0x8000+seed%5:seed%6,n0=(seed/6)%5;
        const uint32_t rec=OBJ+0xd4;
        W8(OBJ+0xe8,flag);W32(rec,((rnd(&s)&1)?0x30000u:0)|count);W32(rec+4,PTR);W16(PTR+0xa,0x1357+seed);
        for(uint32_t i=0;i<8;++i){W16(rec+0x18+2*i,rnd(&s));}
        W16(rec+0x16,(seed%4==0)?count+1:0x7777);
        if(seed%3==0){W8(OBJ+0xe9,0);W8(OBJ-0xe8,0);W16(OBJ+0xbe,0);}
        W32(OBJ,BASE);for(uint32_t i=0;i<3;++i)W16(BASE+0xa48+2*i,rnd(&s));W16(BASE+0xa4e,n0);
        snap();px_battle_collect_halves(OBJ,&memory);
        uint32_t cnt=r16(NULL,rec+0x16),f=flag;
        if(flag==0){e8(rec+0x14,1);f=1;cnt=count;e16(rec+0x16,count);
            if(count)for(uint32_t i=0;i<count;++i)e16(rec+0x18+2*i,0x1357+seed);}
        for(uint32_t i=0;i<cnt;++i){const uint32_t value=(f!=0&&(uint32_t)(shadow[rec+0x16]+256*shadow[rec+0x17])>i)?(uint32_t)(shadow[rec+0x18+2*i]|shadow[rec+0x19+2*i]<<8):0;
            const uint32_t n=shadow[BASE+0xa4e]|(uint32_t)shadow[BASE+0xa4f]<<8;if(n<3){e16(BASE+0xa4e,n+1);e16(BASE+0xa48+2*n,value);}}
        CHECK(nlog==0);same();++cases;}
    /* 1086fff0: load the stat bytes and halfwords. */
    for(uint32_t seed=0;seed<32;++seed){
        const uint32_t flag=(seed&1)?0:(seed&2?1:0x100),half=(seed&4)?0x1ec:0x1ed,bits=(seed&8)?0xff:0x1f;
        reset();W32(OBJ,OWN);W8(OBJ+0x153,0x77);W16(OBJ+0xc,half);W8(OBJ+0x1b,bits);W16(OBJ+0x14e,0x3a3a);snap();
        const uint32_t got=px_battle_load_stats(OBJ,flag,&api);unsigned n=0;
        LOG(n,0x108009a4,OWN,0,0,0,0);++n;LOG(n,0x108006c4,OWN,flag,0,0,0);++n;
        LOG(n,0x10801614,OWN,0,0,0,0);++n;LOG(n,0x1080161c,OWN,0,0,0,0);++n;LOG(n,0x10801684,OWN,0,0,0,0);++n;
        for(uint32_t k=1;k<=5;++k){LOG(n,0x10801894,OWN,k,0,0,0);++n;}
        e8(OBJ+0x153,flag);e8(OBJ+0x100,log_[2].r);e8(OBJ+0x101,log_[3].r);e8(OBJ+0x102,0x12);e8(OBJ+0x103,log_[4].r);
        for(uint32_t k=0;k<5;++k)e16(OBJ+0xf6+2*k,log_[5+k].r);
        if(half==0x1ec&&(flag&0xff)==0&&flag==0){e8(OBJ+0x1b,bits&0xe0);LOG(n,0x1080099c,OWN,0,0,0,0);e16(OBJ+0x14e,log_[n].r);++n;}
        LOG(n,0x108009b4,OWN,log_[0].r,0,0,0);CHECK(got==log_[n].r);++n;
        CHECK(nlog==n);same();++cases;}
    /* 1086eef4: queue a message on every unit. */
    for(uint32_t seed=1;seed<300;++seed){
        uint32_t s=seed;reset();unsigned ab=0,n=0;uint8_t sk[4],st[4];const uint32_t gl=(seed%3==0)?0:(uint32_t)(1+seed%5);
        const uint32_t kind=0x10000+(rnd(&s)&0xffff),length=(seed%4==0)?0x1774+(seed%3):(seed%4)*5,src=PTR;
        W8(G,gl);for(uint32_t i=0;i<4;++i){const uint32_t slot=OBJ+12*i,unit=UNIT+0x2000*i;sk[i]=(rnd(&s)%3==0)?0xff:7;st[i]=(rnd(&s)%3==0)?1:0;
            W8(slot+0x27,sk[i]);W32(slot+0x1c,unit);W8(unit+0x1782,st[i]);W8(unit+0x1783,rnd(&s));W32(unit,0x11);W32(unit+4,0x22);}
        snap();px_battle_queue_message(OBJ,kind,src,length,&api);
        if(gl){LOG(n,0x1086eff8,gl,0,0,0,0);++n;}
        for(uint32_t i=0;i<4;++i){if(sk[i]==0xff)continue;const uint32_t unit=UNIT+0x2000*i;ab+=st[i]!=0;
            e8(unit+0x1782,1);e8(unit+0x1780,kind);if(length>=0x1774){LOG(n,0x108003a4,0,0,0,0,0);++n;}
            e16(unit+8,kind);e16(unit+10,length);LOG(n,0x1080042c,unit+12,src,length,0,0);++n;e32(unit,0);e32(unit+4,0);e8(unit+0x1783,shadow[unit+0x1783]&0xf0);}
        CHECK(aborts==ab&&nlog==n);same();++cases;}
    printf("battle_core_9: %u cases, all tests passed\n",cases);
    return 0;
}
