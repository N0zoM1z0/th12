#include "HintData.hpp"
#include "MainRuntime.hpp"
#include "Archive.hpp"
#include <assert.h>
#include <string.h>
#include <string>

MainRuntimeView g_MainRuntime;
ArchiveStateView g_GameArchive;
// The real disk loader is exercised. Archive lookup is outside this fixture's
// input domain, and trace output is only observed at its logging boundary.
unsigned char *__stdcall ReadArchivedFile(ArchiveStateView *, const char *, unsigned char *)
{
    assert(false);
    return 0;
}
void __cdecl InputAcquireHook(const char *, ...) {}

namespace
{
const char path[] = "build/tests/hint-data-loading/generated-hints.txt";
void WriteHints(const std::string &text)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    assert(file != INVALID_HANDLE_VALUE);
    DWORD count = static_cast<DWORD>(text.size() + 1), written = 0;
    assert(WriteFile(file, text.c_str(), count, &written, 0) && written == count);
    assert(CloseHandle(file));
}
void CheckList(HintListLink *head, int count)
{
    HintListLink *previous = head;
    for (HintListLink *link = head->next; link; link = link->next)
    {
        assert(count > 0);
        assert(link->previous == previous && &link->data->link == link);
        previous = link;
        --count;
    }
    assert(count == 0);
}
void Clear(HintOwnerView &owner)
{
    ClearHintLists(&owner);
    memset(&owner, 0, sizeof(owner));
}
}

int main()
{
    assert(LookupHintKeyword("boss_card_12", g_HintBaseKeywords, 61) == 53);
    assert(LookupHintKeyword("boss_card_11", g_HintBaseKeywords, 61) == 0);
    assert(LookupHintKeyword("right", g_HintAlignmentKeywords, 3) == 2);
    assert(LookupHintKeyword("right", g_HintAlignmentKeywords, -1) == 0);
    char spaces[] = "\t \r\n x \t\n";
    assert(TrimHintText(spaces) == spaces && !strcmp(spaces, "x"));
    char blank[] = " \r\t\n";
    assert(TrimHintText(blank) == blank && !*blank);
    char key[32], value[32];
    assert(SplitHintLine(" Base : boss_4  ", key, value) == value);
    assert(!strcmp(key, "Base") && !strcmp(value, "boss_4"));
    assert(SplitHintLine(" End ", key, value) == key);
    assert(!strcmp(key, "End") && !strcmp(value, "boss_4"));
    char input[] = " # skip\r\n\t\nPos: 1,2 # comment\r\nlast # untrimmed";
    char line[0x1000];
    unsigned int remaining = strlen(input);
    char *cursor = ReadHintLine(input, &remaining, line);
    assert(!strcmp(line, "Pos: 1,2") && !strcmp(cursor, "last # untrimmed"));
    assert(remaining == strlen(cursor));
    assert(ReadHintLine(cursor, &remaining, line) == cursor && remaining == 0);
    assert(!strcmp(line, "last # untrimmed"));

    HintOwnerView owner;
    memset(&owner, 0, sizeof(owner));
    InitializeCriticalSection(&g_MainRuntime.criticalSections[2]);
    g_MainRuntime.flags = 0x8000;
    DeleteFileA(path);
    assert(LoadHintText(&owner, path, 0) == -1);
    assert(g_MainRuntime.criticalDepth[2] == 0);
    WriteHints("Version: 0.0\r\n# comment\r\nStage: 0\nTips\nText: \"ignored\"\nEnd\n"
        "Stage: 2\nTips\nPos: 12, -5\nText: \"hello\"\nCount: 7\nTime: 60\n"
        "Base: boss_card_12\nAlign: right\nRemain: 9\nScale: 5\nColor: 12,34,56\nAlpha: 78\nEnd\n"
        "Tips\nText: \"world\"\nScale: -5\nColor: 17,3\nEnd\nStageEnd\n"
        "Stage: 7\nTips\nText: \"abc\nStageEnd\n");
    assert(LoadHintText(&owner, path, 0) == 0 && !g_MainRuntime.criticalDepth[2]);
    CheckList(&owner.primary[0], 0); CheckList(&owner.primary[2], 2);
    CheckList(&owner.secondary[2], 2); CheckList(&owner.primary[7], 1); CheckList(&owner.secondary[7], 1);
    HintDataView *first = owner.primary[2].next->data;
    HintDataView *copy = owner.secondary[2].next->data;
    assert(first != copy && first->x == 12 && first->y == -5 && first->z == 0);
    assert(!strcmp(first->text, "hello") && first->count == 7 && first->time == 60);
    assert(first->base == 53 && first->align == 2 && first->remain == 9);
    assert(first->scale == 4 && first->textWidth == 150 && first->color == 0x4e0c2238);
    assert(copy->color == first->color && copy->textWidth == first->textWidth && !strcmp(copy->text, first->text));
    HintDataView *second = first->link.next->data;
    assert(!strcmp(second->text, "world") && second->scale == -4 && second->textWidth == -150);
    assert(second->color == 0xff11ffffu && second->time == 300 && second->remain == -1);
    assert(!*owner.primary[7].next->data->text && owner.primary[7].next->data->textWidth == 0);
    Clear(owner);

    std::string many = "Version:0.0\nStage:1\n";
    for (int i = 0; i < 260; ++i) many += "Tips\nEnd\n";
    many += "Stage:3\nTips\nText: \"new\"\nEnd\n";
    WriteHints(many);
    assert(LoadHintText(&owner, path, 1) == 0);
    CheckList(&owner.primary[1], 255); CheckList(&owner.primary[3], 1);
    CheckList(&owner.secondary[1], 0); CheckList(&owner.secondary[3], 0);
    HintListLink *saved = owner.primary[1].next;
    // A mismatched version deletes existing entries but preserves the physical
    // head fields. Do not traverse or free the now-dangling pointers.
    WriteHints("Version: 9.0\nStage:2\nTips\nEnd\n");
    assert(LoadHintText(&owner, path, 0) == 0);
    assert(owner.primary[1].next == saved && !owner.primary[2].next);
    memset(&owner, 0, sizeof(owner));
    assert(DeleteFileA(path));
    assert(!g_MainRuntime.criticalDepth[2]);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[2]);
    return 0;
}
