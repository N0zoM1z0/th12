#include "QuantizedCameraPairOperations.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

namespace
{
struct GuardedPair { unsigned int before; QuantizedCameraPair value; unsigned int after; };
void CheckPair(const QuantizedCameraPair &v, int x, int y)
{
    assert(v.x == x && v.y == y);
}
int Add(int a,int b) { return static_cast<int>(static_cast<unsigned int>(a)+b); }
int Subtract(int a,int b) { return static_cast<int>(static_cast<unsigned int>(a)-b); }
int Multiply(int a,int b) { return static_cast<int>(static_cast<unsigned int>(a)*b); }
void Check(const QuantizedCameraPair &left,const QuantizedCameraPair &right,int factor)
{
    GuardedPair l={0x12345678u,left,0x87654321u};
    GuardedPair r={0x12345678u,right,0x87654321u};
    GuardedPair out={0x12345678u,{0,0},0x87654321u};
    assert(IsQuantizedCameraPairNonzero(&l.value)==(left.x!=0||left.y!=0));
    assert(SubtractQuantizedCameraPairs(&out.value,&l.value,&r.value)==&out.value);
    CheckPair(out.value,Subtract(left.x,right.x),Subtract(left.y,right.y));
    assert(SubtractQuantizedCameraPairs(&l.value,&l.value,&r.value)==&l.value);
    CheckPair(l.value,Subtract(left.x,right.x),Subtract(left.y,right.y));
    l.value=left;
    assert(MultiplyQuantizedCameraPair(&out.value,&l.value,factor)==&out.value);
    CheckPair(out.value,Multiply(left.x,factor),Multiply(left.y,factor));
    assert(MultiplyQuantizedCameraPair(&l.value,&l.value,factor)==&l.value);
    CheckPair(l.value,Multiply(left.x,factor),Multiply(left.y,factor));
    l.value=left;
    assert(DivideQuantizedCameraPairBy100(&out.value,&l.value)==&out.value);
    CheckPair(out.value,left.x/100,left.y/100);
    assert(DivideQuantizedCameraPairBy100(&l.value,&l.value)==&l.value);
    CheckPair(l.value,left.x/100,left.y/100);
    l.value=left;
    assert(AccumulateQuantizedCameraPair(&out.value,&l.value,&r.value)==&out.value);
    CheckPair(l.value,Add(left.x,right.x),Add(left.y,right.y));
    CheckPair(out.value,l.value.x,l.value.y);
    CheckPair(r.value,right.x,right.y);
    l.value=left;
    assert(AccumulateQuantizedCameraPair(&l.value,&l.value,&l.value)==&l.value);
    CheckPair(l.value,Add(left.x,left.x),Add(left.y,left.y));
    l.value=left;r.value=right;
    assert(AccumulateQuantizedCameraPair(&r.value,&l.value,&r.value)==&r.value);
    CheckPair(r.value,Add(left.x,right.x),Add(left.y,right.y));
    CheckPair(l.value,r.value.x,r.value.y);
    assert(l.before==0x12345678u&&l.after==0x87654321u);
    assert(r.before==0x12345678u&&r.after==0x87654321u);
    assert(out.before==0x12345678u&&out.after==0x87654321u);

    l.value=left;
    struct { unsigned int before; CameraVector v; unsigned int after; } vector;
    memset(&vector,0xa5,sizeof(vector));
    ConvertQuantizedCameraPair(&vector.v,&l.value);
    assert(vector.v.x==static_cast<float>(static_cast<double>(left.x)/128.0));
    assert(vector.v.y==static_cast<float>(static_cast<double>(left.y)/128.0));
    unsigned int z; memcpy(&z,&vector.v.z,4); assert(z==0);
    CheckPair(l.value,left.x,left.y);
    assert(vector.before==0xa5a5a5a5u&&vector.after==0xa5a5a5a5u);
}
}

int main()
{
    const QuantizedCameraPair pairs[]={{0,0},{1,-1},{-99,99},{-100,100},
        {-101,101},{INT_MIN,INT_MAX},{INT_MAX,INT_MIN},{16777217,-16777217},
        {8192,-4096}};
    const int factors[]={-3,0,1,100,INT_MAX,INT_MIN};
    for(unsigned int i=0;i<sizeof(pairs)/sizeof(pairs[0]);++i)
        for(unsigned int j=0;j<sizeof(pairs)/sizeof(pairs[0]);++j)
            for(unsigned int k=0;k<sizeof(factors)/sizeof(factors[0]);++k)
                Check(pairs[i],pairs[j],factors[k]);
    return 0;
}
