#include <stdint.h>
#include <stddef.h>

uint16_t holding[16], input[16];
static uint16_t crc(const uint8_t *p, size_t n) {
    uint16_t c=0xffff;
    while(n--) { c^=*p++; for(unsigned i=0;i<8;i++) c=(c&1)?(c>>1)^0xa001:c>>1; }
    return c;
}
static unsigned be(const uint8_t *p){return ((unsigned)p[0]<<8)|p[1];}
static void put(uint8_t *p,unsigned v){p[0]=v>>8;p[1]=v;}
/* Caller supplies a complete frame after 1.75 ms silence. */
size_t modbus_frame(const uint8_t *q,size_t n,uint8_t *r) {
    if(n<8 || n>256 || q[0]!=1 || crc(q,n)!=0) return 0;
    unsigned f=q[1], a=be(q+2), v=be(q+4), count=0, err=0;
    if(f==3 || f==4) {
        count=v;
        if(n!=8) return 0;
        if(!count || count>125) err=3;
        else if(a>=16 || count>16-a) err=2;
        else {r[0]=1;r[1]=f;r[2]=count*2; for(unsigned i=0;i<count;i++) put(r+3+2*i,f==3?holding[a+i]:input[a+i]); count=3+2*count;}
    } else if(f==6) {
        if(n!=8) return 0;
        if(a>=16) err=2;
        else {holding[a]=v; for(unsigned i=0;i<6;i++)r[i]=q[i];count=6;}
    } else if(f==16) {
        if(!v || v>123) err=3;
        else if(n!=9+2*v || q[6]!=2*v) return 0;
        else if(a>=16 || v>16-a) err=2;
        else {for(unsigned i=0;i<v;i++)holding[a+i]=be(q+7+2*i);for(unsigned i=0;i<6;i++)r[i]=q[i];count=6;}
    } else err=1;
    if(err){r[0]=1;r[1]=f|128;r[2]=err;count=3;}
    unsigned c=crc(r,count);r[count]=c;r[count+1]=c>>8;return count+2;
}
