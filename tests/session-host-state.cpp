#include "SessionHostState.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

void *g_SessionRetainedHostData;
const char **g_SessionHostAssetTable;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
int g_SecondaryActorScore;
float g_AnimationTimeScale;
char g_SecondaryProgramFilename[256];
ErrorLogBufferView g_RuntimeLog;
static RenderBatchView acquisitionRenderer;
RenderBatchView *g_RenderBatch = &acquisitionRenderer;
extern const char g_SessionHostAnimationError[] = "fixture host load error";
extern const char g_SessionHostCachedStateTrace[] = "fixture cached %s";

namespace
{
const char *firstTable[13], *lateTable[13];
AnimationDocumentView document;
unsigned char loadedData[16], retainedData[16], lateCache[16];
SessionHostStorageView *host;
SessionHostLoadedFieldsView *state;
int acquireCalls, loadCalls, logCalls, mode;
float priorScale;
void Reset()
{
    // Physical input fixture for an already-existing owner. This does not
    // replace or claim to exercise the original constructor or destructor.
    memset(host, 0xa5, sizeof(*host));
    for (int i=0;i<13;++i) { firstTable[i]="initial"; lateTable[i]="late"; }
    firstTable[12]="initial-slot27.anm";
    lateTable[11]="late-selected.std";
    g_SessionHostAssetTable=firstTable;
    g_SessionHostPrimarySelection=0; g_SessionHostSecondarySelection=0;
    g_SessionRetainedHostData=0;
    g_SecondaryActorScore=7;
    strcpy(g_SecondaryProgramFilename,"old workspace value");
    acquireCalls=loadCalls=logCalls=0;
    g_RuntimeLog.hasError=0x5a;
    host->transitionTime.flags=0x40;
    host->transitionTime.scale=&priorScale;
}
void CheckSuccess()
{
    assert(host->retainedFile==reinterpret_cast<AnimationFileView *>(&document));
    assert(host->transitionTime.previous==-1 && !host->transitionTime.current);
    assert(host->transitionTime.fraction==0 && host->transitionTime.flags==0x41);
    assert(state->stateIndex0==-1 && state->stateIndex1==-1);
    assert(state->unknown6d3c==0xa5a5a5a5u);
}
}

AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int index,const char *filename)
{
    ++acquireCalls;
    assert(index==27 && filename==firstTable[12]);
    assert(g_SessionHostAssetTable==firstTable);
    if (mode==0) return 0;
    // Later path/index/score reads must observe values published by acquisition.
    g_SessionHostAssetTable=lateTable;
    g_SessionHostPrimarySelection=2; g_SessionHostSecondarySelection=1;
    g_SecondaryActorScore=19;
    if (mode==1) g_SessionRetainedHostData=retainedData;
    return &document;
}
unsigned char *__stdcall LoadResourceFile(const char *filename,unsigned int *size,int fromDisk)
{
    ++loadCalls;
    assert(filename==g_SecondaryProgramFilename && !strcmp(filename,"late-selected.std"));
    assert(!size && !fromDisk);
    assert(host->retainedFile==reinterpret_cast<AnimationFileView *>(&document));
    assert(state->stateIndex0==static_cast<int>(0xa5a5a5a5u));
    // This publication is later than the cache branch; it must survive.
    g_SessionRetainedHostData=lateCache;
    g_SecondaryActorScore=29;
    return mode==2 ? 0 : loadedData;
}
const char *__cdecl AppendLog(LogBufferView *log,const char *format,...)
{
    ++logCalls;
    assert(log==&g_RuntimeLog.buffer && format==g_SessionHostAnimationError);
    return format;
}

int main()
{
    host=static_cast<SessionHostStorageView *>(malloc(sizeof(*host)));
    assert(host);
    state=reinterpret_cast<SessionHostLoadedFieldsView *>(host);
    mode=0; Reset(); g_SessionRetainedHostData=retainedData;
    void *oldData=host->data;
    assert(LoadSessionHostState(host)==-1);
    assert(acquireCalls==1 && !loadCalls && logCalls==1);
    assert(g_RuntimeLog.hasError==0x5a);
    assert(!host->retainedFile && host->data==oldData);
    assert(g_SessionRetainedHostData==retainedData && host->transitionTime.flags==0x40);
    assert(state->score==static_cast<int>(0xa5a5a5a5u));
    assert(!strcmp(g_SecondaryProgramFilename,"old workspace value"));

    mode=1; Reset();
    assert(LoadSessionHostState(host)==0);
    CheckSuccess();
    assert(acquireCalls==1 && !loadCalls && !logCalls);
    assert(host->data==retainedData && !g_SessionRetainedHostData && state->score==19);
    assert(host->transitionTime.scale==&g_AnimationTimeScale);
    assert(!strcmp(g_SecondaryProgramFilename,"old workspace value"));

    mode=2; Reset();
    assert(LoadSessionHostState(host)==-1);
    assert(acquireCalls==1 && loadCalls==1 && logCalls==1);
    assert(g_RuntimeLog.hasError==0x5a);
    assert(!host->data && host->retainedFile==reinterpret_cast<AnimationFileView *>(&document));
    assert(g_SessionRetainedHostData==lateCache && host->transitionTime.flags==0x40);
    assert(state->stateIndex0==static_cast<int>(0xa5a5a5a5u));
    assert(state->stateIndex1==static_cast<int>(0xa5a5a5a5u));

    mode=3; Reset(); host->transitionTime.flags=0x41;
    assert(LoadSessionHostState(host)==0);
    CheckSuccess();
    assert(acquireCalls==1 && loadCalls==1 && !logCalls);
    assert(host->data==loadedData && g_SessionRetainedHostData==lateCache && state->score==29);
    assert(host->transitionTime.scale==&priorScale);
    free(host);
    return 0;
}
