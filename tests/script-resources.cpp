// Actual SCPT/ANIM/ECLI installation and lower reference/stack contracts.
#include "SecondaryProgramExtension.hpp"
#include "SecondaryScriptValues.hpp"
#include "AnimationTexture.hpp"
#include "MainRuntime.hpp"
#include "Archive.hpp"
#include "ByteCipher.hpp"
#include "PbgLowLevelFile.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

#ifdef TH12_SCRIPT_EXECUTION_EXAMPLES
unsigned int BuildInstalledScriptExecutionInput(unsigned char *,unsigned int);
void RunInstalledScriptExecution();
#endif

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
ArchiveStateView g_GameArchive;
ArchiveCipherRule g_ArchiveCipherRules[8];
ErrorLogBufferView g_RuntimeLog;
SecondaryMasterView *g_SecondaryMaster;
char g_SecondaryProgramFilename[260];
// Caller-provided test data; original product ROM/string ownership stays open.
extern const D3DFORMAT g_AnimationTextureFormats[6]={D3DFMT_UNKNOWN,D3DFMT_A8R8G8B8,D3DFMT_A1R5G5B5,D3DFMT_R5G6B5,D3DFMT_R8G8B8,D3DFMT_A4R4G4B4};
extern const unsigned int g_AnimationTextureBytesPerPixel[6]={4,4,2,2,3,2};
extern const char g_AnimationLoadTraceFormat[]="load %s",g_AnimationPathFormat[]="%s";
extern const char g_AnimationSlotError[]="slot error\n",g_AnimationChunkError[]="chunk error\n";
extern const char g_AnimationCachedTraceFormat[]="cached %s",g_AnimationReadyTraceFormat[]="ready %s";
extern const char g_AnimationVersionError[]="version error\n",g_AnimationTextureReadError[]="texture read %s\n";
extern const char g_AnimationTextureCreateError[]="texture create %s\n",g_AnimationEmbeddedTextureError[]="embedded error\n";
extern const char g_AnimationPostloadTraceFormat[]="postload %d %d";
extern const char g_SecondaryAnimationLoadError[]="extension animation error\n";

namespace
{
#ifdef TH12_SCRIPT_EXECUTION_EXAMPLES
const char archivePath[]="build/tests/script-execution/generated-archive.bin";
unsigned char executionInput[8192];
#else
const char archivePath[]="build/tests/script-resources/generated-archive.bin";
#endif
struct Command {SecondaryInstruction header;SecondaryValue args[4];};
struct ProgramInput
{
    unsigned char bytes[512];
    void Build(const char *first,const char *second,const char *animation,const char *include,int marker)
    {
        memset(bytes,0,sizeof(bytes));
        *reinterpret_cast<unsigned int *>(bytes)=0x54504353;
        *reinterpret_cast<unsigned short *>(bytes+4)=1;
        *reinterpret_cast<unsigned short *>(bytes+0x10)=2;
        unsigned char *extension=bytes+0x24;
        *reinterpret_cast<unsigned int *>(extension)=0x4d494e41;
        *reinterpret_cast<unsigned int *>(extension+4)=1;
        char *name=reinterpret_cast<char *>(extension+8);strcpy(name,animation);
        unsigned int used=8+strlen(name)+1;used=(used+3)&~3u;
        *reinterpret_cast<unsigned int *>(extension+used)=0x494c4345;
        *reinterpret_cast<unsigned int *>(extension+used+4)=include?1:0;
        if(include){strcpy(reinterpret_cast<char *>(extension+used+8),include);used+=strlen(include)+1;}
        used=(used+8+3)&~3u;
        *reinterpret_cast<unsigned short *>(bytes+6)=static_cast<unsigned short>(used);
        unsigned int *offsets=reinterpret_cast<unsigned int *>(extension+used);offsets[0]=0x100;offsets[1]=0x180;
        name=reinterpret_cast<char *>(offsets+2);strcpy(name,first);strcpy(name+strlen(name)+1,second);
        assert(reinterpret_cast<unsigned char *>(name+strlen(first)+strlen(second)+2)<bytes+0x100);
        for(int i=0;i<2;++i)
        {
            Command *command=reinterpret_cast<Command *>(bytes+offsets[i]+16);
            command[0].header.bytes=sizeof(Command);command[0].header.arguments=4;command[0].header.difficulty=0xff;
            command[0].header.references=12;command[0].args[0].integer=marker+i;
            command[0].args[1].real=2.5f;command[0].args[2].integer=8;command[0].args[3].real=12.75f;
            command[1].header.bytes=sizeof(Command);command[1].header.arguments=2;command[1].header.references=3;
            command[1].args[0].integer=8;command[1].args[1].real=12.75f;
        }
    }
};
struct AnmInput {AnimationChunkHeaderView header;char name[4];};
struct ResourceRendererInput {unsigned char bytes[0x8856c8];};
ResourceRendererInput *renderer;
ArchiveEntryView directory[6];ProgramInput parent,child,missing;AnmInput animation;
unsigned int reads,seeks,creates,releases,descriptions;
bool lockingInput;SecondaryMasterView *replacementMaster;

class DiskArchiveInput : public ArchiveStreamView
{
public:
    PbgLowLevelFileView *file;unsigned int offset;
    void Unknown00(){abort();}void Unknown04(){abort();}
    int Read(void *out,int size)
    {
        assert(g_MainRuntime.criticalDepth[2]==(lockingInput?1:0));++reads;
        int result=file->Read(out,size);
        if(offset==directory[2].offset && replacementMaster)
        {g_SecondaryMaster=replacementMaster;replacementMaster=0;}
        return result;
    }
    void Unknown0c(){abort();}void Unknown10(){abort();}void Unknown14(){abort();}
    bool Seek(unsigned int position,int origin)
    {assert(g_MainRuntime.criticalDepth[2]==(lockingInput?1:0));assert(!origin);offset=position;++seeks;return file->Seek(position,origin)!=0;}
};
void *deviceMethods[119],*textureMethods[22];struct ComInput {void **methods;} device,texture;
ULONG WINAPI TextureRelease(IDirect3DTexture9 *){++releases;return 0;}
HRESULT WINAPI TextureDesc(IDirect3DTexture9 *,UINT level,D3DSURFACE_DESC *out)
{assert(!level);++descriptions;memset(out,0,sizeof(*out));out->Format=D3DFMT_X8R8G8B8;out->Width=640;out->Height=480;return S_OK;}
HRESULT WINAPI DeviceTexture(IDirect3DDevice9 *,UINT width,UINT height,UINT levels,DWORD usage,
    D3DFORMAT format,D3DPOOL pool,IDirect3DTexture9 **out,HANDLE *shared)
{
    assert(width==640 && height==480 && levels==1 && usage==D3DUSAGE_RENDERTARGET);
    assert(format==D3DFMT_X8R8G8B8 && pool==D3DPOOL_DEFAULT && !shared);
    ++creates;*out=reinterpret_cast<IDirect3DTexture9 *>(&texture);return S_OK;
}
AnimationDocumentView *&Document(SecondaryMasterView &master)
{return *reinterpret_cast<AnimationDocumentView **>(master.unknown044);}
AnimationDocumentSlotsView &Slots()
{return *reinterpret_cast<AnimationDocumentSlotsView *>(renderer);}
unsigned int Literals(unsigned char *out,const void *input,unsigned int size)
{
    memset(out,0,size*2+2);unsigned int bit=0;const unsigned char *bytes=static_cast<const unsigned char *>(input);
    for(unsigned int i=0;i<size;++i)
        for(int shift=8;shift>=0;--shift,++bit)
            if((0x100|bytes[i])&(1u<<shift))out[bit/8]|=static_cast<unsigned char>(0x80>>(bit%8));
    return (bit+14+7)/8;
}
void Encode(unsigned char *out,unsigned int size,const char *name)
{
    unsigned char checksum=0;while(*name)checksum+=*name++;
    const ArchiveCipherRule &rule=g_ArchiveCipherRules[checksum%8];
    GatherXorBlocks(out,size,rule.key,rule.step,rule.blockSize,rule.limit);
}
void OpenArchive(DiskArchiveInput &stream)
{
    parent.Build("Alpha","Zulu","synthetic.anm","child.ecl",111);
    child.Build("Alpha","Beta","absent-cached.anm",0,333);
    missing.Build("Alpha","Zulu","missing.anm",0,555);
    memset(&animation,0,sizeof(animation));animation.header.version=7;animation.header.width=640;animation.header.height=480;
    animation.header.format=1;animation.header.nameOffset=offsetof(AnmInput,name);strcpy(animation.name,"@R");
    unsigned char packed[sizeof(ProgramInput)*2+2];unsigned int packedSize=Literals(packed,parent.bytes,sizeof(parent));
    Encode(packed,packedSize,"parent.ecl");ProgramInput childBytes=child,missingBytes=missing;AnmInput animationBytes=animation;
    Encode(childBytes.bytes,sizeof(childBytes),"child.ecl");Encode(missingBytes.bytes,sizeof(missingBytes),"missing.ecl");
    Encode(reinterpret_cast<unsigned char *>(&animationBytes),sizeof(animationBytes),"synthetic.anm");
    HANDLE output=CreateFileA(archivePath,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);assert(output!=INVALID_HANDLE_VALUE);
    DWORD count=0;assert(WriteFile(output,packed,packedSize,&count,0) && count==packedSize);
    assert(WriteFile(output,&childBytes,sizeof(childBytes),&count,0) && count==sizeof(childBytes));
    assert(WriteFile(output,&animationBytes,sizeof(animationBytes),&count,0) && count==sizeof(animationBytes));
    assert(WriteFile(output,&missingBytes,sizeof(missingBytes),&count,0) && count==sizeof(missingBytes));
#ifdef TH12_SCRIPT_EXECUTION_EXAMPLES
    unsigned int executionSize=BuildInstalledScriptExecutionInput(executionInput,sizeof(executionInput));
    Encode(executionInput,executionSize,"execution.ecl");
    assert(WriteFile(output,executionInput,executionSize,&count,0) && count==executionSize);
#endif
    assert(CloseHandle(output));
    memset(directory,0,sizeof(directory));directory[0].name="parent.ecl";directory[0].size=sizeof(parent);
    directory[1].name="child.ecl";directory[1].offset=packedSize;directory[1].size=sizeof(child);
    directory[2].name="synthetic.anm";directory[2].offset=packedSize+sizeof(child);directory[2].size=sizeof(animation);
    directory[3].name="missing.ecl";directory[3].offset=directory[2].offset+sizeof(animation);directory[3].size=sizeof(missing);
    directory[4].offset=directory[3].offset+sizeof(missing);
#ifdef TH12_SCRIPT_EXECUTION_EXAMPLES
    directory[4].name="execution.ecl";directory[4].size=executionSize;
    directory[5].offset=directory[4].offset+executionSize;
#endif
    stream.file=static_cast<PbgLowLevelFileView *>(malloc(sizeof(*stream.file)));assert(stream.file);
    stream.file->vtable=0;stream.file->access=GENERIC_READ;
    stream.file->handle=CreateFileA(archivePath,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);assert(stream.file->handle!=INVALID_HANDLE_VALUE);
    g_GameArchive.entries=directory;g_GameArchive.entryCount=4;g_GameArchive.filename=archivePath;g_GameArchive.stream=&stream;
#ifdef TH12_SCRIPT_EXECUTION_EXAMPLES
    g_GameArchive.entryCount=5;
#endif
}
void DeleteProgram(SecondaryProgramWithExtensions *program)
{
    void *files[32];int count=program->fileCount;memcpy(files,program->files,sizeof(files));
    delete program; // Program owns its subroutine table; caller owns input blobs.
    for(int i=0;i<count;++i)free(files[i]);
}
void References(SecondaryProgramWithExtensions *program)
{
    SecondaryManager manager;ResetSecondaryMainThread(&manager);
    assert(manager.Initialize(program,"Beta")==0 && manager.program==program);
    SecondaryVm &vm=*manager.current;Command *command=reinterpret_cast<Command *>(vm.instruction);
    assert(reinterpret_cast<unsigned char *>(command)==static_cast<unsigned char *>(program->files[1])+0x190);
    assert(ReadSecondaryIntArgument(&vm,0)==334 && ReadSecondaryFloatArgument(&vm,1)==2.5f);
    vm.stack.top=64;vm.stack.frame=12;
    assert(BeginSecondaryStackFrame(&vm.stack,16)==0 && vm.stack.frame==64 && vm.stack.top==84);
    vm.instruction=&command[1].header;int *integer=SecondaryIntDestination(&vm);float *real=SecondaryFloatDestination(&vm,1);
    assert(integer==reinterpret_cast<int *>(vm.stack.data+72) && real==reinterpret_cast<float *>(vm.stack.data+76));
    *integer=-321;*real=6.25f;vm.instruction=&command[0].header;
    assert(ReadSecondaryIntArgument(&vm,2)==-321 && ReadSecondaryFloatArgument(&vm,3)==6.25f);
    float floatInput=3.75f;assert(PushSecondaryValue(&vm.stack,'f',&floatInput)==0 && ReadSecondaryIntReference(&vm,-1)==3);
    int integerInput=17;assert(PushSecondaryValue(&vm.stack,'i',&integerInput)==0 && ReadSecondaryFloatReference(&vm,-1.0f)==17);
    assert(vm.stack.top==84 && EndSecondaryStackFrame(&vm.stack)==0 && vm.stack.top==64 && vm.stack.frame==12);
    assert(manager.Select(program,"Alpha")==0);
    assert(reinterpret_cast<unsigned char *>(manager.current->instruction)==static_cast<unsigned char *>(program->files[0])+0x110);
    assert(manager.Select(program,"absent")==1 && !manager.current->instruction);
}
void Examples(bool locking)
{
    lockingInput=locking;g_MainRuntime.flags=(locking?0x8000:0)|0x100;reads=seeks=creates=releases=descriptions=0;
    for(int i=0;i<8;++i){g_ArchiveCipherRules[i].key=static_cast<unsigned char>(0x29+i*9);g_ArchiveCipherRules[i].step=5;g_ArchiveCipherRules[i].blockSize=16;g_ArchiveCipherRules[i].limit=0x10000;}
    memset(renderer,0,sizeof(*renderer));g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    memset(&g_RuntimeLog,0,sizeof(g_RuntimeLog));g_RuntimeLog.buffer.end=g_RuntimeLog.buffer.text;
    device.methods=deviceMethods;deviceMethods[23]=reinterpret_cast<void *>(DeviceTexture);
    texture.methods=textureMethods;textureMethods[2]=reinterpret_cast<void *>(TextureRelease);textureMethods[17]=reinterpret_cast<void *>(TextureDesc);
    g_MainRuntime.d3dDevice=&device;D3DPRESENT_PARAMETERS &present=*reinterpret_cast<D3DPRESENT_PARAMETERS *>(g_MainRuntime.unknown00c+0xe8);
    present.BackBufferWidth=640;present.BackBufferHeight=480;present.BackBufferFormat=D3DFMT_X8R8G8B8;
    SecondaryMasterView original,replacement;g_SecondaryMaster=&original;replacementMaster=&replacement;
    DiskArchiveInput stream;OpenArchive(stream);SecondaryProgramWithExtensions *program=new SecondaryProgramWithExtensions;
    original.program=program;replacement.program=program;
    assert(program->LoadFile("parent.ecl")==0 && program->fileCount==2 && program->subroutineCount==4);
    assert(reads==3 && seeks==3 && !creates && !descriptions && !g_RuntimeLog.hasError);
    assert(!memcmp(program->files[0],parent.bytes,sizeof(parent)) && !memcmp(program->files[1],child.bytes,sizeof(child)));
    assert(!strcmp(g_SecondaryProgramFilename,"child.ecl") && g_SecondaryMaster==&replacement && !replacementMaster);
    assert(!Document(original) && Document(replacement)==Slots().files[8] && Document(replacement)->busy==1);
    assert(program->subroutines[0].body==static_cast<unsigned char *>(program->files[1])+0x100);
    assert(program->subroutines[1].body==static_cast<unsigned char *>(program->files[0])+0x100);
    assert(!strcmp(program->subroutines[2].name,"Beta") && !strcmp(program->subroutines[3].name,"Zulu"));
    assert(UpdateAnimationDocumentSlots()==0 && !Document(replacement)->busy && creates==1 && descriptions==1);
    References(program);unsigned int before=reads;
    assert(AcquireAnimationDocument(8,"still-absent.anm")==Document(replacement) && reads==before);
    DeleteProgram(program);FreeAnimationDocumentSlot(g_RenderBatch,8);assert(!Slots().files[8] && releases==1);

    replacementMaster=0;g_RuntimeLog.buffer.text[0]=0;g_RuntimeLog.buffer.end=g_RuntimeLog.buffer.text;
    program=new SecondaryProgramWithExtensions;replacement.program=program;Document(replacement)=reinterpret_cast<AnimationDocumentView *>(1);
    before=reads;assert(program->LoadFile("missing.ecl")==0 && program->fileCount==1 && program->subroutineCount==2);
    assert(reads==before+1 && !Document(replacement) && Slots().files[8] && !Slots().files[8]->data);
    assert(!g_RuntimeLog.hasError && strstr(g_RuntimeLog.buffer.text,"extension animation error"));
    DeleteProgram(program);FreeAnimationDocumentSlot(g_RenderBatch,8);assert(!Slots().files[8] && releases==1);

    // The explicit BeginLoad receiver can differ from Acquire's global renderer.
    ResourceRendererInput *other=static_cast<ResourceRendererInput *>(calloc(1,sizeof(*other)));assert(other);
    RenderBatchView *global=g_RenderBatch;before=reads;
    AnimationDocumentView *direct=BeginLoadAnimationDocument(reinterpret_cast<RenderBatchView *>(other),"synthetic.anm",9);
    AnimationDocumentSlotsView *otherSlots=reinterpret_cast<AnimationDocumentSlotsView *>(other);
    assert(direct && direct==otherSlots->files[9] && direct->index==9 && !direct->busy && direct->data);
    assert(g_RenderBatch==global && !Slots().files[9] && reads==before+1 && !direct->textures[0].texture && creates==1);
    RenderBatchView *otherRenderer=reinterpret_cast<RenderBatchView *>(other);
    before=reads;
    assert(otherRenderer->AcquireAnimationDocument(9,"still-absent.anm")==direct);
    assert(reads==before && g_RenderBatch==global && !Slots().files[9]);
    AnimationDocumentView *acquired=otherRenderer->AcquireAnimationDocument(10,"synthetic.anm");
    assert(acquired && acquired==otherSlots->files[10] && acquired->index==10 && acquired->busy==1 && acquired->data);
    assert(reads==before+1 && g_RenderBatch==global && !Slots().files[10] && !acquired->textures[0].texture && creates==1);
    FreeAnimationDocumentSlot(reinterpret_cast<RenderBatchView *>(other),9);
    FreeAnimationDocumentSlot(otherRenderer,10);
    assert(!otherSlots->files[9] && !otherSlots->files[10] && g_RenderBatch==global && releases==1);free(other);
#ifdef TH12_SCRIPT_EXECUTION_EXAMPLES
    before=reads;RunInstalledScriptExecution();assert(reads==before+1);
#endif
    stream.file->Close();assert(stream.file->handle==INVALID_HANDLE_VALUE);free(stream.file);
    g_GameArchive.stream=0;g_SecondaryMaster=0;assert(DeleteFileA(archivePath));
    for(int i=0;i<12;++i)assert(!g_MainRuntime.criticalDepth[i]);
}
}
int main()
{
    renderer=static_cast<ResourceRendererInput *>(calloc(1,sizeof(*renderer)));assert(renderer);
    for(int i=0;i<12;++i)InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    Examples(false);Examples(true);
    for(int i=0;i<12;++i)DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);free(renderer);return 0;
}
