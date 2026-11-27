// Generated archive/STD/ANM inputs through actual owned resource/lifetime code.
#include "StageSceneControl.hpp"
#include "StageSceneObjects.hpp"
#include "AnimationVmExecutionState.hpp"
#include "AnimationTexture.hpp"
#include "SceneRendererConstruction.hpp"
#include "ChainRegistration.hpp"
#include "Archive.hpp"
#include "ByteCipher.hpp"
#include "PbgLowLevelFile.hpp"
#include "ErrorLog.hpp"
#include "RenderBatchReset.hpp"
#include <assert.h>
#include <math.h>
#include <new>
#include <stdlib.h>
#include <string.h>

ArchiveStateView g_GameArchive;
ArchiveCipherRule g_ArchiveCipherRules[8];
ErrorLogBufferView g_RuntimeLog;
unsigned int g_StageVariant,g_StageResourceFlags;
char g_SecondaryProgramFilename[260];
// Explicit test data, not a claim to recover original product ROM/string data.
extern const D3DFORMAT g_AnimationTextureFormats[6]={D3DFMT_UNKNOWN,D3DFMT_A8R8G8B8,D3DFMT_A1R5G5B5,D3DFMT_R5G6B5,D3DFMT_R8G8B8,D3DFMT_A4R4G4B4};
extern const unsigned int g_AnimationTextureBytesPerPixel[6]={4,4,2,2,3,2};
extern const char g_AnimationLoadTraceFormat[]="load %s",g_AnimationPathFormat[]="%s";
extern const char g_AnimationSlotError[]="slot error\n",g_AnimationChunkError[]="chunk error\n";
extern const char g_AnimationCachedTraceFormat[]="cached %s",g_AnimationReadyTraceFormat[]="ready %s";
extern const char g_AnimationVersionError[]="version error\n",g_AnimationTextureReadError[]="texture read %s\n";
extern const char g_AnimationTextureCreateError[]="texture create %s\n",g_AnimationEmbeddedTextureError[]="embedded error\n";
extern const char g_AnimationPostloadTraceFormat[]="postload %d %d";
extern const char g_StageResourceLoadError[]="stage resource error\n",g_StageAnimationLoadError[]="stage animation error\n";

namespace
{
const char archivePath[]="build/tests/stage-execution/generated-archive.bin";
struct ResourceCommand {AnimationVmInstruction header;AnimationVmOperand args[3];};
struct StdInput
{
    StageSceneBlobHeaderView header;
    unsigned int objectOffset;
    StageSceneObjectView object;
    StageScenePrimitiveView primitive;
    short sentinel;
    short alignment;
    StageSceneInstanceView instances[2];
    StageScriptInstruction script;
};
struct AnmInput
{
    AnimationChunkHeaderView header;
    unsigned int spriteOffset;
    AnimationChunkScriptView script;
    char name[4];
    AnimationChunkSpriteView sprite;
    ResourceCommand commands[4];
};
StdInput stdInput;AnmInput anmInput;
ArchiveEntryView directory[3];
unsigned int reads,seeks,creates,releases,descriptions,draws;
bool lockingInput;

class DiskArchiveInput : public ArchiveStreamView
{
public:
    PbgLowLevelFileView *file;
    void Unknown00(){abort();}void Unknown04(){abort();}
    int Read(void *out,int count)
    {
        assert(g_MainRuntime.criticalDepth[2]==(lockingInput?1:0));
        ++reads;return file->Read(out,count);
    }
    void Unknown0c(){abort();}void Unknown10(){abort();}void Unknown14(){abort();}
    bool Seek(unsigned int offset,int origin)
    {
        assert(g_MainRuntime.criticalDepth[2]==(lockingInput?1:0));
        ++seeks;return file->Seek(offset,origin)!=0;
    }
};

void *deviceMethods[119],*textureMethods[22];
struct ComInput {void **methods;} device,texture;
HRESULT WINAPI DeviceShader(IDirect3DDevice9 *,IDirect3DVertexShader9 *shader)
{assert(!shader);return S_OK;}
ULONG WINAPI TextureRelease(IDirect3DTexture9 *){++releases;return 0;}
HRESULT WINAPI TextureDesc(IDirect3DTexture9 *,UINT level,D3DSURFACE_DESC *out)
{
    assert(!level);++descriptions;memset(out,0,sizeof(*out));
    out->Format=D3DFMT_X8R8G8B8;out->Width=640;out->Height=480;return S_OK;
}
HRESULT WINAPI DeviceTexture(IDirect3DDevice9 *,UINT width,UINT height,UINT levels,
    DWORD usage,D3DFORMAT format,D3DPOOL pool,IDirect3DTexture9 **out,HANDLE *shared)
{
    assert(width==640 && height==480 && levels==1 && usage==D3DUSAGE_RENDERTARGET);
    assert(format==D3DFMT_X8R8G8B8 && pool==D3DPOOL_DEFAULT && !shared);
    ++creates;*out=reinterpret_cast<IDirect3DTexture9 *>(&texture);return S_OK;
}
HRESULT WINAPI DeviceState(IDirect3DDevice9 *,D3DRENDERSTATETYPE,DWORD)
{assert(!g_MainRuntime.criticalDepth[0]);return S_OK;}
HRESULT WINAPI DeviceStage(IDirect3DDevice9 *,DWORD,D3DTEXTURESTAGESTATETYPE,DWORD){return S_OK;}
HRESULT WINAPI DeviceSampler(IDirect3DDevice9 *,DWORD,D3DSAMPLERSTATETYPE,DWORD){return S_OK;}
HRESULT WINAPI DeviceBindTexture(IDirect3DDevice9 *,DWORD stage,IDirect3DBaseTexture9 *value)
{assert(!stage && value==reinterpret_cast<IDirect3DBaseTexture9 *>(&texture));return S_OK;}
HRESULT WINAPI DeviceFvf(IDirect3DDevice9 *,DWORD fvf){assert(fvf==0x144);return S_OK;}
HRESULT WINAPI DeviceViewport(IDirect3DDevice9 *,const D3DVIEWPORT9 *view)
{assert(view->X==32 && view->Y==16 && view->Width==384 && view->Height==448);return S_OK;}
HRESULT WINAPI DeviceTransform(IDirect3DDevice9 *,D3DTRANSFORMSTATETYPE,const D3DMATRIX *){return S_OK;}
HRESULT WINAPI DeviceClear(IDirect3DDevice9 *,DWORD count,const D3DRECT *rect,DWORD flags,D3DCOLOR,float z,DWORD stencil)
{assert(count==1 && rect && flags==(D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER) && z==1 && !stencil);return S_OK;}
HRESULT WINAPI DeviceDraw(IDirect3DDevice9 *,D3DPRIMITIVETYPE kind,UINT count,const void *data,UINT stride)
{
    assert(kind==D3DPT_TRIANGLELIST && count==2 && stride==sizeof(RenderVertex));
    assert(!g_MainRuntime.criticalDepth[0] && !g_MainRuntime.criticalDepth[9]);
    const RenderVertex *vertices=static_cast<const RenderVertex *>(data);
    for(int i=0;i<6;++i)
        assert(fabs(vertices[i].x-224)<10 && fabs(vertices[i].y-240)<10 && vertices[i].z>0 && vertices[i].z<1 && vertices[i].rhw==1);
    ++draws;return S_OK;
}
AnimationDocumentSlotsView *Slots(SceneRendererView *renderer)
{return reinterpret_cast<AnimationDocumentSlotsView *>(renderer);}
void EmptyChains(ChainManagerView &manager)
{
    if(g_MainRuntime.flags&0x8000){EnterCriticalSection(&g_MainRuntime.criticalSections[0]);++g_MainRuntime.criticalDepth[0];}
    while(manager.updateHead.link.next)UnregisterChainElement(&manager,manager.updateHead.link.next->element);
    while(manager.drawHead.link.next)UnregisterChainElement(&manager,manager.drawHead.link.next->element);
    if(g_MainRuntime.flags&0x8000){LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);--g_MainRuntime.criticalDepth[0];}
}
void ResetLog()
{memset(&g_RuntimeLog,0,sizeof(g_RuntimeLog));g_RuntimeLog.buffer.end=g_RuntimeLog.buffer.text;}
void InputData(bool invalidVersion)
{
    memset(&stdInput,0,sizeof(stdInput));memset(&anmInput,0,sizeof(anmInput));
    stdInput.header.objectCount=stdInput.header.vmCount=1;
    stdInput.header.instancesOffset=offsetof(StdInput,instances);stdInput.header.scriptOffset=offsetof(StdInput,script);
    strcpy(stdInput.header.animationFilename,"synthetic.anm");stdInput.objectOffset=offsetof(StdInput,object);
    stdInput.object.flags=0xa0;stdInput.object.layer=2;
    stdInput.object.position.y=300;stdInput.object.extents.x=stdInput.object.extents.y=stdInput.object.extents.z=8;
    stdInput.primitive.kind=0;stdInput.primitive.byteSize=sizeof(StageScenePrimitiveView);stdInput.primitive.vmIndex=-7;
    stdInput.primitive.offset.y=300;
    stdInput.sentinel=-1;stdInput.instances[0].objectIndex=0;stdInput.instances[1].objectIndex=-1;
    stdInput.script.frame=100;stdInput.script.opcode=0;stdInput.script.byteSize=sizeof(StageScriptInstruction);
    anmInput.header.version=invalidVersion?6:7;anmInput.header.spriteCount=anmInput.header.scriptCount=1;
    anmInput.header.width=640;anmInput.header.height=480;anmInput.header.format=1;
    anmInput.header.nameOffset=offsetof(AnmInput,name);strcpy(anmInput.name,"@R");
    anmInput.spriteOffset=offsetof(AnmInput,sprite);anmInput.sprite.width=8;anmInput.sprite.height=4;
    anmInput.script.offset=offsetof(AnmInput,commands);
    for(int i=0;i<4;++i)anmInput.commands[i].header.byteSize=sizeof(ResourceCommand);
    anmInput.commands[0].header.opcode=3;
    anmInput.commands[1].header.opcode=6;anmInput.commands[1].header.references=1;
    anmInput.commands[1].args[0].integer=10001;anmInput.commands[1].args[1].integer=777;
    anmInput.commands[2].header.opcode=67;anmInput.commands[2].args[0].integer=4;
    anmInput.commands[3].header.opcode=0;anmInput.commands[3].header.time=32767;
}
void Encode(void *data,int size,const char *name)
{
    unsigned char sum=0;while(*name)sum+=*name++;
    const ArchiveCipherRule &rule=g_ArchiveCipherRules[sum%8];
    GatherXorBlocks(static_cast<unsigned char *>(data),size,rule.key,rule.step,rule.blockSize,rule.limit);
}
unsigned int LiteralStream(unsigned char *out,const void *data,unsigned int size)
{
    // Test input encoder: literal tokens and the zero-offset terminator. Actual
    // archive decompression remains the maintained native owner under test.
    const unsigned char *bytes=static_cast<const unsigned char *>(data);unsigned int bit=0;
    memset(out,0,size*2+2);
    for(unsigned int i=0;i<size;++i)
    {
        unsigned int token=0x100|bytes[i];
        for(int shift=8;shift>=0;--shift,++bit)
            if(token&(1u<<shift))out[bit/8]|=static_cast<unsigned char>(0x80>>(bit%8));
    }
    return (bit+14+7)/8;
}
void OpenArchive(DiskArchiveInput &stream,bool invalidVersion)
{
    InputData(invalidVersion);unsigned char stdBytes[sizeof(StdInput)*2+2];AnmInput anmBytes=anmInput;
    unsigned int packedStdSize=LiteralStream(stdBytes,&stdInput,sizeof(stdInput));assert(packedStdSize!=sizeof(stdInput));
    Encode(stdBytes,packedStdSize,"stage-case.std");Encode(&anmBytes,sizeof(anmBytes),"synthetic.anm");
    HANDLE output=CreateFileA(archivePath,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);assert(output!=INVALID_HANDLE_VALUE);
    DWORD count=0;assert(WriteFile(output,stdBytes,packedStdSize,&count,0) && count==packedStdSize);
    assert(WriteFile(output,&anmBytes,sizeof(anmBytes),&count,0) && count==sizeof(anmBytes));assert(CloseHandle(output));
    stream.file=static_cast<PbgLowLevelFileView *>(malloc(sizeof(*stream.file)));assert(stream.file);
    stream.file->vtable=0;stream.file->access=GENERIC_READ;
    stream.file->handle=CreateFileA(archivePath,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
    assert(stream.file->handle!=INVALID_HANDLE_VALUE);
    memset(directory,0,sizeof(directory));directory[0].name="stage-case.std";directory[0].size=sizeof(StdInput);
    directory[1].name="synthetic.anm";directory[1].offset=packedStdSize;directory[1].size=sizeof(AnmInput);
    directory[2].offset=packedStdSize+sizeof(AnmInput);
    g_GameArchive.entries=directory;g_GameArchive.entryCount=2;g_GameArchive.filename=archivePath;g_GameArchive.stream=&stream;
}
void CloseArchive(DiskArchiveInput &stream)
{stream.file->Close();assert(stream.file->handle==INVALID_HANDLE_VALUE);free(stream.file);stream.file=0;g_GameArchive.stream=0;}
void CheckLoaded(StageSceneStorageView *stage,unsigned int variant,const StageSceneCameraView &inputCamera)
{
    assert(stage && stage->variant==variant && stage->flags==2 && g_StagePrimary==reinterpret_cast<StageResourceView *>(stage));
    assert(stage->sourceSize==sizeof(StdInput) && !memcmp(stage->source,&stdInput,sizeof(stdInput)));
    assert(stage->data!=reinterpret_cast<StageSceneBlobHeaderView *>(stage->source));
    assert(stage->objects[0]==reinterpret_cast<StageSceneObjectView *>(reinterpret_cast<unsigned char *>(stage->data)+offsetof(StdInput,object)));
    assert(*reinterpret_cast<unsigned int *>(stage->source+sizeof(StageSceneBlobHeaderView))==offsetof(StdInput,object));
    assert(stage->instances==reinterpret_cast<unsigned char *>(stage->data)+offsetof(StdInput,instances));
    assert(stage->scriptBase==reinterpret_cast<unsigned char *>(stage->data)+offsetof(StdInput,script) && !stage->instruction);
    assert(stage->objectVms && !stage->reset35d8 && stage->time.current==0 && stage->time.previous==-1 && stage->scriptFlags==1);
    ChainElement *nodes[]={stage->updateChain,stage->drawChain,stage->overlayChain};const short priority[]={12,2,5};
    for(int i=0;i<3;++i)assert(nodes[i] && (nodes[i]->flags&3)==1 && nodes[i]->context==stage && nodes[i]->priority==priority[i]);
    assert(stage->camera.position.z==-600 && stage->camera.targetOffset.y==300 && stage->camera.targetOffset.z==600 && stage->camera.up.y==1);
    assert(!stage->camera.eyeOffset.x && !stage->camera.eyeOffset.y && !stage->camera.eyeOffset.z && stage->distanceSquared==9610000);
    assert(!stage->reset094 && !stage->reset0e0 && !g_RuntimeLog.hasError);
    StageSceneCameraView expected=inputCamera;
    CameraVector position={0,0,-600},target={0,300,600},up={0,1,0},zero={0,0,0};
    expected.position=position;expected.targetOffset=target;expected.up=up;expected.eyeOffset=zero;
    assert(!memcmp(&stage->camera,&expected,sizeof(expected)));
}
}

void RunStageResourceExamples(SceneRendererView *renderer,bool locking)
{
    lockingInput=locking;g_MainRuntime.flags=(locking?0x8000:0)|0x100;g_AnimationTimeScale=1;
    for(int i=0;i<12;++i)assert(!g_MainRuntime.criticalDepth[i]);
    for(int i=0;i<8;++i){g_ArchiveCipherRules[i].key=static_cast<unsigned char>(0x31+i*7);g_ArchiveCipherRules[i].step=3;g_ArchiveCipherRules[i].blockSize=16;g_ArchiveCipherRules[i].limit=0x10000;}
    ChainManagerView manager;memset(&manager,0,sizeof(manager));manager.updateHead.link.element=&manager.updateHead;manager.drawHead.link.element=&manager.drawHead;
    g_ChainManager=&manager;g_StagePrimary=g_StageSecondary=0;g_StageResourceFlags=0;
    device.methods=deviceMethods;texture.methods=textureMethods;deviceMethods[23]=reinterpret_cast<void *>(DeviceTexture);
    deviceMethods[92]=reinterpret_cast<void *>(DeviceShader);
    deviceMethods[43]=reinterpret_cast<void *>(DeviceClear);deviceMethods[44]=reinterpret_cast<void *>(DeviceTransform);
    deviceMethods[47]=reinterpret_cast<void *>(DeviceViewport);deviceMethods[57]=reinterpret_cast<void *>(DeviceState);
    deviceMethods[65]=reinterpret_cast<void *>(DeviceBindTexture);deviceMethods[67]=reinterpret_cast<void *>(DeviceStage);
    deviceMethods[69]=reinterpret_cast<void *>(DeviceSampler);deviceMethods[83]=reinterpret_cast<void *>(DeviceDraw);
    deviceMethods[89]=reinterpret_cast<void *>(DeviceFvf);
    textureMethods[2]=reinterpret_cast<void *>(TextureRelease);textureMethods[17]=reinterpret_cast<void *>(TextureDesc);
    g_MainRuntime.d3dDevice=&device;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);new(renderer) SceneRendererView;EmptyChains(manager);
    ResetRenderBatchBuffers();
    D3DPRESENT_PARAMETERS &present=*reinterpret_cast<D3DPRESENT_PARAMETERS *>(g_MainRuntime.unknown00c+0xe8);
    present.BackBufferWidth=640;present.BackBufferHeight=480;present.BackBufferFormat=D3DFMT_X8R8G8B8;
    StageSceneCameraView &camera=*reinterpret_cast<StageSceneCameraView *>(g_MainRuntime.unknown00c+0x428);
    memset(&camera,0,sizeof(camera));camera.unknown048[0x20]=0x39;
    reinterpret_cast<StageCameraVectorsView *>(&camera)->fieldOfView=0.8f;
    D3DVIEWPORT9 &viewport=reinterpret_cast<StagePerspectiveCameraView *>(&camera)->view.viewport;
    viewport.X=32;viewport.Y=16;viewport.Width=384;viewport.Height=448;viewport.MinZ=0;viewport.MaxZ=1;
    reads=seeks=creates=releases=descriptions=draws=0;ResetLog();DiskArchiveInput stream;OpenArchive(stream,false);
    for(unsigned int variant=0;variant<2;++variant)
    {
        g_StageVariant=variant;g_StageResourceFlags=variant;unsigned int index=variant+3;
        StageSceneCameraView cameraInput=camera;
        unsigned int before=reads;StageSceneStorageView *stage=CreateStageSceneStorage("stage-case.std");CheckLoaded(stage,variant,cameraInput);
        assert(reads==before+2 && seeks==reads && !creates && !descriptions);
        AnimationDocumentView *document=stage->animation;assert(document==Slots(renderer)->files[index] && document->busy==1);
        assert(!document->textures[0].texture && !strcmp(document->filename,"synthetic.anm"));
        assert(manager.ExecuteUpdateChain()==1 && !stage->reset35d8 && ExecuteDrawChain()==2);
        assert(UpdateAnimationDocumentSlots()==0 && !document->busy);
        assert(creates==1 && descriptions==1 && document->textures[0].flags==1 && document->textures[0].bytesPerPixel==4);
        assert(document->spriteCount==1 && document->scriptCount==1 && document->sprites[0].width==8 && document->sprites[0].height==4);
        assert(document->scripts[0]==reinterpret_cast<unsigned char *>(document->data)+offsetof(AnmInput,commands));
        before=reads;strcpy(g_SecondaryProgramFilename,"cache sentinel");
        StageSceneBlobHeaderView *oldData=stage->data;SceneAnimationVmView *oldVms=stage->objectVms;
        assert(LoadStageSceneStorage(stage,"absent-ignored-on-cache.std")==0 && reads==before && stage->animation==document);
        assert(!strcmp(g_SecondaryProgramFilename,"cache sentinel") && stage->objects[0]->flags==0xa0);
        free(oldData);free(oldVms); // The native loader leaves prior copy ownership to its caller.
        ActivateStageSceneStorage();
        StageScenePrimitiveView *primitive=reinterpret_cast<StageScenePrimitiveView *>(stage->objects[0]+1);
        assert(primitive->vmIndex==0 && stage->objects[0]->flags==1 && stage->instruction==reinterpret_cast<StageScriptInstruction *>(stage->scriptBase));
        assert(stage->objectVms[0].file==reinterpret_cast<SceneAnimationFileView *>(document) && stage->objectVms[0].sprite==document->sprites);
        assert(reinterpret_cast<AnimationVmExecutionView *>(stage->objectVms)->integers[1]==777 && stage->objectVms[0].time.current==1);
        assert(manager.ExecuteUpdateChain()==1 && stage->reset35d8==1 && stage->objectVms[0].time.current==2);
        assert(ExecuteDrawChain()==2 && draws==1 && StageCounters(stage).acceptedObjects==1 && StageCounters(stage).drawnPrimitives==1);
        assert(stage->objectVms[0].offset.x==0 && stage->objectVms[0].offset.y==300 && stage->objectVms[0].offset.z==0);
        // Raw malloc VMs are reset/bound by the actual activation owner. No test
        // constructor/zeroing or assumptions about their retained offset/layer.
        g_StageSecondary=reinterpret_cast<StageResourceView *>(stage);delete stage;
        assert(!manager.updateHead.link.next && !manager.drawHead.link.next && !g_StagePrimary && !g_StageSecondary);
        if(variant){assert(Slots(renderer)->files[index]==document && !releases);FreeAnimationDocumentSlot(g_RenderBatch,index);}
        assert(!Slots(renderer)->files[index] && releases==1);creates=releases=descriptions=draws=0;
    }
    unsigned int before=reads;ResetLog();g_StageResourceFlags=0;
    assert(!CreateStageSceneStorage("absent.std") && reads==before && g_RuntimeLog.hasError);
    assert(strstr(g_RuntimeLog.buffer.text,"stage resource error") && !g_StagePrimary && !Slots(renderer)->files[4]);
    CloseArchive(stream);ResetLog();OpenArchive(stream,true);before=reads;
    assert(!CreateStageSceneStorage("stage-case.std") && reads==before+2 && g_RuntimeLog.hasError);
    assert(strstr(g_RuntimeLog.buffer.text,"version error") && strstr(g_RuntimeLog.buffer.text,"stage animation error") && strstr(g_RuntimeLog.buffer.text,"stage resource error"));
    assert(!Slots(renderer)->files[4] && !g_StagePrimary && !creates && !releases);
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
    CloseArchive(stream);renderer->~SceneRendererView();g_ChainManager=0;
    assert(DeleteFileA(archivePath));for(int i=0;i<12;++i)assert(!g_MainRuntime.criticalDepth[i]);
}
