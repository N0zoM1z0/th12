#include "PbgResFileRuntime.hpp"
#include "PbgLowLevelFile.hpp"
#include "PbgMemoryFile.hpp"
#include "PbgWinResourceMemoryFile.hpp"
#include "Archive.hpp"
#include "ByteCipher.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int g_PbgResFileCount;
PbgResResourceRecordView g_PbgResFileEntries[1];
extern const char g_PbgArchiveResourceSuffix[5] = ".dat";
extern const char g_PbgFileReadMode[] = "r";

// Fixture-only physical vtable, using the maintained actual member bodies.
template <typename Member> unsigned int MemberWord(Member member)
{
    typedef char SingleWord[(sizeof(Member) == sizeof(unsigned int)) ? 1 : -1];
    unsigned int word;
    memcpy(&word, &member, sizeof(word));
    return word;
}
extern const unsigned int g_PbgFileVtable[] = {
    MemberWord(&PbgLowLevelFileView::Open), MemberWord(&PbgLowLevelFileView::Close),
    MemberWord(&PbgLowLevelFileView::Read), MemberWord(&PbgLowLevelFileView::Write),
    MemberWord(&PbgLowLevelFileView::Tell), MemberWord(&PbgLowLevelFileView::Size),
    MemberWord(&PbgLowLevelFileView::Seek)
};
extern const unsigned int g_PbgIFileVtable[] = {0};
extern const unsigned int g_PbgMemFileVtable[] = {0, MemberWord(&PbgMemoryFileView::Reset)};

ArchiveCipherRule g_ArchiveCipherRules[8];
static int traces;
void __cdecl ArchiveTrace(const char *, ...) { ++traces; }

namespace
{
class FixtureStream : public ArchiveStreamView
{
public:
    unsigned char bytes[16];
    unsigned int position;
    int seeks, reads;
    bool failSeek, failRead;
    FixtureStream() : position(0), seeks(0), reads(0), failSeek(false), failRead(false)
    { memset(bytes, 0, sizeof(bytes)); }
    void Unknown00() { assert(false); }
    void Unknown04() { assert(false); }
    void Unknown0c() { assert(false); }
    void Unknown10() { assert(false); }
    void Unknown14() { assert(false); }
    int Read(void *buffer, int size)
    {
        ++reads;
        assert(size == 6 && position + size <= sizeof(bytes));
        if (failRead) return 0;
        memcpy(buffer, bytes + position, size);
        position += size;
        return size;
    }
    bool Seek(unsigned int offset, int origin)
    {
        ++seeks;
        assert(origin == 0 && (offset == 0 || offset == 6));
        if (failSeek) return false;
        position = offset;
        return true;
    }
};

void CheckArchive()
{
    FixtureStream stream;
    // Literal A followed by a length-12 overlapping reference and end marker.
    const char bits[] = "101000001" "00000000000001" "1001" "00000000000000";
    for (unsigned int i = 0; i < sizeof(bits) - 1; ++i)
        if (bits[i] == '1') stream.bytes[i / 8] |= 0x80u >> (i % 8);
    for (int i = 0; i < 8; ++i)
    {
        g_ArchiveCipherRules[i].key = 0x31;
        g_ArchiveCipherRules[i].step = 7;
        g_ArchiveCipherRules[i].blockSize = 8;
        g_ArchiveCipherRules[i].limit = 8;
    }
    GatherXorBlocks(stream.bytes, 6, 0x31, 7, 8, 8);
    memcpy(stream.bytes + 6, stream.bytes, 6);
    ArchiveEntryView entries[3] = {
        {"payload.bin", 0, 13, 0}, {"fixture.dat", 6, 13, 0}, {0, 12, 0, 0}
    };
    ArchiveStateView archive = {entries, 2, "fixture.dat", &stream};
    memcpy(g_PbgResFileEntries, &archive, sizeof(archive));
    g_PbgResFileCount = 1;
    assert(GetPbgResourceSizeByName("fixture/PAYLOAD.BIN") == 13);
    assert(GetPbgResourceSizeByName("fixture.dat") == 13);
    assert(!GetPbgResourceSizeByName("fixture/missing.bin"));
    assert(!stream.reads && !stream.seeks);
    void *first = ReadPbgResourceByName("fixture/PAYLOAD.BIN");
    assert(first && !memcmp(first, "AAAAAAAAAAAAA", 13));
    free(first);
    void *second = ReadPbgResourceByName("fixture.dat");
    assert(second && !memcmp(second, "AAAAAAAAAAAAA", 13));
    free(second);
    assert(stream.seeks == 2 && stream.reads == 2);
    {
        PbgMemoryFileView memory;
        memory.vtable = g_PbgMemFileVtable;
        memory.buffer = memory.cursor = 0;
        memory.length = 0;
        assert(memory.Open("fixture/payload.bin", "r"));
        assert(memory.Size() == 13 && memory.Tell() == 0);
        unsigned char output[16];
        assert(memory.Read(output, 5) == 5 && memory.Tell() == 5);
        assert(memory.Seek(-2, 1) && memory.Tell() == 3);
        assert(memory.Seek(-1, 2) && memory.Tell() == 12);
        assert(memory.Read(output, sizeof(output)) == 1 && output[0] == 'A');
        assert(!memory.Read(output, 1) && memory.Tell() == 13);
        assert(!memory.Seek(13, 0) && !memory.Seek(0, 1));
        assert(memory.Seek(0, 0) && memory.Tell() == 0);
        assert(!memory.Seek(-1, 0) && !memory.Seek(-13, 2));
        memory.Reset();
        assert(!memory.buffer && !memory.cursor && !memory.length);
    }
    assert(stream.seeks == 3 && stream.reads == 3);

    assert(!ReadPbgResourceByName("fixture/missing.bin") && traces == 1);
    stream.failSeek = true;
    assert(!ReadPbgResourceByName("fixture/payload.bin") && traces == 2);
    stream.failSeek = false; stream.failRead = true;
    assert(!ReadPbgResourceByName("fixture/payload.bin") && traces == 3);
    g_PbgResFileCount = 0;
}

void CheckWinResource()
{
    PbgWinResourceMemoryFileView memory;
    memory.vtable = g_PbgMemFileVtable;
    memory.buffer = memory.cursor = static_cast<unsigned char *>(malloc(2));
    assert(memory.buffer);
    memory.size = 2;
    const unsigned char expected[] = {0x00, 0x7f, 0x80, 0xfe, 0x42};
    assert(memory.OpenResource(MAKEINTRESOURCEA(101), "ignored") == 1);
    assert(memory.size == sizeof(expected) && memory.cursor == memory.buffer);
    assert(!memcmp(memory.buffer, expected, sizeof(expected)));
    memory.buffer[0] = 0xff; // The buffer is an independent allocated copy.
    assert(memory.OpenResource(MAKEINTRESOURCEA(101), 0) == 1);
    assert(memory.size == sizeof(expected) && memory.cursor == memory.buffer);
    assert(!memcmp(memory.buffer, expected, sizeof(expected)));
    assert(memory.OpenResource(MAKEINTRESOURCEA(102), 0) == 1);
    assert(!memory.buffer && !memory.cursor && !memory.size);
}
void CheckDisk()
{
    char path[MAX_PATH];
    DWORD count = GetFullPathNameA("build\\tests\\pbg-resource-read\\fixture.bin",
        MAX_PATH, path, 0);
    assert(count && count < MAX_PATH);
    const unsigned char payload[] = {0, 4, 0x80, 0xff, 0x17};
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, 0);
    assert(file != INVALID_HANDLE_VALUE);
    DWORD written;
    assert(WriteFile(file, payload, sizeof(payload), &written, 0) && written == sizeof(payload));
    assert(CloseHandle(file));
    assert(GetPbgResourceSizeByName(path) == sizeof(payload));
    void *bytes = ReadPbgResourceByName(path);
    assert(bytes && !memcmp(bytes, payload, sizeof(payload)));
    free(bytes);
    {
        PbgMemoryFileView memory;
        memory.vtable = g_PbgMemFileVtable;
        memory.buffer = memory.cursor = 0;
        memory.length = 0;
        assert(memory.Open(path, "r"));
        unsigned char output[8];
        assert(memory.Size() == sizeof(payload) && memory.Tell() == 0);
        assert(memory.Read(output, sizeof(output)) == sizeof(payload));
        assert(!memcmp(output, payload, sizeof(payload)));
        assert(memory.Seek(-2, 2) && memory.Tell() == sizeof(payload) - 2);
        assert(memory.Read(output, 2) == 2 && !memcmp(output, payload + sizeof(payload) - 2, 2));
    }
    // Deletion proves that both successful wrappers released the open handle.
    assert(DeleteFileA(path));
    assert(!GetPbgResourceSizeByName(path));
    assert(!ReadPbgResourceByName(path));
}
}
int main()
{
    CheckArchive();
    CheckDisk();
    CheckWinResource();
    return 0;
}
