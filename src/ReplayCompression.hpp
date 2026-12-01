#pragma once

struct ReplayCompressionNode
{
    int parent, left, right;
};
typedef char ReplayCompressionNodeSize[(sizeof(ReplayCompressionNode) == 12) ? 1 : -1];
extern ReplayCompressionNode g_ReplayCompressionNodes[8193];
extern unsigned char g_ReplayCompressionWindow[8192];
// Physical alias of node8192.right in the target; storage ownership is open.
extern int g_ReplayCompressionRoot;

void __cdecl ResetReplayCompressionTree();
int __stdcall FindReplayCompressionMatch(int position, int *matchPosition);
void __fastcall DeleteReplayCompressionNode(int node);
void __stdcall ReplaceReplayCompressionNode(int oldNode, int newNode);

unsigned char *__stdcall CompressReplayData(const unsigned char *input,
    int size, int *compressedSize);
