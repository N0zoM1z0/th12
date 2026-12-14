#include "ScoreRecordingWorkspace.hpp"
#include "ScoreRecordingFile.hpp"
#include "ReplayPayloadChecksum.hpp"
#include "ByteCipher.hpp"
#include "Archive.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

namespace
{
union WorkspaceStorage
{
    double alignment;
    unsigned char bytes[sizeof(ScoreRecordingWorkspaceView)];
} actual, expected;
ScoreRecordingWorkspaceView &Workspace(WorkspaceStorage &storage)
{ return *reinterpret_cast<ScoreRecordingWorkspaceView *>(storage.bytes); }
unsigned char stream[sizeof(StoredCharacterRecordView)*2 + sizeof(StoredScoreMetadataView)*2 + 64];
unsigned int used, parseBytes;
StoredScoreFileHeaderView *original, *replacement;
int calls, cases;
bool replaceHeader;

StoredScoreFileHeaderView *MakeHeader()
{
    StoredScoreFileHeaderView *file = static_cast<StoredScoreFileHeaderView *>(
        malloc(sizeof(StoredScoreFileHeaderView) + 32));
    assert(file);
    memset(file,0,sizeof(*file)+32);
    file->signature=0x31324854u;
    file->version=2;
    file->packedBytes=16;
    file->decodedBytes=used;
    return file;
}

void Setup()
{
    memset(&actual,0xa5,sizeof(actual));
    Workspace(actual).header=0;
    Workspace(actual).payload=0;
    memcpy(&expected,&actual,sizeof(actual));
    used=0;parseBytes=0;original=replacement=0;calls=0;replaceHeader=false;
}
void AddRecord(unsigned int index, unsigned int score, unsigned int error=0)
{
    StoredCharacterRecordView *record=reinterpret_cast<StoredCharacterRecordView *>(stream+used);
    memset(record,0x39,sizeof(*record));
    record->signature=0x5243;record->version=error==1?1:2;
    record->bytes=sizeof(*record);record->unknown00c=index;
    record->entries[0][0].score=score;
    record->unknown004=reinterpret_cast<ReplayPayloadChecksumView *>(record)->SumPayloadBytes(sizeof(*record));
    if(error==2) ++record->unknown004;
    if(!error) memcpy(&Workspace(expected).records[index],record,sizeof(*record));
    used+=sizeof(*record);
}
void AddMetadata(unsigned int error=0)
{
    StoredScoreMetadataView *meta=reinterpret_cast<StoredScoreMetadataView *>(stream+used);
    memset(meta,0x73,sizeof(*meta));
    meta->signature=0x5453;meta->version=error==1?1:2;
    meta->bytes=sizeof(*meta);
    meta->unknown004=reinterpret_cast<ReplayPayloadChecksumView *>(meta)->SumPayloadBytes(sizeof(*meta));
    if(error==2) ++meta->unknown004;
    if(!error) memcpy(&Workspace(expected).metadata,meta,sizeof(*meta));
    used+=sizeof(*meta);
}
void AddUnknown()
{
    StoredScoreChunkHeaderView *chunk=reinterpret_cast<StoredScoreChunkHeaderView *>(stream+used);
    memset(chunk,0,sizeof(*chunk));chunk->signature=0x1122;chunk->bytes=sizeof(*chunk);
    used+=sizeof(*chunk);
}
void RunValid(bool changeHeader=false)
{
    original=MakeHeader();
    Workspace(actual).header=original;
    if(changeHeader)
    {
        replacement=MakeHeader();replacement->packedBytes=24;
        // Make the initial allocation larger, then publish the logical length.
        replacement->decodedBytes=used+16;
        replaceHeader=true;
    }
    if(!parseBytes)parseBytes=used;
    assert(ReadScoreRecordingWorkspace(&Workspace(actual))==0 && calls==2);
    assert(Workspace(actual).header==(changeHeader?replacement:original));
    assert(Workspace(actual).payload);
    Workspace(expected).header=Workspace(actual).header;
    Workspace(expected).payload=Workspace(actual).payload;
    assert(!memcmp(&actual,&expected,sizeof(actual)));
    free(Workspace(actual).payload);free(original);free(replacement);
    ++cases;
}
void Defaults(int error)
{
    Setup();
    if(error)
    {
        original=MakeHeader();
        if(error==1)original->signature=0;
        else original->version=1;
        Workspace(actual).header=original;
    }
    assert(ReadScoreRecordingWorkspace(&Workspace(actual))==0 && !calls);
    StoredScoreFileHeaderView want;
    memset(&want,0,sizeof(want));
    want.signature=0x31324854u;want.version=2;want.unknown00c=0x100;
    assert(Workspace(actual).header && !memcmp(Workspace(actual).header,&want,sizeof(want)));
    Workspace(expected).header=Workspace(actual).header;
    assert(!memcmp(&actual,&expected,sizeof(actual)));
    free(Workspace(actual).header);++cases;
}
}
unsigned char *__stdcall ScatterXorBlocks(unsigned char *data,int size,unsigned char key,
    unsigned char step,int blockSize,int limit)
{
    assert(++calls==1);
    assert(data==reinterpret_cast<unsigned char *>(original)+sizeof(*original));
    assert(size==16 && limit==size && key==0xac && step==0x35 && blockSize==16);
    if(replaceHeader) Workspace(actual).header=replacement;
    return 0;
}
unsigned char *__stdcall DecompressArchiveData(unsigned int outputSize,unsigned char *data,
    int size,unsigned char *destination)
{
    assert(++calls==2);
    StoredScoreFileHeaderView *file=static_cast<StoredScoreFileHeaderView *>(Workspace(actual).header);
    assert(data==reinterpret_cast<unsigned char *>(file)+sizeof(*file));
    assert(size==file->packedBytes && outputSize==static_cast<unsigned int>(file->decodedBytes));
    assert(destination==Workspace(actual).payload && destination);
    assert(used<=outputSize);
    memcpy(destination,stream,used);
    file->decodedBytes=parseBytes;
    return 0;
}
int main()
{
    Defaults(0);Defaults(1);Defaults(2);
    Setup();AddRecord(3,123456);AddMetadata();RunValid();
    Setup();AddMetadata();AddRecord(6,456789);RunValid(true);
    Setup();AddRecord(0,1,1);AddMetadata(1);RunValid();
    Setup();AddRecord(1,2,2);AddMetadata(2);RunValid();
    Setup();AddRecord(2,10);AddRecord(2,20);RunValid();
    Setup();AddRecord(4,42);AddUnknown();
    // A later valid metadata block must not be applied after the unknown tag.
    unsigned char saved[sizeof(StoredScoreMetadataView)];
    memcpy(saved,&Workspace(expected).metadata,sizeof(saved));
    AddMetadata();memcpy(&Workspace(expected).metadata,saved,sizeof(saved));RunValid();
    Setup();AddMetadata();parseBytes=used-1;RunValid();
    printf("Score recording reader protocols passed (%d cases)\n",cases);
    return 0;
}
