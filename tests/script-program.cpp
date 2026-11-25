#include "SecondaryScriptCore.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

struct ProgramBlob
{
    unsigned char data[512];
    void Build(const char *first, const char *second, bool extension)
    {
        memset(data, 0, sizeof(data));
        *reinterpret_cast<unsigned int *>(data) = 0x54504353;
        *reinterpret_cast<unsigned short *>(data + 4) = 1;
        *reinterpret_cast<unsigned short *>(data + 6) = extension ? 4 : 0;
        *reinterpret_cast<unsigned short *>(data + 0x10) = 2;
        unsigned int *offsets = reinterpret_cast<unsigned int *>(data + 0x24 +
            (extension ? 4 : 0));
        offsets[0] = 256;
        offsets[1] = 320;
        char *names = reinterpret_cast<char *>(offsets + 2);
        strcpy(names, first);
        strcpy(names + strlen(first) + 1, second);
    }
};

// Only synthetic extension behavior is supplied. A derived constructor restores
// its vptr after the reviewed base constructor clears the entire base prefix.
struct ExtensionFixture : SecondaryProgramView
{
    ExtensionFixture() : calls(0), observedCount(-1), extension(0) {}
    virtual int ProcessExtension(void *data)
    {
        ++calls;
        observedCount = fileCount;
        extension = data;
        return -7;
    }
    int calls, observedCount;
    void *extension;
};

static void ConstructionAndInvalidHeaders()
{
    void *storage = malloc(sizeof(SecondaryProgramView));
    assert(storage != 0);
    memset(storage, 0xA5, sizeof(SecondaryProgramView));
    SecondaryProgramView *program = new (storage) SecondaryProgramView;
    const unsigned char *bytes = static_cast<const unsigned char *>(storage);
    for (unsigned int i = 0; i < sizeof(SecondaryProgramView); ++i)
        assert(bytes[i] == 0);
    ProgramBlob blob;
    blob.Build("Alpha", "Zulu", false);
    *reinterpret_cast<unsigned int *>(blob.data) = 0;
    assert(program->SecondaryProgramView::Install(blob.data) == -1);
    assert(program->fileCount == 0 && program->files[0] == 0);
    assert(program->subroutineCount == 0 && program->subroutines == 0);
    *reinterpret_cast<unsigned int *>(blob.data) = 0x54504353;
    *reinterpret_cast<unsigned short *>(blob.data + 4) = 2;
    assert(program->SecondaryProgramView::Install(blob.data) == -1);
    assert(program->fileCount == 0 && program->files[0] == 0);
    assert(program->SecondaryProgramView::ProcessExtension(blob.data) == 0);
    program->~SecondaryProgramView();
    // Inspect remaining storage bytes after lifetime ends, not dead members.
    unsigned int table = 1;
    memcpy(&table, bytes + 0x8C, sizeof(table));
    assert(table == 0);
    free(storage);
}

static void InstallationAndContext()
{
    ProgramBlob first, second;
    first.Build("Alpha", "Zulu", false);
    second.Build("Beta", "Alpha", false);
    SecondaryProgramView program;
    assert(program.SecondaryProgramView::Install(first.data) == 0);
    assert(program.fileCount == 1 && program.subroutineCount == 2);
    assert(program.files[0] == first.data);
    assert(program.subroutines[0].body == first.data + 256);
    assert(program.subroutines[1].body == first.data + 320);
    ProgramBlob invalid;
    invalid.Build("Bad", "Header", false);
    *reinterpret_cast<unsigned int *>(invalid.data) = 0;
    SecondarySubroutine *retained = program.subroutines;
    assert(program.SecondaryProgramView::Install(invalid.data) == -1);
    assert(program.fileCount == 1 && program.files[1] == 0);
    assert(program.subroutines == retained && program.subroutineCount == 2);
    assert(program.SecondaryProgramView::Install(second.data) == 1);
    assert(program.fileCount == 2 && program.subroutineCount == 4);
    assert(program.files[1] == second.data);
    assert(strcmp(program.subroutines[0].name, "Alpha") == 0);
    assert(program.subroutines[0].body == second.data + 320);
    assert(program.subroutines[1].body == first.data + 256);
    assert(strcmp(program.subroutines[2].name, "Beta") == 0);
    assert(program.subroutines[2].body == second.data + 256);
    assert(strcmp(program.subroutines[3].name, "Zulu") == 0);
    assert(program.subroutines[3].body == first.data + 320);

    SecondaryManager manager;
    memset(&manager, 0, sizeof(manager));
    manager.current = &manager.main;
    manager.main.time = 19.0f;
    assert(manager.Initialize(&program, "Beta") == 0);
    assert(manager.program == &program && manager.main.time == 0.0f);
    assert(manager.main.instruction ==
        reinterpret_cast<SecondaryInstruction *>(second.data + 272));
    assert(manager.Initialize(&program, "Missing") == 0);
    assert(manager.main.instruction == 0 && manager.main.time == 0.0f);

    SecondaryProgramView other;
    assert(other.SecondaryProgramView::Install(first.data) == 0);
    manager.main.time = 17.0f;
    assert(manager.Select(&other, "Zulu") == 0);
    assert(manager.program == &program);
    assert(manager.main.instruction ==
        reinterpret_cast<SecondaryInstruction *>(first.data + 336));
    assert(manager.main.time == 0.0f);
    assert(manager.Select(&other, "Missing") == 1);
    assert(manager.main.instruction == 0 && manager.program == &program);
}

static void ExtensionDispatch()
{
    ProgramBlob blob;
    blob.Build("Alpha", "Zulu", true);
    ExtensionFixture fixture;
    SecondaryProgramView *program = &fixture;
    assert(program->Install(blob.data) == 0);
    assert(fixture.calls == 1 && fixture.observedCount == 1);
    assert(fixture.extension == blob.data + 0x24);
    assert(fixture.subroutineCount == 2);
    assert(fixture.subroutines[0].body == blob.data + 256);
    assert(fixture.subroutines[1].body == blob.data + 320);
}

int main()
{
    ConstructionAndInvalidHeaders();
    InstallationAndContext();
    ExtensionDispatch();
    return 0;
}
