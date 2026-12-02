#include "ReplayMenuSlotRead.hpp"
#include "ResourceFile.hpp"
#include "ByteCipher.hpp"
#include "Archive.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
unsigned int g_StageResourceFlags;
extern const char g_ReplaySlotDiskPath[]="replay/%s";
namespace
{
union Storage {double align;unsigned char bytes[0x2e0];} storage,expected;
ReplaySlotReaderFieldsView &F(){return *reinterpret_cast<ReplaySlotReaderFieldsView *>(storage.bytes);}
ReplaySlotReaderFieldsView &E(){return *reinterpret_cast<ReplaySlotReaderFieldsView *>(expected.bytes);}
ReplaySlotDiskHeaderView *header;unsigned char *packed;const char *name="th12_09.rpy";
int cases,order,reads,ciphers,stages,error;bool archive,reload,skipFree,nullResult;
void Setup(int count,int failure=0,bool resource=false)
{
    memset(&storage,0xa5,sizeof(storage));header=0;packed=0;stages=count;error=failure;
    order=reads=ciphers=0;archive=resource;reload=skipFree=nullResult=false;g_StageResourceFlags=resource?0x20:0;
    F().payload=reinterpret_cast<unsigned char *>(0x12340000);memcpy(&expected,&storage,sizeof(expected));strcpy(E().filename,name);
}
ReplaySlotDiskHeaderView *Header(bool embedded)
{
    header=static_cast<ReplaySlotDiskHeaderView *>(malloc(0x24+(embedded?32:0)));assert(header);memset(header,0x55,0x24+(embedded?32:0));
    header->signature=error==3?0:0x72323174;header->version=error==4?0:4;header->packedSize=32;header->unpackedSize=2048;return header;
}
void Example(int count,int failure=0,bool resource=false,int mode=0)
{
    Setup(count,failure,resource);reload=mode==1;skipFree=mode==2;nullResult=mode==3;++cases;
    int value=ReadReplayMenuSlot(reinterpret_cast<ReplaySessionView *>(storage.bytes),name);
    assert(value==(failure && !resource?-1:0));
    if(header)E().metadata=header;
    if(value==0)
    {
        assert(ciphers==2 && order==6 && F().unpackedBuffer);
        E().unpackedBuffer=F().unpackedBuffer;E().payload=E().unpackedBuffer;
        int amount=count>=8?6:count;
        for(int i=0;i<amount;++i)
        {
            ReplaySlotStageHeaderView *stage=reinterpret_cast<ReplaySlotStageHeaderView *>(F().payload+0x70+i*0xac);
            int index=i==1?0:i;
            E().cursors[index].header=reinterpret_cast<ReplayPlaybackHeaderView *>(stage);
            E().cursors[index].recordStart=reinterpret_cast<ReplayInputRecordView *>(reinterpret_cast<unsigned char *>(stage)+0xa0);
            E().cursors[index].sampleStart=reinterpret_cast<unsigned char *>(E().cursors[index].recordStart)+6;
        }
    }
    else assert(!ciphers && order==(failure<=2?failure:4));
    assert(!memcmp(&expected,&storage,sizeof(storage)));
    if(!value)free(F().payload);
    if(skipFree)free(packed);
    free(header);
}
}
int __stdcall FileExists(const char *filename)
{assert(!archive && ++order==1 && !strcmp(filename,"replay/th12_09.rpy"));return error==1?0:1;}
int __stdcall OpenSharedFileForRead(const char *filename)
{assert(++order==2 && !strcmp(filename,"replay/th12_09.rpy"));return error==2?-1:0;}
unsigned char *__stdcall ReadSharedReplayBytes(unsigned int size)
{
    ++reads;if(reads==1){assert(++order==3 && size==0x24);return reinterpret_cast<unsigned char *>(Header(false));}
    assert(order==3 && size==32);packed=static_cast<unsigned char *>(malloc(32));memset(packed,0x33,32);return packed;
}
int __cdecl CloseSharedReplayReader(){assert(++order==4);return 0;}
unsigned char *__stdcall LoadResourceFile(const char *filename,unsigned int *size,int fromDisk)
{
    assert(archive && !order && filename==name && !fromDisk);order=4;*size=56;
    unsigned char *result=reinterpret_cast<unsigned char *>(Header(true));packed=result+0x24;return result;
}
unsigned char *__stdcall ScatterXorBlocks(unsigned char *data,int size,unsigned char key,unsigned char step,int block,int limit)
{
    ++ciphers;assert(order==4 && F().unpackedBuffer && F().payload==reinterpret_cast<unsigned char *>(0x12340000));
    assert(data==packed && size==(reload && ciphers==2?16:32) && limit==size);
    assert(key==(ciphers==1?0x5e:0x7d) && step==(ciphers==1?0xe1:0x3a) && block==(ciphers==1?0x800:0x40));
    if(reload && ciphers==1){header->packedSize=16;header->unpackedSize=1024;}
    return 0; // Both transform return values are ignored by the owner.
}
unsigned char *__stdcall DecompressArchiveData(unsigned int size,unsigned char *data,int packedSize,unsigned char *destination)
{
    assert(ciphers==2 && ++order==5 && size==(reload?1024:2048) && data==packed && packedSize==(reload?16:32));
    assert(destination==F().unpackedBuffer && F().payload==reinterpret_cast<unsigned char *>(0x12340000));
    memset(destination,0,size);*reinterpret_cast<int *>(destination+0x58)=stages;
    int amount=stages>=8?6:stages;
    for(int i=0;i<amount;++i)
    {
        ReplaySlotStageHeaderView *stage=reinterpret_cast<ReplaySlotStageHeaderView *>(destination+0x70+i*0xac);
        stage->index=static_cast<short>(i==1?0:i);stage->recordCount=1;stage->dataBytes=12;
    }
    if(skipFree)g_StageResourceFlags|=0x20;
    ++order;return nullResult?0:destination;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    for(int e=1;e<=4;++e)Example(0,e);
    Example(0);Example(1);Example(7);Example(8);Example(9);Example(-1);
    Example(1,3,true);Example(1,0,false,1);Example(1,0,false,2);Example(1,0,false,3);
    printf("Replay slot reader branch/format/cursor/reload protocols passed (%d cases)\n",cases);return 0;
}
