// Source-level examples, independent of Windows codegen/native-runtime claims.
#include "Archive.hpp"
#include "ByteCipher.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

extern unsigned char g_ReplayCompressionWindow[8192];

static std::vector<unsigned char> Bits(const char *text)
{
    unsigned int count = static_cast<unsigned int>(strlen(text));
    std::vector<unsigned char> packed((count + 7) / 8, 0);
    for (unsigned int i = 0; i < count; ++i)
    {
        assert(text[i] == '0' || text[i] == '1');
        if (text[i] == '1') packed[i / 8] |= 0x80u >> (i % 8);
    }
    return packed;
}

static void CipherVectors()
{
    unsigned char data[] = {0x0a, 0x14, 0x1e, 0x28};
    const unsigned char scattered[] = {0x31, 0x07, 0x08, 0x1a};
    assert(ScatterXorBlocks(data, 4, 0x10, 3, 4, 4) == data);
    assert(!memcmp(data, scattered, sizeof(data)));
    assert(GatherXorBlocks(data, 4, 0x10, 3, 4, 4) == data);
    const unsigned char original[] = {0x0a, 0x14, 0x1e, 0x28};
    assert(!memcmp(data, original, sizeof(data)));

    unsigned char wrapping[] = {1, 2, 3, 4};
    const unsigned char wrapped[] = {9, 1, 11, 255};
    ScatterXorBlocks(wrapping, 4, 0xfe, 5, 4, 4);
    assert(!memcmp(wrapping, wrapped, sizeof(wrapping)));
    GatherXorBlocks(wrapping, 4, 0xfe, 5, 4, 4);
    const unsigned char before[] = {1, 2, 3, 4};
    assert(!memcmp(wrapping, before, sizeof(before)));
}

static void CipherTailsAndLimits()
{
    unsigned char odd[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    const unsigned char saved[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    // Both the one-byte short remainder and parity byte are excluded.
    ScatterXorBlocks(odd, 9, 0x31, 7, 8, 9);
    assert(odd[7] == 7 && odd[8] == 8);
    GatherXorBlocks(odd, 9, 0x31, 7, 8, 9);
    assert(!memcmp(odd, saved, sizeof(odd)));

    unsigned char limited[16];
    for (int i = 0; i < 16; ++i) limited[i] = static_cast<unsigned char>(i);
    ScatterXorBlocks(limited, 16, 0xaa, 9, 4, 8);
    for (int i = 8; i < 16; ++i) assert(limited[i] == i);
    GatherXorBlocks(limited, 16, 0xaa, 9, 4, 8);
    for (int i = 0; i < 16; ++i) assert(limited[i] == i);
}

static void DecodeLiteralAndOverlap()
{
    // Literal A, then the zero-offset terminator.
    std::vector<unsigned char> literal = Bits("101000001" "00000000000000");
    unsigned char output[16] = {};
    unsigned char *result = DecompressArchiveData(sizeof(output), &literal[0],
        static_cast<int>(literal.size()), output);
    assert(result == output && output[0] == 'A');

    // Literal A; reference 1 with length bits 1 copies four overlapping bytes.
    std::vector<unsigned char> overlap = Bits(
        "101000001" "00000000000001" "0001" "00000000000000");
    // With a supplied destination, allocation size is not an output bound.
    result = DecompressArchiveData(1, &overlap[0],
        static_cast<int>(overlap.size()), output);
    assert(result == output && !memcmp(output, "AAAAA", 5));
    result = DecompressArchiveData(5, &overlap[0],
        static_cast<int>(overlap.size()), 0);
    assert(result && !memcmp(result, "AAAAA", 5));
    free(result);
}

static void DecodeSharedWindowAndWrap()
{
    g_ReplayCompressionWindow[100] = 0xa5;
    g_ReplayCompressionWindow[8191] = 'X';
    g_ReplayCompressionWindow[0] = 'Y';
    g_ReplayCompressionWindow[1] = 'Z';
    // Reference 8191, three bytes, terminator. Reading index 1 sees the X
    // just written by the first byte, so wraparound and overlap yield XYX.
    std::vector<unsigned char> packed = Bits(
        "01111111111111" "0000" "00000000000000");
    unsigned char output[8] = {};
    assert(DecompressArchiveData(8, &packed[0], static_cast<int>(packed.size()),
        output) == output);
    assert(!memcmp(output, "XYX", 3));
    assert(g_ReplayCompressionWindow[1] == 'X');
    assert(g_ReplayCompressionWindow[2] == 'Y');
    assert(g_ReplayCompressionWindow[3] == 'X');
    assert(g_ReplayCompressionWindow[100] == 0xa5);
}

int main()
{
    CipherVectors();
    CipherTailsAndLimits();
    DecodeLiteralAndOverlap();
    DecodeSharedWindowAndWrap();
}
