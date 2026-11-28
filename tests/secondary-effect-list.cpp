#include "SecondaryEffectList.hpp"
#include <assert.h>
#include <string.h>

int main()
{
    SecondaryEffectNodeView records[6],before[6];
    memset(records,0xa5,sizeof(records));
    records[0].next=0;
    records[1].next=&records[5]; // Native append retains the incoming next link.
    memcpy(before,records,sizeof(records));
    AppendSecondaryEffectNode(&records[0],&records[1]);
    before[0].next=&records[1];before[1].previous=&records[0];
    assert(!memcmp(records,before,sizeof(records)));

    // Traverse the actual chain to its tail; do not replace the first node.
    records[0].next=&records[1];records[1].next=&records[2];
    records[2].next=0;records[3].next=0;
    records[1].previous=&records[0];records[2].previous=&records[1];
    memcpy(before,records,sizeof(records));
    AppendSecondaryEffectNode(&records[0],&records[3]);
    before[2].next=&records[3];before[3].previous=&records[2];
    assert(!memcmp(records,before,sizeof(records)));
    records[4].next=0;
    AppendSecondaryEffectNode(&records[1],&records[4]);
    assert(records[3].next==&records[4] && records[4].previous==&records[3]);

    // The native helper does not reject self-insertion or repair existing links.
    records[5].next=0;memcpy(before,records,sizeof(records));
    AppendSecondaryEffectNode(&records[5],&records[5]);
    before[5].next=before[5].previous=&records[5];
    assert(!memcmp(records,before,sizeof(records)));
    return 0;
}
